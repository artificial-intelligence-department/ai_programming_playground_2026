#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdio>
#include <cctype>

using namespace std;

struct Client{
    char name[16];
    char phone[11];
};

struct Date{
    int day;
    int month;
    int year;
};

struct Money{
    int hrn;
    int kop;

    // 12 грн 50 коп -> 1250 коп
    long toKop() const { return (long)hrn * 100 + kop; }

    // 1250 коп -> 12 грн 50 коп
    static Money fromKop(long total){
        Money m;
        m.hrn=(int)(total/100);
        m.kop=(int)(total%100);
        return m;
    }

    Money operator+(const Money &other) const { return fromKop(toKop()+other.toKop()); }
    Money operator-(const Money &other) const { return fromKop(toKop()-other.toKop()); }
    Money operator*(int n) const { return fromKop(toKop()*n); }
    bool operator<(const Money &other) const { return toKop()<other.toKop(); }
};

// << — вільна функція, бо ліворуч стоїть ostream, а не Money
ostream &operator<<(ostream &os,const Money &m){
    return os << m.hrn << '.' << setfill('0') << setw(2) << m.kop << setfill(' ');
}

struct Master{
    char names[24];
    int done;
    Money revenue;
    Master *next=nullptr;
};

enum class DeviceType{PHONE=1,LAPTOP=2,TV=3};
enum class Status{WAITING,REPAIR,DONE};

union DeviceInfo{
    char imei[7];
    char serial[12];
    int inches;
};

struct Order{
    int num;
    Client client;
    Date date;
    DeviceType type;
    DeviceInfo device;
    char problem[81];
    int priority;
    Money price;
    Status status;
    char master[24];
};

struct orderNode{
    Order data;
    orderNode *prev=nullptr;
    orderNode *next=nullptr;
};

struct OrderList{
    orderNode *head=nullptr;
    orderNode *tail=nullptr;
    int size=0;
};

struct QNode{
    Order *order;
    QNode *next=nullptr;
};

struct OrderQueue{
    QNode *head=nullptr;
    int size=0;            
};


enum class ActionKind{ADD,REMOVE};

struct Action{
    ActionKind kind;
    Order copy;
    Action *next=nullptr;
};

struct ActionStack{
    Action *top=nullptr;
};

const char *typeName(DeviceType t){
    switch(t){
        case DeviceType::PHONE:  return "PHONE";
        case DeviceType::LAPTOP: return "LAPTOP";
        default:                 return "TV";
    }
}

const char *statusName(Status s){
    switch(s){
        case Status::WAITING: return "WAITING";
        case Status::REPAIR:  return "REPAIR";
        default:              return "DONE";
    }
}

void deviceText(const Order &o,char *buf){
    if(o.type==DeviceType::PHONE)
        sprintf(buf,"IMEI %s",o.device.imei);
    else if(o.type==DeviceType::LAPTOP)
        sprintf(buf,"SN %s",o.device.serial);
    else
        sprintf(buf,"%d inch",o.device.inches);
}

ostream &operator<<(ostream &os,const Order &o){
    char date[11],price[16],details[32];
    sprintf(date,"%02d.%02d.%04d",o.date.day,o.date.month,o.date.year);
    sprintf(price,"%d.%02d",o.price.hrn,o.price.kop);
    deviceText(o,details);

    os << "| " << setw(3) << o.num
       << " | " << left << setw(15) << o.client.name
       << " | " << setw(10) << o.client.phone
       << " | " << setw(10) << date
       << " | " << setw(6) << typeName(o.type)
       << " | " << setw(14) << details
       << " | " << right << setw(2) << o.priority
       << " | " << left << setw(7) << statusName(o.status)
       << " | " << right << setw(9) << price << " |";
    return os;
}

//стек чисел
struct NumNode{
    Money value;
    NumNode *next;
};

struct NumStack{
    NumNode *top=nullptr;
};

void pushNum(NumStack &s,Money v){
    NumNode *n=new NumNode;
    n->value=v;
    n->next=s.top;
    s.top=n;
}

bool popNum(NumStack &s,Money &out){
    if(s.top==nullptr) return false;
    NumNode *n=s.top;
    out=n->value;
    s.top=n->next;
    delete n;
    return true;
}

void clearStack(NumStack &s){
    Money dummy={0,0};
    while(popNum(s,dummy)){
    }
}


const long LIMIT_KOP=10000000;   // 100000.00 грн

