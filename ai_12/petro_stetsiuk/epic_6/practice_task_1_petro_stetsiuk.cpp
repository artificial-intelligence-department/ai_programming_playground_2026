#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;

enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };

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
    char name[16];    
    char phone[11];   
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


struct QNode{
    Order *order;
    QNode *next;
};


struct Master{
    char name[24];
    int done;
    Money revenue;
    Master *next;
};


enum class ActionType { ADD, REMOVE };

struct Action{
    ActionType type;
    Order copy;
    Action *next;
};

struct NumNode{
    Money value;
    NumNode *next;
};

const int MAX_KOP=10000000;   


Money operator+(const Money &a,const Money &b)
{
    int t=(a.hrn*100+a.kop)+(b.hrn*100+b.kop);
    return {t/100,t%100};    
}


Money operator-(const Money &a,const Money &b)
{
    int t=(a.hrn*100+a.kop)-(b.hrn*100+b.kop);
    return {t/100,t%100};
}


Money operator*(const Money &a,int k)
{
    int t=(a.hrn*100+a.kop)*k;
    return {t/100,t%100};
}

bool operator<(const Money &a,const Money &b)
{
    if(a.hrn!=b.hrn) return a.hrn<b.hrn;
    return a.kop<b.kop;
}


ostream &operator<<(ostream &os,const Money &m)
{
    os<<m.hrn<<'.';
    if(m.kop<10) os<<'0';    
    os<<m.kop;
    return os;
}

const char *typeName(DeviceType t)
{
    if(t==DeviceType::PHONE) return "PHONE";
    if(t==DeviceType::LAPTOP) return "LAPTOP";
    return "TV";
}

const char *statusName(Status s)
{
    if(s==Status::WAITING) return "WAITING";
    if(s==Status::REPAIR) return "REPAIR";
    return "DONE";
}


ostream &operator<<(ostream &os,const Order &o)
{
    os<<"| "<<right<<setw(3)<<o.id<<" | ";
    os<<left<<setw(15)<<o.client.name<<" | ";
    os<<setw(10)<<o.client.phone<<" | ";

    char d[20];
    sprintf(d,"%02d.%02d.%d",o.date.day,o.date.month,o.date.year);
    os<<d<<" | ";

    os<<setw(6)<<typeName(o.type)<<" | ";
    char det[30];
    if(o.type==DeviceType::PHONE) sprintf(det,"IMEI %06d",o.info.imei);   
    else if(o.type==DeviceType::LAPTOP) sprintf(det,"SN %s",o.info.serial);
    else sprintf(det,"%d inch",o.info.inches);
    os<<left<<setw(14)<<det<<" | ";
    os<<right<<setw(2)<<o.priority<<" | ";
    os<<left<<setw(7)<<statusName(o.status)<<" | ";
    char pr[20];
    sprintf(pr,"%6d.%02d",o.price.hrn,o.price.kop);
    os<<pr<<" |";
    return os;
}

// додати замовлення в кінець журналу
OrderNode *addToEnd(OrderList &list,const Order &o)
{
    OrderNode *p=new OrderNode;
    p->data=o;              
    p->next=nullptr;         
    p->prev=list.tail;       
    if(list.tail!=nullptr) list.tail->next=p;
    else list.head=p;        
    list.tail=p;
    list.size++;
    return p;
}

// знайти замовлення за номером
OrderNode *findById(const OrderList &list,int id)
{
    OrderNode *p=list.head;
    while(p!=nullptr){
        if(p->data.id==id) return p;
        p=p->next;
    }
    return nullptr;
}

// вилучити вузол з будь-якого місця і видалити його
void removeNode(OrderList &list,OrderNode *p)
{
    if(p->prev!=nullptr) p->prev->next=p->next;  
    else list.head=p->next;                      
    if(p->next!=nullptr) p->next->prev=p->prev;   
    else list.tail=p->prev;                       
    delete p;
    list.size--;
}

// розвернути журнал: у кожному вузлі міняємо prev і next
void reverseList(OrderList &list)
{
    OrderNode *p=list.head;
    while(p!=nullptr){
        OrderNode *tmp=p->next;   
        p->next=p->prev;
        p->prev=tmp;
        p=tmp;
    }
    OrderNode *tmp=list.head;    
    list.head=list.tail;
    list.tail=tmp;
}

