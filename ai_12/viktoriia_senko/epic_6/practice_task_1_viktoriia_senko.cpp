/*"Сервісний центр: черга ремонтів"
Автор:Сенько Вікторія
Група: ШІ-12 group3*/
#include <iostream>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <iomanip>
using namespace std;
const int MaxKop = 10000000;

enum class DeviceType{PHONE = 1, LAPTOP, TV};
enum class Status{ WAITING, REPAIR, DONE};
enum class ActionType{ADD, REMOVE};

struct Money{
    int hrn; 
    int kop;
};
struct Date{
    int day;
    int month; 
    int year;
};
struct Client{
    char Clname[16];
    char number[11];
};
union DeviceInfo{
    int imei;
    char serial[12];
    int inches;
};
struct Order{
    int id;
    Client client;
    Date date;
    DeviceType type;
    DeviceInfo info;
    char problem[81];
    int priority;
    Money price;
    Status status;
    char master[24];
};

int toKop(const Money &m){
    return m.hrn*100+m.kop;
}

Money fromKop(int total){
    Money result;
    result.hrn=total/100;
    result.kop=total%100;
    return result;
}
Money operator+(const Money &a, const Money &b){
    return fromKop(toKop(a) + toKop(b));
}
Money operator-(const Money &a, const Money &b){
    return fromKop(toKop(a) - toKop(b));
}
Money operator*(const Money &a, int k){
    return fromKop(toKop(a)*k);
}
bool operator<(const Money &a, const Money &b){
    return toKop(a)<toKop(b);
}
ostream &operator<<(ostream &os, const Money &m){
    os<<m.hrn<<".";
    if(m.kop<10) os<<"0";
    os << m.kop;
    return os;
}
void moneyToStr(const Money &m, char *buf){
    sprintf(buf, "%d.%02d", m.hrn, m.kop);
}
struct NumNode {
    Money value;         
    NumNode *next;    
};
void push(NumNode *&top, const Money &m){
    NumNode *p=new NumNode;
    p->value=m;
    p->next= top;
    top = p;
}
bool pop(NumNode *&top, Money &out){
    if(top == nullptr) return false;
    out = top->value;
    NumNode *node = top;
    top = top->next;
    delete node;
    return true;
}
void freeStack(NumNode *&top){
    Money temporary;
    while(top !=nullptr){
        pop(top, temporary);
    }
}
int parseMoney(const char *tok, Money &out){
    int i = 0;
    int hrn = 0;
    int digits = 0;
    bool tooBig = false;
    while(isdigit(static_cast<unsigned char>(tok[i]))){
        if(digits<6) hrn = hrn*10 + (tok[i]-'0');
        else tooBig=true;
        digits++;
        i++;
    }
    if(digits == 0) return 1;  
    int fracDigits=0;
    int kop=0;
    if(tok[i]=='.'){
        i++;
        while(isdigit(static_cast<unsigned char>(tok[i]))){
            fracDigits++;
            if(fracDigits <= 2) kop = kop*10 + (tok[i]-'0');
            i++;
        }
        if(fracDigits == 0 || fracDigits>2) return 1;             
    if(fracDigits == 1) kop = kop*10; 
    } 
    if(tok[i] != '\0') return 1;                  
    if(tooBig || hrn*100 + kop > MaxKop) return 2;   
    out.hrn = hrn;
    out.kop = kop;
    return 0;
}
bool rpnFail(NumNode *&top){
    freeStack(top);
    return false;
}
bool evalRPN(const char *expr, Money &res){
    NumNode *top=nullptr;
    int i=0;
    while(expr[i]!='\0'){
        while(expr[i]==' ') i++;
        if(expr[i]=='\0') break;
        char tok[64];
        int len =0;
        while(expr[i] != ' ' && expr[i] != '\0'){
            if(len < 63) tok[len++] = expr[i];
            i++;
        }
        tok[len] = '\0';
        if(len==1 && (tok[0]=='+' || tok[0]=='-' || tok[0]=='*')){
            Money left, right, operationResult;
            if(!pop(top, right) || !pop(top, left)){
                cout<< "Помилка у виразі: для операції «"<< tok[0] <<"» бракує чисел."<<endl;
                return rpnFail(top);
            }
            if(tok[0]=='+'){
                operationResult=left+right;
            }
            else if(tok[0]=='-'){
                operationResult=left-right;
                if(operationResult<fromKop(0)){
                    cout<<"Помилка у виразі: проміжний результат від'ємний."<<endl;
                    return rpnFail(top);
                }
            }
            else{
                if(right.kop !=0 || right.hrn<1 || right.hrn>100){
                    cout<<"Помилка у виразі: множник має бути цілим числом від 1 до 100."<<endl;
                    return rpnFail(top);
                }   
                operationResult=left*right.hrn;
            }
            if(toKop(operationResult)>MaxKop){
                cout<<"Помилка у виразі: сума перевищує 100000.00 грн."<<endl;
                return rpnFail(top);
            }
            push(top, operationResult);
        }
        else{
            Money value;
            int k=parseMoney(tok, value);
            if(k==1){
                cout<<"Помилка у виразі: «"<<tok<<"» не є числом або операцією."<<endl;
                return rpnFail(top);
            }
            if(k==2){
                cout<<"Помилка у виразі: сума перевищує 100000.00 грн."<<endl;
                return rpnFail(top);
            }
            push(top, value);
        }
    }
    Money result;
    if(!pop(top, result)){
        cout<<"Помилка у виразі: порожній вираз."<<endl;
        return false;
    }
    int restNums=0;
    for(NumNode *p=top; p !=nullptr; p=p->next) restNums++;
    if(restNums>0){
        cout<<"Помилка у виразі: у стеку залишилося чисел: "<<restNums+1<<", а має бути одне."<<endl;
        return rpnFail(top); 
    }
    if(toKop(result)==0){
        cout<<"Помилка у виразі: кінцевий результат дорівнює 0.00 грн."<<endl;
        return false;
    }
    res=result;
    return true;
}
void menuPrint(){
    cout<<"----Меню-----"<<endl;
    cout<<"1 - Додати замовлення"<<endl;
    cout<<"2 - Журнал замовлень"<<endl;
    cout<<"3 - Видати замовлення майстру"<<endl;
    cout<<"4 - Завершити ремонт"<<endl;
    cout<<"5 - Видалити замовлення"<<endl;
    cout<<"6 - Скасувати останню дію"<<endl;
    cout<<"7 - Звіт"<<endl;
    cout<<"8 - Розвернути журнал"<<endl;
    cout<<"0 - Вийти"<<endl;
}