bool nextToken(const char *expr,int &pos,char *tok){
    while(expr[pos]==' ') pos++;
    if(expr[pos]=='\0') return false;
    int n=0;
    while(expr[pos]!='\0'&&expr[pos]!=' '){
        if(n<31) tok[n++]=expr[pos];
        pos++;
    }
    tok[n]='\0';
    return true;
}

bool isOperator(const char *tok){
    return tok[1]=='\0'&&(tok[0]=='+'||tok[0]=='-'||tok[0]=='*');
}

// приведення числа в правильний формат ціле число(грн) + 2 цифри після коми(копійки)
bool parseNumber(const char *tok,Money &out){
    long hrn=0;
    int kop=0;
    int intDigits=0;
    int fracDigits=0;
    bool dot=false;

    for(int i=0;tok[i]!='\0';i++){
        char c=tok[i];
        if(isdigit((unsigned char)c)){
            if(!dot){
                hrn=hrn*10+(c-'0');
                intDigits++;
            }else{
                if(fracDigits==2) return false;
                kop=kop*10+(c-'0');
                fracDigits++;
            }
        }else if(c=='.'&&!dot){
            dot=true;
        }else{
            return false;
        }
    }

    if(intDigits==0||intDigits>6) return false;
    if(dot&&fracDigits==0) return false;
    if(fracDigits==1) kop*=10;   // "2.5" -> 50 коп, а не 5

    out.hrn=(int)hrn;
    out.kop=kop;
    return true;
}

bool evalRPN(const char *expr,Money &res){
    NumStack st;
    int pos=0;
    char tok[32];
    int count=0;

    while(nextToken(expr,pos,tok)){
        count++;

        if(isOperator(tok)){
            Money b,a;
            if(!popNum(st,b)||!popNum(st,a)){
                cout << "Помилка у виразі: для операції «" << tok[0] << "» бракує чисел.\n";
                clearStack(st);
                return false;
            }

            Money r;
            if(tok[0]=='+'){
                r=a+b;
            }else if(tok[0]=='-'){
                if(a<b){
                    cout << "Помилка у виразі: проміжний результат від'ємний.\n";
                    clearStack(st);
                    return false;
                }
                r=a-b;
            }else{
                if(b.kop!=0||b.hrn<1||b.hrn>100){
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                    clearStack(st);
                    return false;
                }
                r=a*b.hrn;
            }

            if(r.toKop()>LIMIT_KOP){
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                clearStack(st);
                return false;
            }
            pushNum(st,r);
        }else{
            Money v;
            if(!parseNumber(tok,v)){
                cout << "Помилка у виразі: «" << tok << "» не є числом або операцією.\n";
                clearStack(st);
                return false;
            }
            if(v.toKop()>LIMIT_KOP){
                cout << "Помилка у виразі: число перевищує 100000.00 грн.\n";
                clearStack(st);
                return false;
            }
            pushNum(st,v);
        }
    }

    if(count==0){
        cout << "Помилка у виразі: порожній вираз.\n";
        return false;
    }

    int left=0;
    for(NumNode *p=st.top;p!=nullptr;p=p->next) left++;
    if(left!=1){
        cout << "Помилка у виразі: у стеку залишилось чисел: " << left << ", а має бути одне.\n";
        clearStack(st);
        return false;
    }

    popNum(st,res);
    if(res.toKop()==0){
        cout << "Помилка у виразі: результат 0.00.\n";
        return false;
    }
    return true;
}

//читання даних
bool readLine(char *dest,int size){
    cin.getline(dest,size);
    if(cin.eof()) return false;
    if(cin.fail()){
        cin.clear();
        cin.ignore(1000,'\n');
        return false;
    }
    return true;
}

// рядок з цифр
bool parseInt(const char *s,int &value){
    int len=strlen(s);
    if(len<1||len>9) return false;
    value=0;
    for(int i=0;i<len;i++){
        if(!isdigit((unsigned char)s[i])) return false;
        value=value*10+(s[i]-'0');
    }
    return true;
}

bool readClientName(char *dest){
    cout << "Ім'я клієнта: ";
    bool ok=readLine(dest,16);
    int len=strlen(dest);
    if(len<1) ok=false;
    for(int i=0;i<len;i++){
        if(!isalpha((unsigned char)dest[i])) ok=false;
    }
    if(!ok){
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
    }
    return ok;
}