// видалити весь журнал
void deleteList(OrderList &list)
{
    OrderNode *p=list.head;
    while(p!=nullptr){
        OrderNode *nxt=p->next;   
        delete p;
        p=nxt;
    }
    list.head=nullptr;
    list.tail=nullptr;
    list.size=0;
}


// поставити замовлення в чергу
void queuePush(QNode *&head,Order *o)
{
    QNode *q=new QNode;
    q->order=o;
    q->next=nullptr;
    if(head==nullptr || head->order->priority<o->priority){
        q->next=head;
        head=q;
        return;
    }
    QNode *p=head;
    while(p->next!=nullptr && p->next->order->priority>=o->priority) p=p->next;
    q->next=p->next;
    p->next=q;
}

// взяти перше замовлення з черги
Order *queuePop(QNode *&head)
{
    if(head==nullptr) return nullptr;
    QNode *q=head;
    Order *o=q->order;
    head=head->next;
    delete q;                
    return o;
}

// прибрати з черги конкретне замовлення
void queueRemove(QNode *&head,Order *o)
{
    if(head==nullptr) return;
    if(head->order==o){      
        QNode *q=head;
        head=head->next;
        delete q;
        return;
    }
    QNode *p=head;
    while(p->next!=nullptr && p->next->order!=o) p=p->next;
    if(p->next!=nullptr){    
        QNode *q=p->next;
        p->next=q->next;
        delete q;
    }
}

// скільки замовлень у черзі
int queueCount(QNode *head)
{
    int cnt=0;
    QNode *p=head;
    while(p!=nullptr){ cnt++; p=p->next; }
    return cnt;
}

// видалити всю чергу
void deleteQueue(QNode *&head)
{
    while(head!=nullptr){
        QNode *nxt=head->next;
        delete head;
        head=nxt;
    }
}

// покласти дію на вершину стеку разом з копією замовлення
void pushAction(Action *&top,ActionType t,const Order &o)
{
    Action *a=new Action;
    a->type=t;
    a->copy=o;               
    a->next=top;
    top=a;
}

// видалити весь стек
void deleteActions(Action *&top)
{
    while(top!=nullptr){
        Action *nxt=top->next;
        delete top;
        top=nxt;
    }
}

// покласти число на вершину
void numPush(NumNode *&top,const Money &m)
{
    NumNode *p=new NumNode;
    p->value=m;
    p->next=top;
    top=p;
}

// зняти число з вершини
Money numPop(NumNode *&top)
{
    NumNode *p=top;
    Money m=p->value;
    top=top->next;
    delete p;
    return m;
}

// видалити весь стек чисел 
void deleteNums(NumNode *&top)
{
    while(top!=nullptr){
        NumNode *nxt=top->next;
        delete top;
        top=nxt;
    }
}

bool parseMoney(const char *t,Money &m)
{
    int i=0, hrn=0, kop=0;
    while(isdigit((unsigned char)t[i])){      
        hrn=hrn*10+(t[i]-'0');
        i++;
    }
    if(i<1 || i>6) return false;              
    if(t[i]=='.'){                            
        i++;
        int n=0;                              
        while(isdigit((unsigned char)t[i])){
            kop=kop*10+(t[i]-'0');
            i++;
            n++;
        }
        if(n<1 || n>2) return false;        
        if(n==1) kop=kop*10;                  
    }
    if(t[i]!='\0') return false;              
    m.hrn=hrn;
    m.kop=kop;
    return true;
}