bool parseInt(const char *text, int &out){
    if(text == nullptr || text[0] == '\0') return false;
    int result = 0;
    for(int i = 0; text[i] != '\0'; i++){
        unsigned char c = static_cast<unsigned char>(text[i]);
        if(!isdigit(c)) return false;
        if (i >= 9) return false;
        result = result*10 + (c-'0');
    }
    out = result;
    return true;
}
bool readLine(char *buf, int size){
    if(!cin.getline(buf, size)){
        if(cin.eof()) return false;
        cin.clear();
        cin.ignore(10000, '\n');
        buf[0]='\0';
    }
    return true;
}

struct OrderNode{
    Order data;
    OrderNode *prev;
    OrderNode *next;
};
struct OrderList{
    OrderNode *head=nullptr;
    OrderNode *tail=nullptr;
    int size=0;
};


void push(OrderList &list, const Order &order){
    OrderNode *ANode = new OrderNode;
    ANode->data =order;
    ANode->prev = list.tail;
    ANode->next = nullptr;
    if(list.tail!= nullptr){
        list.tail->next = ANode;
    } 
    else{
        list.head = ANode;
    }
    list.tail = ANode;
    list.size++;
}
OrderNode* findById(const OrderList &list, int id) {
    for (OrderNode *p = list.head; p !=nullptr; p = p->next){
        if (p->data.id == id) return p;
    }   
    return nullptr; 
}   
void removeNode(OrderList &list, OrderNode *node){
    if(node->prev != nullptr){
         node->prev->next = node->next;
        }
    else {
        list.head = node->next;
    }
    if(node->next != nullptr){
         node->next->prev = node->prev;
    }
    else {
        list.tail = node->prev;
    }
    delete node;
    list.size--;
}
void reverseList(OrderList &list){
    OrderNode *p=list.head;
    while(p!=nullptr){
        OrderNode *oldNext=p->next;
        p->next = p->prev;
        p->prev=oldNext;
        p=oldNext;
    }
    OrderNode *t =list.head;
    list.head = list.tail;
    list.tail=t;

}