bool readPhoneNumber(char *dest){
    cout << "Телефон (10 цифр): ";
    bool ok=readLine(dest,11);
    if(strlen(dest)!=10||dest[0]!='0') ok=false;
    for(int i=0;i<10;i++){
        if(!isdigit((unsigned char)dest[i])) ok=false;
    }
    if(!ok){
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
    }
    return ok;
}

int daysInMonth(int month,int year){
    if(month==2){
        if(year%4==0) return 29;
        return 28;
    }
    if(month==4||month==6||month==9||month==11) return 30;
    return 31;
}

bool readDate(Date &d){
    cout << "Дата прийому (ДД.ММ.РРРР): ";
    char t[11];
    bool ok=readLine(t,11);
    if(strlen(t)!=10||t[2]!='.'||t[5]!='.') ok=false;
    for(int i=0;i<10;i++){
        if(i==2||i==5) continue;
        if(!isdigit((unsigned char)t[i])) ok=false;
    }
    if(!ok){
        cout << "Помилка: дата має бути рівно у форматі ДД.ММ.РРРР.\n";
        return false;
    }

    d.day=(t[0]-'0')*10+(t[1]-'0');
    d.month=(t[3]-'0')*10+(t[4]-'0');
    d.year=(t[6]-'0')*1000+(t[7]-'0')*100+(t[8]-'0')*10+(t[9]-'0');

    if(d.year<2000||d.year>2099||d.month<1||d.month>12||d.day<1||d.day>daysInMonth(d.month,d.year)){
        cout << "Помилка: некоректна дата.\n";
        return false;
    }
    return true;
}

bool readDeviceInfo(Order &o){
    char buf[24];
    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    int t=0;
    if(!readLine(buf,24)||!parseInt(buf,t)||t<1||t>3){
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";
        return false;
    }
    o.type=(DeviceType)t;

    if(o.type==DeviceType::PHONE){
        cout << "Останні 6 цифр IMEI: ";
        bool ok=readLine(o.device.imei,7);
        if(strlen(o.device.imei)!=6) ok=false;
        for(int i=0;i<6;i++){
            if(!isdigit((unsigned char)o.device.imei[i])) ok=false;
        }
        if(!ok){
            cout << "Помилка: IMEI має складатися з 6 цифр.\n";
            return false;
        }
        return true;
    }

    if(o.type==DeviceType::LAPTOP){
        cout << "Серійний номер (до 11 символів): ";
        bool ok=readLine(o.device.serial,12);
        int len=strlen(o.device.serial);
        if(len<1) ok=false;
        for(int i=0;i<len;i++){
            char c=o.device.serial[i];
            if(!isdigit((unsigned char)c)&&!(c>='A'&&c<='Z')) ok=false;
        }
        if(!ok){
            cout << "Помилка: серійний номер — від 1 до 11 великих латинських літер або цифр.\n";
            return false;
        }
        return true;
    }

    // телевізор
    cout << "Діагональ (від 19 до 100 дюймів): ";
    int inches=0;
    if(!readLine(buf,24)||!parseInt(buf,inches)||inches<19||inches>100){
        cout << "Помилка: діагональ має бути числом від 19 до 100.\n";
        return false;
    }
    o.device.inches=inches;
    return true;
}

bool readProblem(char *dest){
    cout << "Опис несправності: ";
    bool ok=readLine(dest,81);
    if(strlen(dest)<1) ok=false;
    if(!ok){
        cout << "Помилка: опис має бути від 1 до 80 байтів.\n";
    }
    return ok;
}

bool readPriority(int &prio){
    char buf[8];
    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if(!readLine(buf,8)||!parseInt(buf,prio)||prio<1||prio>3){
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return false;
    }
    return true;
}

bool readPrice(Money &price){
    char expr[128];
    cout << "Вартість (обернений польський запис): ";
    if(!readLine(expr,128)){
        cout << "Помилка у виразі: вираз задовгий.\n";
        return false;
    }
    return evalRPN(expr,price);
}

//запис замовлення в кінець журналу
void appendOrder(OrderList &journal,orderNode *node){
    node->next=nullptr;
    node->prev=journal.tail;      
    if(journal.tail==nullptr){
        journal.head=node;      
    }else{
        journal.tail->next=node; 
    }
    journal.tail=node;
    journal.size++;
}