// Обчислює вираз в оберненому польському записі за допомогою стеку чисел; 
bool evalRPN(const char *expr,Money &res)
{
    char line[256];
    strcpy(line,expr);       
    NumNode *top=nullptr;
    int count=0;             

    for(char *tok=strtok(line," ");tok!=nullptr;tok=strtok(nullptr," "))
    {
        if(strcmp(tok,"+")==0 || strcmp(tok,"-")==0 || strcmp(tok,"*")==0)
        {
           
            if(count<2){
                cout<<"Помилка у виразі: для операції «"<<tok<<"» бракує чисел."<<endl;
                deleteNums(top); return false;
            }
            Money b=numPop(top);   
            Money a=numPop(top);   
            count=count-2;
            Money r;
            if(tok[0]=='+'){
                r=a+b;
            }
            else if(tok[0]=='-'){
                if(a<b){
                    cout<<"Помилка у виразі: проміжний результат від'ємний."<<endl;
                    deleteNums(top); return false;
                }
                r=a-b;
            }
            else{
               
                if(b.kop!=0 || b.hrn<1 || b.hrn>100){
                    cout<<"Помилка у виразі: множник має бути цілим числом від 1 до 100."<<endl;
                    deleteNums(top); return false;
                }
                r=a*b.hrn;
            }
            if(r.hrn*100+r.kop>MAX_KOP){      
                cout<<"Помилка у виразі: сума перевищує 100000.00 грн."<<endl;
                deleteNums(top); return false;
            }
            numPush(top,r);
            count++;
        }
        else
        {
            
            Money m;
            if(!parseMoney(tok,m)){
                cout<<"Помилка у виразі: «"<<tok<<"» не є числом або операцією."<<endl;
                deleteNums(top); return false;
            }
            if(m.hrn*100+m.kop>MAX_KOP){
                cout<<"Помилка у виразі: сума перевищує 100000.00 грн."<<endl;
                deleteNums(top); return false;
            }
            numPush(top,m);
            count++;
        }
    }

    if(count==0){
        cout<<"Помилка у виразі: порожній вираз."<<endl;
        return false;
    }
    if(count>1){
        cout<<"Помилка у виразі: у стеку залишилось чисел: "<<count<<", а має бути одне."<<endl;
        deleteNums(top); return false;
    }
    res=numPop(top);         
    if(res.hrn==0 && res.kop==0){
        cout<<"Помилка у виразі: вартість не може дорівнювати 0.00 грн."<<endl;
        return false;
    }
    return true;
}
void deleteMasters(Master *&cur){
    if(cur==nullptr) return;
    Master *p=cur->next;
    while(p!=cur){
        Master *nxt=p->next;
        delete p;
        p=nxt;
    }
    delete cur;
    cur=nullptr;
}
bool Masterinput(Master *&cur)
{
    int n;
    Master *last=nullptr;
    cout<<"Кількість майстрів (від 1 до 5): ";
    if(!(cin>>n)){                   
    cin.clear();  
    cin.ignore(1000,'\n');
    cout<<"Помилка: кількість майстрів має бути від 1 до 5."<<endl;
    return false;
    }
    if(cin.get()!='\n'){              
    cin.ignore(1000,'\n');        
    cout<<"Помилка: кількість майстрів має бути від 1 до 5."<<endl;
    return false;
    }
    if(n<1 || n>5){                   
    cout<<"Помилка: кількість майстрів має бути від 1 до 5."<<endl;
    return false;
    }
    cout<<"Імена майстрів через пробіл: ";
    char line[256];
    cin.getline(line,256);
    int cnt=0;
    for(char *names=strtok(line," ");names!=nullptr;names=strtok(nullptr," "))
    {
        cnt++;
        int s=0;
        while(names[s]!='\0')
        {
            if(!isalpha((unsigned char)names[s])){cout<<"Помилка: кількість імен має дорівнювати "<<n<<", кожне ім'я з латинських літер, до 23 символів."<<endl;deleteMasters(cur);return false;}
            s++;
        }
        if(s>23 || cnt>n){cout<<"Помилка: кількість імен має дорівнювати "<<n<<", кожне ім'я з латинських літер, до 23 символів."<<endl;deleteMasters(cur);return false;}
        Master *p=cur;
        for(int i=0;i<cnt-1;i++){
            if(strcmp(p->name,names)==0){cout<<"Помилка: імена майстрів не повинні повторюватися."<<endl;deleteMasters(cur);return false;}
            p=p->next;
        }
        
        Master *m=new Master;
        strcpy(m->name,names);
        m->done=0;
        m->revenue={0,0};
        if(cur==nullptr){ cur=m; last=m; m->next=m; }
        else{ last->next=m; m->next=cur; last=m; }
    }
    if(cnt!=n){cout<<"Помилка: кількість імен має дорівнювати "<<n<<", кожне ім'я з латинських літер, до 23 символів."<<endl;deleteMasters(cur);return false;}
    return true;

}
// знайти майстра в кільці за ім'ям
Master *findMaster(Master *cur,const char *name)
{
    if(cur==nullptr) return nullptr;
    Master *p=cur;
    do{
        if(strcmp(p->name,name)==0) return p;
        p=p->next;
    }while(p!=cur);          
    return nullptr;
}
// Вводить усі поля замовлення по черзі і перевіряє кожне
bool readOrder(Order &o)
{
    char buf[100];
    cout<<"Ім'я клієнта: ";
    cin.getline(buf,100);
    if(cin.fail()){ cin.clear(); cin.ignore(1000,'\n'); buf[0]='#'; buf[1]='\0'; }
    int s=0;
    while(buf[s]!='\0' && isalpha((unsigned char)buf[s])) s++;
    if(buf[s]!='\0' || s<1 || s>15){
        cout<<"Помилка: ім'я має містити від 1 до 15 латинських літер."<<endl;
        return false;
    }
    strcpy(o.client.name,buf);
    cout<<"Телефон (10 цифр): ";
    cin.getline(buf,100);
    if(cin.fail()){ cin.clear(); cin.ignore(1000,'\n'); buf[0]='#'; buf[1]='\0'; }
    s=0;
    while(buf[s]!='\0' && isdigit((unsigned char)buf[s])) s++;
    if(buf[s]!='\0' || s!=10 || buf[0]!='0'){
        cout<<"Помилка: телефон має складатися з 10 цифр і починатися з 0."<<endl;
        return false;
    }
    strcpy(o.client.phone,buf);
    cout<<"Дата прийому (ДД.ММ.РРРР): ";
    cin.getline(buf,100);
    if(cin.fail()){ cin.clear(); cin.ignore(1000,'\n'); buf[0]='#'; buf[1]='\0'; }

    bool ok = strlen(buf)==10 && buf[2]=='.' && buf[5]=='.';
    for(int i=0;ok && i<10;i++){
        if(i==2 || i==5) continue;                    
        if(!isdigit((unsigned char)buf[i])) ok=false;
    }
    if(!ok){ cout<<"Помилка: некоректна дата."<<endl; return false; }
    int day=(buf[0]-'0')*10+(buf[1]-'0');
    int month=(buf[3]-'0')*10+(buf[4]-'0');
    int year=(buf[6]-'0')*1000+(buf[7]-'0')*100+(buf[8]-'0')*10+(buf[9]-'0');

   
    if(year<2000 || year>2099 || month<1 || month>12){
        cout<<"Помилка: некоректна дата."<<endl; return false;
    }
    int days[]={31,28,31,30,31,30,31,31,30,31,30,31};
    if(year%4==0) days[1]=29;      
    if(day<1 || day>days[month-1]){
        cout<<"Помилка: некоректна дата."<<endl; return false;
    }
    o.date.day=day; o.date.month=month; o.date.year=year;
    
    cout<<"Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    cin.getline(buf,100);
    if(cin.fail()){ cin.clear(); cin.ignore(1000,'\n'); buf[0]='#'; buf[1]='\0'; }
    if(strlen(buf)!=1 || buf[0]<'1' || buf[0]>'3'){
        cout<<"Помилка: тип пристрою має бути 1, 2 або 3."<<endl;
        return false;
    }
    o.type=(DeviceType)(buf[0]-'0');    


    if(o.type==DeviceType::PHONE){
        cout<<"Останні 6 цифр IMEI: ";
        cin.getline(buf,100);
        if(cin.fail()){ cin.clear(); cin.ignore(1000,'\n'); buf[0]='#'; buf[1]='\0'; }
        s=0;
        while(buf[s]!='\0' && isdigit((unsigned char)buf[s])) s++;
        if(buf[s]!='\0' || s!=6){
            cout<<"Помилка: потрібно рівно 6 цифр."<<endl;
            return false;
        }
        int imei=0;
        for(int i=0;i<6;i++) imei=imei*10+(buf[i]-'0'); 
        o.info.imei=imei;
    }
    else if(o.type==DeviceType::LAPTOP){
        cout<<"Серійний номер: ";
        cin.getline(buf,100);
        if(cin.fail()){ cin.clear(); cin.ignore(1000,'\n'); buf[0]='#'; buf[1]='\0'; }
        s=0;
        while(buf[s]!='\0' && (isdigit((unsigned char)buf[s]) || (buf[s]>='A' && buf[s]<='Z'))) s++;
        if(buf[s]!='\0' || s<1 || s>11){
            cout<<"Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр."<<endl;
            return false;
        }
        strcpy(o.info.serial,buf);
    }
    else{
        cout<<"Діагональ (дюймів): ";
        cin.getline(buf,100);
        if(cin.fail()){ cin.clear(); cin.ignore(1000,'\n'); buf[0]='#'; buf[1]='\0'; }
        s=0;
        int inches=0;
        while(buf[s]!='\0' && isdigit((unsigned char)buf[s]) && s<4){  
            inches=inches*10+(buf[s]-'0');
            s++;
        }
        if(buf[s]!='\0' || s<1 || inches<19 || inches>100){
            cout<<"Помилка: діагональ має бути цілим числом від 19 до 100."<<endl;
            return false;
        }
        o.info.inches=inches;
    }
    cout<<"Опис несправності: ";
    cin.getline(buf,100);
    if(cin.fail()){ cin.clear(); cin.ignore(1000,'\n'); buf[0]='\0'; }  
    if(strlen(buf)<1 || strlen(buf)>80){
        cout<<"Помилка: опис несправності має містити від 1 до 80 байтів."<<endl;
        return false;
    }
    strcpy(o.problem,buf);


    cout<<"Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    cin.getline(buf,100);
    if(cin.fail()){ cin.clear(); cin.ignore(1000,'\n'); buf[0]='#'; buf[1]='\0'; }
    if(strlen(buf)!=1 || buf[0]<'1' || buf[0]>'3'){
        cout<<"Помилка: пріоритет має бути 1, 2 або 3."<<endl;
        return false;
    }
    o.priority=buf[0]-'0';

    char expr[256];
    cout<<"Вартість (обернений польський запис): ";
    cin.getline(expr,256);
    if(cin.fail()){
        cin.clear(); cin.ignore(10000,'\n');
        cout<<"Помилка у виразі: вираз задовгий."<<endl;
        return false;
    }
    if(!evalRPN(expr,o.price)) return false;   

    return true;             
}