void FreeList(OrderList &list){
    while(list.head != nullptr){
        OrderNode *p= list.head;
        list.head = p->next;
        delete p;
    }
    list.tail=nullptr;
    list.size =0;
}
//Приортітетна черга
struct QNode{
    Order *order;
    QNode *next;
};

void enqueue(QNode *&head, Order *o){
    QNode *n= new QNode;
    n->order=o;
    n->next=nullptr;
    if(head==nullptr || head->order->priority < o->priority){
        n->next=head;
        head=n;
        return;
    }
    QNode *p=head;
    while(p->next !=nullptr && p->next->order->priority >= o->priority){
        p=p->next;
    }
    n->next=p->next;
    p->next=n;
}
Order *dequeue(QNode *&head){
    if(head == nullptr) return nullptr;
    QNode *n = head;
    Order *o= n->order;
    head = n->next;
    delete n;
    return o;
}
bool removeFromQueue(QNode *&head, const Order *o){
    QNode *prev = nullptr;
    for(QNode *p=head; p !=nullptr; prev=p, p=p->next){
        if(p->order==o){
            if(prev == nullptr) head = p->next;
            else prev->next=p->next;
            delete p;
            return true;
        }
    }
    return false;
}

int queueSize(const QNode *head){
    int c=0;
    for(const QNode *p=head; p !=nullptr; p=p->next) c++;
    return c;
}
void freeQueue(QNode *&head){
    while(head !=nullptr) dequeue(head);
}
struct Master{
    char name[24];
    int done;
    Money revenue;
    Master *next;
};
Master *buildMaster(char names[][24], int n){
    Master *first=nullptr, *last=nullptr;
    for(int i=0; i<n; i++){
        Master *m =new Master;
        strcpy(m->name, names[i]);
        m->done=0;
        m->revenue=fromKop(0);
        m->next=nullptr;
        if(first==nullptr) first=m;
        else last->next=m;
        last=m;
    }
    last->next=first;
    return first;
}
Master *findMaster(Master *start, const char *name){
    if(start == nullptr) return nullptr;
    Master *p =start;
    do{
        if(strcmp(p->name, name)==0) return p;
        p=p->next;
    }while(p !=start);
    return nullptr;
}
void freeMasters(Master *&start){
    if(start==nullptr) return;
    Master *p = start->next;
    while(p!=start){
        Master *nx=p->next;
        delete p;
        p=nx;
    }
    delete start;
    start=nullptr;
}
struct Action{
    ActionType type;
    Order order;
    Action *next;
};
void pushAction(Action *&top, ActionType type, const Order &o){
    Action *a= new Action;
    a->type=type;
    a->order=o;
    a->next=top;
    top=a;
}
bool popAction(Action *&top, Action &out){
    if(top==nullptr) return false;
    Action *a=top;
    out=*a;
    top=a->next;
    delete a;
    return true;
}
void freeAction(Action *&top){
    Action temp;
    while(popAction(top, temp)){}
}
struct ServiceCenter{
    OrderList journal;
    QNode *queue=nullptr;
    Master *nextMaster = nullptr;
    Action *actions=nullptr;
    int nextId=101;
};
const char *typeName(DeviceType t){
    switch(t){
        case DeviceType::PHONE: return "PHONE";
        case DeviceType::LAPTOP: return "LAPTOP";
        case DeviceType::TV: return "TV";
    }
    return "?";
}
const char *statusName(Status s){
    switch(s){
        case Status::WAITING: return "WAITING";
        case Status::REPAIR: return "REPAIR";
        case Status::DONE: return "DONE";
    }
    return "?";
}
ostream &operator<<(ostream &os, const Order &o){
    char details[32];
    char date[16];
    char price[16];
    if(o.type==DeviceType::PHONE) sprintf(details, "IMEI %06d", o.info.imei);
    else if(o.type==DeviceType::LAPTOP) sprintf(details, "SN %s", o.info.serial);
    else sprintf(details, "%d inch", o.info.inches);
    sprintf(date, "%02d.%02d.%04d",o.date.day, o.date.month, o.date.year );
    moneyToStr(o.price, price);
    os << "| " << right << setw(3) << o.id
       << " | " << left << setw(15) << o.client.Clname
       << " | " << setw(10) << o.client.number
       << " | " << setw(10) << date
       << " | " << setw(6) << typeName(o.type)
       << " | " << setw(14) << details
       << " | " << right << setw(2) << o.priority
       << " | " << left << setw(7) << statusName(o.status)
       << " | " << right << setw(9) << price << " |";
    return os;
}