//вилучення замовлення з журналіу
void unlinkOrder(OrderList &list,orderNode *node){
    if(node->prev!=nullptr){
        node->prev->next=node->next;
    }else{
        list.head=node->next;
    }
    if(node->next!=nullptr){
        node->next->prev=node->prev;
    }else{
        list.tail=node->prev;
    }
    list.size--;
}

void enqueueOrder(OrderQueue &queue,Order *o){
    QNode *n=new QNode;
    n->order=o;
    n->next=nullptr;

    if(queue.head==nullptr||o->priority>queue.head->order->priority){
        n->next=queue.head;
        queue.head=n;
    }else{
        QNode *p=queue.head;
        while(p->next!=nullptr&&p->next->order->priority>=o->priority){
            p=p->next;
        }
        n->next=p->next;
        p->next=n;
    }
    queue.size++;
}

void removeFromQueue(OrderQueue &queue,Order *o){
    QNode *prevQ=nullptr;
    QNode *q=queue.head;
    while(q!=nullptr&&q->order!=o){
        prevQ=q;
        q=q->next;
    }
    if(q==nullptr) return;
    if(prevQ==nullptr){
        queue.head=q->next;
    }else{
        prevQ->next=q->next;
    }
    delete q;
    queue.size--;
}


void pushAction(ActionStack &actions,ActionKind kind,const Order &o){
    Action *a=new Action;
    a->kind=kind;
    a->copy=o;
    a->next=actions.top;
    actions.top=a;
}

bool readMasters(Master *&head,int count){
    char line[128];
    char names[5][24];
    int n=0;
    cout << "Імена майстрів через пробіл: ";
    bool ok=readLine(line,128);
    bool dup=false;

    if(!ok){
        cout << "Помилка: кількість імен має дорівнювати " << count << ", кожне ім'я з латинських літер, до 23 символів." << endl;
        return false;
    }

    char *word=strtok(line," ");
    while(word!=nullptr){
        if(n==count||strlen(word)>23){
            ok=false;
        }else{
            for(int i=0;i<(int)strlen(word);i++){
                if(!isalpha((unsigned char)word[i])) ok=false;
            }
            for(int j=0;j<n;j++){
                if(strcmp(names[j],word)==0) dup=true;
            }
            strcpy(names[n],word);
            n++;
        }
        word=strtok(nullptr," ");
    }
    if(n!=count) ok=false;

    if(dup){
        cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
        return false;
    }
    if(!ok){
        cout << "Помилка: кількість імен має дорівнювати " << count << ", кожне ім'я з латинських літер, до 23 символів." << endl;
        return false;
    }
    //зв'язуємо в список нові вузли майстрів
    Master *first=nullptr;
    Master *last=nullptr;
    for(int i=0;i<count;i++){
        Master *node=new Master;
        strcpy(node->names,names[i]);
        node->done=0;
        node->revenue={0,0};
        node->next=nullptr;
        if(first==nullptr){
            first=node;
        }else{
            last->next=node;
        }
        last=node;
    }
    last->next=first;
    head=first;
    return true;
}

bool addOrder(OrderList &journal,OrderQueue &queue,ActionStack &actions){
    static int nextId=101;
    Order o{};

    if(!readClientName(o.client.name)) return false;
    if(!readPhoneNumber(o.client.phone)) return false;
    if(!readDate(o.date)) return false;
    if(!readDeviceInfo(o)) return false;
    if(!readProblem(o.problem)) return false;
    if(!readPriority(o.priority)) return false;
    if(!readPrice(o.price)) return false;

    o.num=nextId;
    nextId++;
    o.status=Status::WAITING;

    orderNode *node=new orderNode;
    node->data=o;
    appendOrder(journal,node);
    enqueueOrder(queue,&node->data);
    pushAction(actions,ActionKind::ADD,o);

    cout << "Замовлення №" << node->data.num << " додано: вартість " << node->data.price
         << " грн, у черзі на ремонт: " << queue.size << "." << endl;
    return true;
}

void printJournal(const OrderList &journal, const OrderQueue &queue){
    if(journal.size == 0){
        cout << "Журнал порожній." << endl;
        return;
    }

    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+" << endl;
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |" << endl;
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+" << endl;

    for(orderNode *p = journal.head; p != nullptr; p = p->next){
        cout << p->data << endl;
    }

    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+" << endl;
    cout << "Усього замовлень: " << journal.size << ", у черзі на ремонт: " << queue.size << endl;
}