bool readOrderId(int &id)
{
    char buf[100];
    cout<<"Номер замовлення: ";
    cin.getline(buf,100);
    if(cin.fail()){ cin.clear(); cin.ignore(1000,'\n'); buf[0]='#'; buf[1]='\0'; }
    int s=0;
    id=0;
    while(buf[s]!='\0' && isdigit((unsigned char)buf[s]) && s<9){  
        id=id*10+(buf[s]-'0');
        s++;
    }
    if(buf[s]!='\0' || s<1){
        cout<<"Помилка: номер замовлення має бути цілим числом."<<endl;
        return false;
    }
    return true;
}

void addOrder(OrderList &list,QNode *&queue,Action *&actions,int &nextId)
{
    Order o;
    if(!readOrder(o)) return;        
    o.id=nextId;                     
    nextId++;
    o.status=Status::WAITING;
    o.master[0]='\0';                
    OrderNode *node=addToEnd(list,o);
    queuePush(queue,&node->data);    
    pushAction(actions,ActionType::ADD,node->data);
    cout<<"Замовлення №"<<o.id<<" додано: вартість "<<o.price<<" грн, у черзі на ремонт: "<<queueCount(queue)<<"."<<endl;
}
void printJournal(const OrderList &list,QNode *queue)
{
    if(list.head==nullptr){
        cout<<"Журнал порожній."<<endl;
        return;
    }
    cout<<"+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+"<<endl;
    cout<<"|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |"<<endl;
    cout<<"+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+"<<endl;
    OrderNode *p=list.head;
    while(p!=nullptr){
        cout<<p->data<<endl;        
        p=p->next;
    }
    cout<<"+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+"<<endl;
    cout<<"Усього замовлень: "<<list.size<<", у черзі на ремонт: "<<queueCount(queue)<<endl;
}