bool WordCheck(const char *s, int Min, int Max ){
    int length=strlen(s);
    if(length>Max || length<Min) return false;
    for(int i=0; i<length; i++){
        unsigned char c=static_cast<unsigned char>(s[i]);
        if(c>=128 || !isalpha(c)) return false;
    }
    return true;
}

bool PhoneNumber(const char *s){
    if(strlen(s)!=10 || s[0]!='0') return false;
    for(int i=0; i<10; i++){
        if(!isdigit(static_cast<unsigned char>(s[i]))) return false;
    }
    return true;
}
bool LeapYear(int year){
    return(year%4==0 && year%100 !=0) || year%400==0;
}
int parseDate(const char *s, Date &d){
    if(strlen(s)!=10 || s[2]!='.' || s[5]!='.') return 1;
    for(int i=0; i<10; i++){
        if(i==2 || i==5) continue;
        if(!isdigit(static_cast<unsigned char>(s[i]))) return 1;
    }
    int day=(s[0]-'0')*10 + (s[1]-'0');
    int month=(s[3]-'0')*10 +(s[4]-'0');
    int year=(s[6]-'0')*1000 + (s[7]-'0')*100 + (s[8]-'0')*10 + (s[9]-'0');
    if(year<2000 || year>2099 || month<1 || month>12) return 2;
    int daysInMonth[12]={31,28,31,30,31,30,31,31,30,31,30,31};
    int MaxDayInMonth = daysInMonth[month-1];
    if(month==2 && LeapYear(year)) MaxDayInMonth=29;
    if(day<1 || day>MaxDayInMonth) return 2;
    d.day=day;
    d.month=month;
    d.year=year;
    return 0;
}

bool checkSerial(const char *s){
    int length=strlen(s);
    if(length<1 || length>11) return false;
    for(int i=0; i<length; i++){
        unsigned char c=static_cast<unsigned char>(s[i]);
        if(!isupper(c) && !isdigit(c)) return false;    
    }
    return true;
}

int readMasters(const char *line, int n, char names[][24]){
    int count =0;
    int i=0;
    while(line[i] != '\0'){
        while(line[i] ==' ') i++;
        if(line[i]=='\0') break;

        int start = i;
        while(line[i]!=' ' && line[i] !='\0') i++;
        int length = i - start;
        if(length>23) return 1;

        for(int j=start; j<i; j++){
            unsigned char c = static_cast<unsigned char>(line[j]);
            if(c >= 128 || !isalpha(c)) return 1;   
        }

        if(count>=n) return 1;

        strncpy(names[count], line+start, length);
        names[count][length]='\0';
        count++;}
        if(count !=n) return 1;

        for(int k=0; k<n; k++){
            for(int t=k+1; t<n; t++){
                if(strcmp(names[k], names[t])==0) return 2;
            }
        }
        return 0;
    }