bool asignOrder(OrderQueue &queue, const Master *curMaster){
    if(queue.head==nullptr){
        cout << "Помилка: немає замовлень в черзі." << endl;
        return false;
    }
    QNode *front=queue.head;
    Order *o=front->order;

    o->status=Status::REPAIR;
    strcpy(o->master,curMaster->names);

    queue.head=front->next;
    queue.size--;

    cout << "Замовлення №" << o->num << " (пріоритет " << o->priority << ") передано майстру " << curMaster->names << '.' << endl;
    cout << "Несправність: ";
    int len = strlen(o->problem);
    for(int i=0;i<len;i++){
        cout << o->problem[i];
    }
    cout << endl;
    cout << "У черзі залишилося: " << queue.size << endl;

    delete front;
    return true;
}


orderNode *findById(const OrderList &list, int id){
    for(orderNode *cur=list.head; cur != nullptr;cur = cur->next){
        if(cur->data.num == id){
            return cur;
        }
    }
    return nullptr;
}

void endRepair(const OrderList &list,Master *head){
    char buf[16];
    int id=0;
    cout << "Номер замовлення: ";
    if(!readLine(buf,16)||!parseInt(buf,id)){
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }

    orderNode *o=findById(list,id);
    if(o==nullptr){
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if(o->data.status==Status::WAITING){
        cout << "Замовлення №" << id << " ще не передано майстру." << endl;
        return;
    }
    if(o->data.status==Status::DONE){
        cout << "Замовлення №" << id << " уже завершено." << endl;
        return;
    }
    o->data.status=Status::DONE;
    //шукаємо майстра до замикання кільця
    Master *p=head;
    do{
        if(strcmp(p->names,o->data.master)==0){
            p->done+=1;
            p->revenue=p->revenue+o->data.price;
            cout << "Ремонт замовлення №" << id << " завершено. Майстер " << p->names
                 << ": виконано " << p->done << ", виручка " << p->revenue << " грн." << endl;
            return;
        }
        p=p->next;
    }while(p!=head);
}

void deleteOrder(OrderList &list,OrderQueue &queue,ActionStack &actions){
    char buf[16];
    int id=0;
    cout << "Номер замовлення: ";
    if(!readLine(buf,16)||!parseInt(buf,id)){
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }

    orderNode *node=findById(list,id);
    if(node==nullptr){
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if(node->data.status!=Status::WAITING){
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }

    removeFromQueue(queue,&node->data);
    unlinkOrder(list,node);
    pushAction(actions,ActionKind::REMOVE,node->data);
    delete node;

    cout << "Замовлення №" << id << " видалено. У журналі: " << list.size << ", у черзі: " << queue.size << "." << endl;
}

void undoLast(OrderList &list,OrderQueue &queue,ActionStack &actions){
    if(actions.top==nullptr){
        cout << "Немає дій для скасування." << endl;
        return;
    }
    Action *a=actions.top;
    actions.top=a->next;
    int num=a->copy.num;

    if(a->kind==ActionKind::ADD){
        orderNode *node=findById(list,num);
        if(node==nullptr){
            cout << "Замовлення №" << num << " вже немає в журналі." << endl;
        }else if(node->data.status!=Status::WAITING){
            cout << "Додавання замовлення №" << num << " скасувати неможливо: його вже передано майстру." << endl;
        }else{
            removeFromQueue(queue,&node->data);
            unlinkOrder(list,node);
            delete node;
            cout << "Додавання замовлення №" << num << " скасовано. У журналі: " << list.size << ", у черзі: " << queue.size << "." << endl;
        }
    }else{
        orderNode *node=new orderNode;
        node->data=a->copy;
        appendOrder(list,node);
        enqueueOrder(queue,&node->data);
        cout << "Скасовано видалення замовлення №" << num << ": його повернуто в кінець журналу і в чергу." << endl;
    }
    delete a;
}

bool comesBefore(const Order *a,const Order *b){
    if(b->price<a->price) return true;
    if(a->price<b->price) return false;
    return a->num<b->num;
}

void sortOrders(Order **arr,int n){
    for(int i=1;i<n;i++){
        Order *key=arr[i];
        int j=i-1;
        while(j>=0&&comesBefore(key,arr[j])){
            arr[j+1]=arr[j];
            j--;
        }
        arr[j+1]=key;
    }
}

Money revenue(const orderNode *p){
    if(p==nullptr) return Money{0,0};
    Money rest=revenue(p->next);
    if(p->data.status==Status::DONE) return rest+p->data.price;
    return rest;
}

void report(const OrderList &journal,const Master *curMaster){
    if(journal.size==0){
        cout << "Журнал порожній." << endl;
        return;
    }

    Order **arr=new Order*[journal.size];
    int i=0;
    for(orderNode *p=journal.head;p!=nullptr;p=p->next){
        arr[i]=&p->data;
        i++;
    }
    sortOrders(arr,journal.size);

    cout << "Замовлення за вартістю:" << endl;
    for(int k=0;k<journal.size;k++){
        cout << "  №" << arr[k]->num << "  " << arr[k]->price << " грн  " << statusName(arr[k]->status) << endl;
    }
    cout << "Різниця між найдорожчим і найдешевшим: " << (arr[0]->price-arr[journal.size-1]->price) << " грн" << endl;
    delete[] arr;

    cout << "Виручка за завершеними ремонтами: " << revenue(journal.head) << " грн" << endl;

    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    const Master *p=curMaster;
    do{
        cout << "  " << left << setw(12) << p->names << "виконано: " << p->done
             << ", виручка: " << p->revenue << " грн" << endl;
        p=p->next;
    }while(p!=curMaster);
}

void reverseJournal(OrderList &list){
    if(list.size==0){
        cout << "Журнал порожній." << endl;
        return;
    }

    orderNode *p=list.head;
    while(p!=nullptr){
        orderNode *nxt=p->next;
        p->next=p->prev;
        p->prev=nxt;
        p=nxt;
    }

    orderNode *tmp=list.head;
    list.head=list.tail;
    list.tail=tmp;

    cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head->data.num
         << ", останнім №" << list.tail->data.num << "." << endl;
}

void freeAll(OrderList &journal,OrderQueue &queue,ActionStack &actions,Master *masters,int count){
    orderNode *p=journal.head;
    while(p!=nullptr){
        orderNode *nxt=p->next;
        delete p;
        p=nxt;
    }

    QNode *q=queue.head;
    while(q!=nullptr){
        QNode *nxt=q->next;
        delete q;
        q=nxt;
    }

    Action *a=actions.top;
    while(a!=nullptr){
        Action *nxt=a->next;
        delete a;
        a=nxt;
    }

    Master *m=masters;
    for(int i=0;i<count;i++){
        Master *nxt=m->next;
        delete m;
        m=nxt;
    }
}


int main(){
    OrderList journal;
    OrderQueue queue;
    ActionStack actions;
    Master *masters=nullptr;
    const Master *curMaster=nullptr;
    int mastersCount=0;
    char buf[128];

    cout << "Кількість майстрів (від 1 до 5): ";
    if(!readLine(buf,128)||!parseInt(buf,mastersCount)||mastersCount<1||mastersCount>5){
        cout << "Помилка: кількість майстрів має бути від 1 до 5." << endl;
        return 1;
    }
    if(!readMasters(masters,mastersCount)){
        return 1;
    }
    curMaster=masters;

    while(true){
        cout << "\n1 Додати замовлення\n2 Журнал замовлень\n3 Видати замовлення майстру\n"
             << "4 Завершити ремонт\n5 Видалити замовлення\n6 Скасувати останню дію\n"
             << "7 Звіт\n8 Розвернути журнал\n0 Вийти\nВаш вибір: ";

        if(!readLine(buf,128)){
            if(cin.eof()) break;
            cout << "Помилка: введіть номер пункту меню." << endl;
            continue;
        }
        int choice=0;
        if(!parseInt(buf,choice)){
            cout << "Помилка: введіть номер пункту меню." << endl;
            continue;
        }
        if(choice==0) break;

        switch(choice){
            case 1:
                addOrder(journal,queue,actions);
                break;
            case 2:
                printJournal(journal,queue);
                break;
            case 3:
                if(asignOrder(queue,curMaster)){
                    curMaster=curMaster->next;
                }
                break;
            case 4:
                endRepair(journal,masters);
                break;
            case 5:
                deleteOrder(journal,queue,actions);
                break;
            case 6:
                undoLast(journal,queue,actions);
                break;
            case 7:
                report(journal,curMaster);
                break;
            case 8:
                reverseJournal(journal);
                break;
            default:
                cout << "Помилка: пункту " << choice << " немає в меню." << endl;
        }
    }

    freeAll(journal,queue,actions,masters,mastersCount);
    return 0;
}