void giveToMaster(QNode *&queue,Master *&cur)
{
    if(queue==nullptr){
        cout<<"Черга на ремонт порожня."<<endl;
        return;
    }
    Order *o=queuePop(queue);      
    o->status=Status::REPAIR;
    strcpy(o->master,cur->name);     
    cout<<"Замовлення №"<<o->id<<" (пріоритет "<<o->priority<<") передано майстру "<<cur->name<<"."<<endl;
    cout<<"Несправність: "<<o->problem<<endl;
    cout<<"У черзі залишилось: "<<queueCount(queue)<<endl;
    cur=cur->next;                   
}
void finishRepair(OrderList &list,Master *cur)
{
    int id;
    if(!readOrderId(id)) return;
    OrderNode *node=findById(list,id);
    if(node==nullptr){
        cout<<"Замовлення №"<<id<<" не знайдено."<<endl;
        return;
    }
    if(node->data.status==Status::WAITING){
        cout<<"Замовлення №"<<id<<" ще не передано майстру."<<endl;
        return;
    }
    if(node->data.status==Status::DONE){
        cout<<"Замовлення №"<<id<<" уже завершено."<<endl;
        return;
    }
    Master *m=findMaster(cur,node->data.master);
    node->data.status=Status::DONE;
    m->done++;
    m->revenue=m->revenue+node->data.price;   
    cout<<"Ремонт замовлення №"<<id<<" завершено. Майстер "<<m->name<<": виконано "<<m->done<<", виручка "<<m->revenue<<" грн."<<endl;
}