void AddOrder(ServiceCenter &serCen){
    char text[256];
    Order o;
    memset(&o, 0, sizeof(o));
    cout<<"Ім'я клієнта: ";
    if(!readLine(text, 256)) return;
    if(!WordCheck(text, 1, 15)) {
        cout<<"Помилка: ім'я має містити від 1 до 15 латинських літер."<<endl;
        return;
    }
    strcpy(o.client.Clname, text);

    cout<<"Телефон (10 цифр): ";
    if(!readLine(text, 256)) return;
    if(!PhoneNumber(text)){
        cout<<"Помилка: номер телефону має складатися з 10 цифр і починатися з 0."<<endl;
        return;
    }
    strcpy(o.client.number, text);

    cout<<"Дата прийому (ДД.ММ.РРРР): ";
    if(!readLine(text, 256)) return;
    int prday = parseDate(text, o.date);
    if(prday ==1){
        cout<<"Помилка: дата має бути у форматі ДД.ММ.РРРР."<<endl;
        return;
    }
    if(prday ==2){
        cout<<"Помилка: некоректна дата."<<endl;
        return;
    }

    cout<<"Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    if(!readLine(text, 256)) return;
    int devType;
    if(!parseInt(text,devType) || devType<1 || devType>3){
        cout<<"Помилка: тип пристрою має бути 1,2 або 3."<<endl;
        return;
    }
    o.type = static_cast<DeviceType>(devType);
    if(o.type == DeviceType::PHONE){
        cout<<"Останні 6 цифр IMEI: ";
        if(!readLine(text, 256)) return;
        if(strlen(text) !=6 || !parseInt(text, o.info.imei)){
            cout<<"Помилка: IMEI має містити 6 цифр."<<endl;
            return;
        }
    }
    else if(o.type == DeviceType::LAPTOP){
        cout<<"Серійний номер: ";
        if(!readLine(text, 256)) return;
        if(!checkSerial(text)){
            cout<<"Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр."<<endl;
            return;
        }
        strcpy(o.info.serial, text);
    }
    else{
        cout<<"Діагональ (дюймів):";
        if(!readLine(text, 256)) return;
        int inch;
        if(!parseInt(text, inch)|| inch<19 || inch>100){
            cout<<"Помилка: діагональ має бути цілим числом від 19 до 100."<<endl;
            return;
        }
        o.info.inches = inch;
    }
    cout<<"Опис несправності: ";
    if(!readLine(text, 256)) return;
    int description = strlen(text);
    if(description<1 || description>80){
        cout<<"Помилка: опис має містити від 1 до 80 літер."<<endl;
        return;
    }
    strcpy(o.problem, text);

    cout<<"Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if(!readLine(text, 256)) return;
    if(!parseInt(text, o.priority)|| o.priority<1 || o.priority>3){
        cout<<"Помилка: пріоритет має бути 1,2 або 3."<<endl;
        return;
    }
    cout<<"Вартість (обернений польський запис): ";
    if(!readLine(text, 256)) return;
    if(!evalRPN(text, o.price)) return;
    o.id = serCen.nextId++;
    o.status = Status::WAITING;
    o.master[0]='\0';

    push(serCen.journal, o);
    enqueue(serCen.queue, &serCen.journal.tail->data);
    pushAction(serCen.actions, ActionType::ADD, o);

    cout<<"Замовлення №"<< o.id<<" додано: вартість "<<o.price<<" грн, у черзі на ремонт: "<<queueSize(serCen.queue)<<endl;
}

void printJournal(const ServiceCenter &serCen){
    if(serCen.journal.size ==0){
        cout<<"Журнал порожній."<<endl;
        return;
    }
    cout<<"+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+"<<endl;
    cout<<"|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |"<<endl;
    cout<<"+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+"<<endl;
    for(const OrderNode *p=serCen.journal.head; p !=nullptr; p=p->next){
        cout<<p->data<<endl;
    }
    cout<<"+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+"<<endl;
    cout<<"Усього замовлень: "<<serCen.journal.size<<" , у черзі на ремонт: "<<queueSize(serCen.queue)<<endl;
}