void deleteOrder(OrderList &list,QNode *&queue,Action *&actions)
{
    int id;
    if(!readOrderId(id)) return;
    OrderNode *node=findById(list,id);
    if(node==nullptr){
        cout<<"Замовлення №"<<id<<" не знайдено."<<endl;
        return;
    }
    if(node->data.status!=Status::WAITING){
        cout<<"Видалити можна лише замовлення, яке очікує в черзі."<<endl;
        return;
    }
    pushAction(actions,ActionType::REMOVE,node->data);
    queueRemove(queue,&node->data);
    removeNode(list,node);
    cout<<"Замовлення №"<<id<<" видалено. У журналі: "<<list.size<<", у черзі: "<<queueCount(queue)<<"."<<endl;
}


void undoLast(OrderList &list,QNode *&queue,Action *&actions)
{
    if(actions==nullptr){
        cout<<"Немає дій для скасування."<<endl;
        return;
    }
    Action *a=actions;              
    actions=actions->next;
    int id=a->copy.id;
    if(a->type==ActionType::ADD){
        OrderNode *node=findById(list,id);
        if(node==nullptr)
            cout<<"Замовлення №"<<id<<" уже немає в журналі."<<endl;
        else if(node->data.status!=Status::WAITING)
            cout<<"Додавання замовлення №"<<id<<" скасувати неможливо: його вже передано майстру."<<endl;
        else{
            queueRemove(queue,&node->data);
            removeNode(list,node);
            cout<<"Скасовано додавання замовлення №"<<id<<": його вилучено з журналу і черги."<<endl;
        }
    }
    else{
        
        OrderNode *node=addToEnd(list,a->copy);
        queuePush(queue,&node->data);
        cout<<"Скасовано видалення замовлення №"<<id<<": його повернуто в кінець журналу і в чергу."<<endl;
    }
    delete a;
}


Money revenue(const OrderNode *p)
{
    if(p==nullptr) return {0,0};             
    Money rest=revenue(p->next);             
    if(p->data.status==Status::DONE) return p->data.price+rest;
    return rest;
}


bool goesBefore(const Order *a,const Order *b)
{
    if(b->price<a->price) return true;      
    if(a->price<b->price) return false;      
    return a->id<b->id;                      
}


void sortByPrice(Order **arr,int n)
{
    for(int i=1;i<n;i++){
        Order *key=arr[i];
        int j=i-1;
        while(j>=0 && goesBefore(key,arr[j])){
            arr[j+1]=arr[j];                 
            j--;
        }
        arr[j+1]=key;
    }
}


void report(const OrderList &list,Master *cur)
{
    if(list.size==0){
        cout<<"Журнал порожній."<<endl;
    }
    else{
        Order **arr=new Order*[list.size];
        int i=0;
        OrderNode *p=list.head;
        while(p!=nullptr){
            arr[i]=&p->data;
            i++;
            p=p->next;
        }
        sortByPrice(arr,list.size);
        cout<<"Замовлення за вартістю:"<<endl;
        for(i=0;i<list.size;i++){
            char pr[20];
            sprintf(pr,"%8d.%02d",arr[i]->price.hrn,arr[i]->price.kop);  
            cout<<"  №"<<arr[i]->id<<pr<<" грн  "<<statusName(arr[i]->status)<<endl;
        }
        Money diff=arr[0]->price-arr[list.size-1]->price;   
        cout<<"Різниця між найдорожчим і найдешевшим: "<<diff<<" грн"<<endl;
        cout<<"Виручка за завершеними ремонтами: "<<revenue(list.head)<<" грн"<<endl;
        delete[] arr;
    }
    cout<<"Майстри, починаючи з наступного в черзі:"<<endl;
    Master *m=cur;
    do{
        cout<<"  "<<left<<setw(12)<<m->name<<" виконано: "<<m->done<<", виручка: "<<m->revenue<<" грн"<<endl;
        m=m->next;
    }while(m!=cur);
}


void reverseJournal(OrderList &list)
{
    if(list.head==nullptr){
        cout<<"Журнал порожній."<<endl;
        return;
    }
    reverseList(list);
    cout<<"Журнал розвернуто: тепер першим іде замовлення №"<<list.head->data.id<<", останнім №"<<list.tail->data.id<<"."<<endl;
}
int main()
{
    Master *cur=nullptr;
    if(!Masterinput(cur))return 0;
    OrderList list;        
    QNode *queue=nullptr;        
    Action *actions=nullptr;    
    int nextId=101;              
    int choice, flag=1;
    do
    {
        cout<<endl<<"======== Меню ========"<<endl;
        cout<<"Пункт    Операція"<<endl;
        cout<<"1        Додати замовлення"<<endl;
        cout<<"2        Журнал замовлень"<<endl;
        cout<<"3        Видати замовлення майстру"<<endl;
        cout<<"4        Завершити ремонт"<<endl;
        cout<<"5        Видалити замовлення"<<endl;
        cout<<"6        Скасувати останню дію"<<endl;
        cout<<"7        Звіт"<<endl;
        cout<<"8        Розвернути журнал"<<endl; 
        cout<<"0        Вийти"<<endl;
        cout<<"Ваш вибір: ";    
        if(!(cin>>choice))
        {
            if(cin.eof()) break;
            cin.clear();
            cin.ignore(10000,'\n');
            cout<<"Помилка: введіть номер пункту меню."<<endl;
            continue;
        }
        if(cin.get()!='\n')
        {
            cin.ignore(10000,'\n');
            cout<<"Помилка: введіть номер пункту меню."<<endl;
            continue;
        }
        if(choice<0||choice>8)
        {
            cout<<"Помилка: пункту "<<choice<<" немає в меню."<<endl;
            continue;
        }
        switch(choice)
        {
            case 1:
                addOrder(list,queue,actions,nextId);
                break;
            case 2:
                printJournal(list,queue);
                break;
            case 3:
                giveToMaster(queue,cur);
                break;
            case 4:
                finishRepair(list,cur);
                break;
            case 5:
                deleteOrder(list,queue,actions);
                break;
            case 6:
                undoLast(list,queue,actions);
                break;
            case 7:
                report(list,cur);
                break;
            case 8:
                reverseJournal(list);
                break;
            case 0:
            flag=0;
            break;
        }
        
    } while (flag!=0);
    deleteList(list);
    deleteQueue(queue);
    deleteActions(actions);
    deleteMasters(cur);
    return 0;
}