void assignOrder(ServiceCenter &serCen){
    Order *o=dequeue(serCen.queue);
    if(o == nullptr){
        cout<<"Черга порожня."<<endl;
        return;
    }
    Master *m= serCen.nextMaster;
    strcpy(o->master, m->name);
    o->status= Status::REPAIR;
    serCen.nextMaster=m->next;

    cout<<"Замовлення №"<<o->id<<" (пріоритет "<<o->priority<<") передано майстру "<< m->name<<"."<<endl;
    cout<<"Несправність: "<< o->problem <<endl;
    cout<<"У черзі залишилось: "<<queueSize(serCen.queue)<<endl;
}

bool readOrderID(int &id){
    char text[256];
    cout<<"Номер замовлення: ";
    if(!readLine(text, 256)) return false;
    if(!parseInt(text, id)){
        cout<<"Помилка: номер замовлення має бути цілим числом."<<endl;
        return false;
    }
    return true;
}

void finishRepair(ServiceCenter &serCen){
    int id;
    if(!readOrderID(id)) return;
    OrderNode *node = findById(serCen.journal, id);
    if(node==nullptr){
        cout<<"Замовлення №"<<id<<" не знайдено."<<endl;
        return;
    }
    Order &o=node->data;
    if(o.status==Status::WAITING){
        cout<<"Замовлення №"<<id<<" ще не передано майстру."<<endl;
        return;
    }
    if(o.status==Status::DONE){
        cout<<"Замовлення №"<<id<<" уже завершено."<<endl;
        return;
    }
    Master *m=findMaster(serCen.nextMaster, o.master);
    o.status= Status::DONE;
    if(m !=nullptr){
        m->done++;
        m->revenue=m->revenue+o.price;
        cout<<"Ремонт замовлення №"<< id <<" завершено. Майстер "<< m->name <<": виконано "<< m->done<<", виручка "<<m->revenue<<" грн."<<endl;
    }
}

void deleteOrder(ServiceCenter &serCen){
    int id;
    if(!readOrderID(id)) return;
    OrderNode *node = findById(serCen.journal, id);
    if(node == nullptr){
        cout<<"Замовлення №"<< id<<" не знайдено."<<endl;
        return;
    }
    if(node->data.status != Status::WAITING){
        cout<<"Видалити можна лише замовлення, яке очікує в черзі."<< endl;
        return;
    }
    pushAction(serCen.actions, ActionType::REMOVE, node->data);
    removeFromQueue(serCen.queue, &node->data);
    removeNode(serCen.journal, node);
    cout<<"Замовлення №"<<id<<" видалено. У журналі: "<< serCen.journal.size<<", у черзі: "<<queueSize(serCen.queue)<<endl;
}
void UndoAction(ServiceCenter &serCen){
    Action act;
    if(!popAction(serCen.actions, act)){
        cout<<"Немає дій для скасування."<<endl;
        return;
    }
    if(act.type == ActionType::ADD){
        OrderNode *node = findById(serCen.journal, act.order.id);
        if(node==nullptr){
            cout<<"Замовлення №"<<act.order.id<<" вже немає у журналі."<<endl;
            return;
        }
        if(node->data.status != Status::WAITING){
            cout<<"Додавання замовлення №"<< act.order.id<<" скасувати неможливо: його вже передано майстру."<<endl;
            return;
        }
        removeFromQueue(serCen.queue, &node->data);
        removeNode(serCen.journal, node);
        cout<<"Скасовано додавання замовлення №"<< act.order.id<<": його вилучено з журналу і черги."<<endl;

    }
    else{
        push(serCen.journal, act.order);
        enqueue(serCen.queue, &serCen.journal.tail->data);
        cout<<"Скасовано видалення замовлення №"<<act.order.id<<": його повернено в кінець журналу і в чергу."<<endl;
    }
    
}

Money revenue(const OrderNode *p){
    if(p==nullptr) return fromKop(0);
    Money rest=revenue(p->next);
    if(p->data.status == Status::DONE) return p->data.price+rest;
    return rest;
}

bool goesBefore(const Order *a, const Order *b){
    if(b->price <a->price) return true;
    if(a->price < b->price) return false;
    return a->id < b->id;
}

void Report(const ServiceCenter &serCen){
    int n=serCen.journal.size;
    if(n==0) cout<<"Журнал порожній."<<endl;
    else {
        Order **arr= new Order *[n];
        int k=0;
        for(OrderNode *p=serCen.journal.head; p != nullptr; p=p->next){
            arr[k++]=&p->data;
        }
        for(int i=0; i<n; i++){
            Order *key=arr[i];
            int j=i-1;
            while(j>=0 && goesBefore(key, arr[j])){
                arr[j+1]=arr[j];
                j--;
            }
            arr[j+1]=key;
        }
        cout <<"Замовлення за вартістю: "<<endl;
        char price[256];
        for(int i=0; i<n; i++){
            moneyToStr(arr[i]->price, price);
            cout<<" №"<<arr[i]->id<<" "<< right<<setw(10) <<price<<" грн "<<statusName(arr[i]->status)<<endl;
        }
        Money difference =arr[0]->price -arr[n-1]->price;
        cout<<"Різниця між найдорожчим і найдешевшим:"<< difference<<" грн"<<endl;
        delete[] arr;
    }

    cout<<"Виручка за завершеними ремонтами: "<<revenue(serCen.journal.head)<<" грн"<<endl;
    cout<<"Майстри починаючи з наступного в черзі: "<<endl;
    Master *m = serCen.nextMaster;

    do{
        cout<<"  "<< left << setw(13) << m->name<<" виконано:"<<m->done<<", виручка: "<<m->revenue<<" грн"<<endl;
        m=m->next;
    }while(m !=serCen.nextMaster);
    cout<<right;
}
void reverseJournal(ServiceCenter &serCen){
    if(serCen.journal.size == 0){
        cout<<"Журнал порожній."<<endl;
        return;
    }
    reverseList(serCen.journal);
    cout<<"Журнал розвернуто: тепер першим іде замовлення №"<< serCen.journal.head->data.id<<", останнім №"<<serCen.journal.tail->data.id<<"."<<endl;
}

void freeMemory(ServiceCenter &serCen){
    freeQueue(serCen.queue);
    FreeList(serCen.journal);
    freeAction(serCen.actions);
    freeMasters(serCen.nextMaster);
}

int main(){
    int n;
    char line[256];
    int menu;
    cout<<"Кількість майстрів (від 1 до 5): ";
    if(!readLine(line, 256) || !parseInt(line, n) || n < 1 || n > 5){
        cout<<"Помилка: кількість майстрів має бути цілим числом від 1 до 5."<<endl;
        return 1;
    }

    cout<<"Імена майстрів через пробіл: ";
    if(!readLine(line, 256)) return 1;
    char names[5][24];
    int res = readMasters(line, n, names);

    if(res == 1){
        cout << "Помилка: кількість імен має дорівнювати "<<n<<", кожне ім'я з латинських літер, до 23 символів."<<endl;
        return 1;
    }
    if(res == 2){
        cout << "Помилка: імена майстрів не повинні повторюватися."<<endl;
        return 1;
    }

    ServiceCenter serCen;
    serCen.nextMaster = buildMaster(names, n);

    bool running = true;
    while(running){
        menuPrint();
        cout<<"Ваш вибір: ";
        if(!readLine(line, 256)) break;

        if(!parseInt(line, menu)){
            cout <<"Помилка: введіть номер пункту меню."<<endl;
            continue;
        }
        switch(menu){
            case 1: AddOrder(serCen); break;
            case 2: printJournal(serCen); break;
            case 3: assignOrder(serCen); break;
            case 4: finishRepair(serCen); break;
            case 5: deleteOrder(serCen); break;
            case 6: UndoAction(serCen); break;
            case 7: Report(serCen); break;
            case 8: reverseJournal(serCen); break;
            case 0: running = false; break;
            default: cout<<"Помилка: пункту "<< menu <<" немає в меню."<<endl;
        }
    }
    freeMemory(serCen);
    return 0;
}