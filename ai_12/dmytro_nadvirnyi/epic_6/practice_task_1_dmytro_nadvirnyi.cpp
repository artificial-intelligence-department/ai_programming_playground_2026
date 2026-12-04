#include<iostream>
#include<iomanip>
#include<cstdio>
#include<cstring>
#include<cctype>
using namespace std;

enum class DeviceType{PHONE=1,LAPTOP,TV};
enum class Status{WAITING,REPAIR,DONE};
enum class ActKind{ADD,DEL};

// ===================== Money =====================

struct Money{int hrn;int kop;};

int toKop(const Money &m){return m.hrn*100+m.kop;}
Money fromKop(int k){Money m;m.hrn=k/100;m.kop=k%100;return m;}

Money operator+(const Money &a,const Money &b){return fromKop(toKop(a)+toKop(b));}
Money operator-(const Money &a,const Money &b){return fromKop(toKop(a)-toKop(b));}
Money operator*(const Money &a,int k){return fromKop(toKop(a)*k);}
int operator<(const Money &a,const Money &b){return toKop(a)<toKop(b);}

ostream &operator<<(ostream &os,const Money &m){
    char f=os.fill();
    os<<m.hrn<<"."<<setw(2)<<setfill('0')<<m.kop;
    os.fill(f);
    return os;
}

// ===================== Замовлення =====================

struct Date{int day;int month;int year;};
struct Client{char name[16];char phone[11];};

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

const char *typeName(DeviceType t){
    if(t==DeviceType::PHONE){return "PHONE";}
    if(t==DeviceType::LAPTOP){return "LAPTOP";}
    return "TV";
}

const char *statusName(Status s){
    if(s==Status::WAITING){return "WAITING";}
    if(s==Status::REPAIR){return "REPAIR";}
    return "DONE";
}

// ===================== Майстри (кільце) =====================

struct Master{
    char name[24];
    int repairs;
    Money revenue;
    Master *next;
};

// ===================== Журнал (двозв'язний список) =====================

struct OrderNode{
    Order data;
    OrderNode *prev;
    OrderNode *next;
};

struct OrderList{
    OrderNode *head;
    OrderNode *tail;
    int size;
};

// ===================== Черга (пріоритетна) =====================

struct QNode{
    Order *ord;
    QNode *next;
};

// ===================== Стек дій =====================

struct Action{
    ActKind kind;
    Order copy;
    Action *next;
};

// ===================== Допоміжні функції вводу =====================

void trimRight(char *s){
    int len=strlen(s);
    while(len>0&&(s[len-1]==' '||s[len-1]=='\r')){len--;}
    s[len]='\0';
}

// читає рядок; повертає 0 при кінці вводу
int readLine(char *buf,int size){
    if(!cin.getline(buf,size)){
        if(cin.eof()){buf[0]='\0';return 0;}
        // рядок довший за буфер: залишок пропускаємо, у buf лишається обрізаний (заздалегідь некоректний) рядок
        cin.clear();
        cin.ignore(100000,'\n');
    }
    trimRight(buf);
    return 1;
}

// розбирає додатне ціле з рядка (тільки цифри, до 9 цифр); 1 при успіху
int parseNum(const char *s,int &out){
    int len=strlen(s);
    if(len==0||len>9){return 0;}
    int v=0;
    for(int i=0;i<len;i++){
        if(!isdigit((unsigned char)s[i])){return 0;}
        v=v*10+(s[i]-'0');
    }
    out=v;
    return 1;
}

// латинські літери, довжина від minLen до maxLen
int isLatinWord(const char *s,int minLen,int maxLen){
    int len=strlen(s);
    if(len<minLen||len>maxLen){return 0;}
    for(int i=0;i<len;i++){
        if(!isalpha((unsigned char)s[i])){return 0;}
    }
    return 1;
}

int allDigits(const char *s){
    int len=strlen(s);
    if(len==0){return 0;}
    for(int i=0;i<len;i++){
        if(!isdigit((unsigned char)s[i])){return 0;}
    }
    return 1;
}

int validPhone(const char *s){
    if(strlen(s)!=10||s[0]!='0'){return 0;}
    return allDigits(s);
}

// ДД.ММ.РРРР, реальна дата, рік від 2000 до 2099
int parseDate(const char *s,Date &d){
    if(strlen(s)!=10||s[2]!='.'||s[5]!='.'){return 0;}
    for(int i=0;i<10;i++){
        if(i==2||i==5){continue;}
        if(!isdigit((unsigned char)s[i])){return 0;}
    }
    d.day=(s[0]-'0')*10+(s[1]-'0');
    d.month=(s[3]-'0')*10+(s[4]-'0');
    d.year=(s[6]-'0')*1000+(s[7]-'0')*100+(s[8]-'0')*10+(s[9]-'0');
    if(d.year<2000||d.year>2099){return 0;}
    if(d.month<1||d.month>12){return 0;}
    int dim[12]={31,28,31,30,31,30,31,31,30,31,30,31};
    int leap=(d.year%4==0);
    int maxDay=dim[d.month-1];
    if(d.month==2&&leap){maxDay=29;}
    if(d.day<1||d.day>maxDay){return 0;}
    return 1;
}

// серійний номер: від 1 до 11 великих латинських літер і цифр
int validSerial(const char *s){
    int len=strlen(s);
    if(len<1||len>11){return 0;}
    for(int i=0;i<len;i++){
        int c=(unsigned char)s[i];
        if(!((c>='A'&&c<='Z')||isdigit(c))){return 0;}
    }
    return 1;
}

// ===================== RPN: обчислення вартості =====================

struct NumNode{
    long long val;
    NumNode *next;
};

void rpnPush(NumNode *&top,long long v){
    NumNode *p=new NumNode;
    p->val=v;
    p->next=top;
    top=p;
}

long long rpnPop(NumNode *&top){
    NumNode *p=top;
    long long v=p->val;
    top=p->next;
    delete p;
    return v;
}

void rpnFree(NumNode *&top){
    while(top!=NULL){rpnPop(top);}
}

const long long RPN_LIMIT=10000000; // 100000.00 грн у копійках

// число в копійки: до 6 цифр цілої частини, до 2 після крапки; -1 якщо не число
long long parseAmount(const char *tok){
    long long hrn=0;
    int kop=0;
    int digitsInt=0;
    int i=0;
    while(tok[i]!='\0'&&tok[i]!='.'){
        if(!isdigit((unsigned char)tok[i])){return -1;}
        hrn=hrn*10+(tok[i]-'0');
        digitsInt++;
        i++;
    }
    if(digitsInt==0||digitsInt>6){return -1;}
    if(tok[i]=='.'){
        i++;
        int digitsFrac=0;
        while(tok[i]!='\0'){
            if(!isdigit((unsigned char)tok[i])){return -1;}
            if(digitsFrac>=2){return -1;}
            kop=kop*10+(tok[i]-'0');
            digitsFrac++;
            i++;
        }
        if(digitsFrac==0){return -1;}
        if(digitsFrac==1){kop=kop*10;}
    }
    return hrn*100+kop;
}

bool evalRPN(const char *expr,Money &res){
    NumNode *top=NULL;
    int cnt=0;
    int i=0;
    int tokens=0;

    while(expr[i]!='\0'){
        while(expr[i]==' '){i++;}
        if(expr[i]=='\0'){break;}

        char tok[64];
        int len=0;
        while(expr[i]!='\0'&&expr[i]!=' '){
            if(len<63){tok[len++]=expr[i];}
            i++;
        }
        tok[len]='\0';
        tokens++;

        if(strcmp(tok,"+")==0||strcmp(tok,"-")==0||strcmp(tok,"*")==0){
            if(cnt<2){
                cout<<"Помилка у виразі: для операції «"<<tok<<"» бракує чисел."<<endl;
                rpnFree(top);
                return false;
            }
            long long b=rpnPop(top);
            long long a=rpnPop(top);
            cnt-=2;
            long long r=0;
            if(tok[0]=='*'){
                if(b%100!=0||b/100<1||b/100>100){
                    cout<<"Помилка у виразі: множник має бути цілим числом від 1 до 100."<<endl;
                    rpnFree(top);
                    return false;
                }
                r=a*(b/100);
            } else if(tok[0]=='+'){
                r=a+b;
            } else {
                r=a-b;
                if(r<0){
                    cout<<"Помилка у виразі: проміжний результат від'ємний."<<endl;
                    rpnFree(top);
                    return false;
                }
            }
            if(r>RPN_LIMIT){
                cout<<"Помилка у виразі: сума перевищує 100000.00 грн."<<endl;
                rpnFree(top);
                return false;
            }
            rpnPush(top,r);
            cnt++;
        } else {
            long long v=parseAmount(tok);
            if(v<0){
                cout<<"Помилка у виразі: «"<<tok<<"» не є числом або операцією."<<endl;
                rpnFree(top);
                return false;
            }
            if(v>RPN_LIMIT){
                cout<<"Помилка у виразі: сума перевищує 100000.00 грн."<<endl;
                rpnFree(top);
                return false;
            }
            rpnPush(top,v);
            cnt++;
        }
    }

    if(tokens==0){
        cout<<"Помилка у виразі: порожній вираз."<<endl;
        return false;
    }
    if(cnt!=1){
        cout<<"Помилка у виразі: у стеку залишилось чисел: "<<cnt<<", а має бути одне."<<endl;
        rpnFree(top);
        return false;
    }
    long long v=rpnPop(top);
    if(v==0){
        cout<<"Помилка у виразі: кінцевий результат 0.00."<<endl;
        return false;
    }
    res=fromKop((int)v);
    return true;
}

// ===================== Майстри =====================

// читає n і імена, повертає голову кільця або NULL
Master *readMasters(int &n){
    char line[256];
    cout<<"Кількість майстрів (від 1 до 5): ";
    readLine(line,256);
    if(!parseNum(line,n)||n<1||n>5){cout<<"Помилка: кількість майстрів має бути від 1 до 5."<<endl;return NULL;}

    cout<<"Імена майстрів через пробіл: ";
    readLine(line,256);

    const char *nameErr="Помилка: кількість імен має дорівнювати ";
    const char *nameErr2=", кожне ім'я з латинських літер, до 23 символів.";
    char words[5][24];
    int cnt=0;
    int i=0;
    int len=strlen(line);
    while(i<len){
        while(i<len&&line[i]==' '){i++;}
        if(i>=len){break;}
        if(cnt>=n){cout<<nameErr<<n<<nameErr2<<endl;return NULL;}
        int k=0;
        while(i<len&&line[i]!=' '){
            if(k>=23){cout<<nameErr<<n<<nameErr2<<endl;return NULL;}
            words[cnt][k++]=line[i++];
        }
        words[cnt][k]='\0';
        cnt++;
    }
    if(cnt!=n){cout<<nameErr<<n<<nameErr2<<endl;return NULL;}

    for(int a=0;a<n;a++){
        if(!isLatinWord(words[a],1,23)){cout<<nameErr<<n<<nameErr2<<endl;return NULL;}
        for(int b=0;b<a;b++){
            if(strcmp(words[a],words[b])==0){cout<<"Помилка: імена майстрів не повинні повторюватися."<<endl;return NULL;}
        }
    }

    Master *first=NULL;
    Master *last=NULL;
    for(int a=0;a<n;a++){
        Master *m=new Master;
        strcpy(m->name,words[a]);
        m->repairs=0;
        m->revenue=Money{0,0};
        m->next=NULL;
        if(first==NULL){first=m;} else {last->next=m;}
        last=m;
    }
    last->next=first;
    return first;
}

void freeMasters(Master *first,int n){
    Master *p=first;
    for(int i=0;i<n&&p!=NULL;i++){
        Master *nx=p->next;
        delete p;
        p=nx;
    }
}

Master *findMaster(Master *ring,int n,const char *name){
    Master *p=ring;
    for(int i=0;i<n;i++){
        if(strcmp(p->name,name)==0){return p;}
        p=p->next;
    }
    return NULL;
}

// ===================== Журнал =====================

void initLog(OrderList &lg){
    lg.head=NULL;
    lg.tail=NULL;
    lg.size=0;
}

OrderNode *logPushBack(OrderList &lg,const Order &o){
    OrderNode *p=new OrderNode;
    p->data=o;
    p->prev=lg.tail;
    p->next=NULL;
    if(lg.tail!=NULL){lg.tail->next=p;} else {lg.head=p;}
    lg.tail=p;
    lg.size++;
    return p;
}

void logRemove(OrderList &lg,OrderNode *p){
    if(p->prev!=NULL){p->prev->next=p->next;} else {lg.head=p->next;}
    if(p->next!=NULL){p->next->prev=p->prev;} else {lg.tail=p->prev;}
    delete p;
    lg.size--;
}

OrderNode *findById(const OrderList &lg,int id){
    OrderNode *p=lg.head;
    while(p!=NULL){
        if(p->data.id==id){return p;}
        p=p->next;
    }
    return NULL;
}

void logReverse(OrderList &lg){
    OrderNode *p=lg.head;
    while(p!=NULL){
        OrderNode *nx=p->next;
        OrderNode *tmp=p->prev;
        p->prev=p->next;
        p->next=tmp;
        p=nx;
    }
    OrderNode *tmp=lg.head;
    lg.head=lg.tail;
    lg.tail=tmp;
}

void freeLog(OrderList &lg){
    OrderNode *p=lg.head;
    while(p!=NULL){
        OrderNode *nx=p->next;
        delete p;
        p=nx;
    }
    initLog(lg);
}

void detailsToStr(const Order &o,char *buf){
    if(o.type==DeviceType::PHONE){sprintf(buf,"IMEI %06d",o.info.imei);}
    else if(o.type==DeviceType::LAPTOP){sprintf(buf,"SN %s",o.info.serial);}
    else {sprintf(buf,"%d inch",o.info.inches);}
}

ostream &operator<<(ostream &os,const Order &o){
    char price[16];
    char details[40];
    char line[200];
    sprintf(price,"%d.%02d",o.price.hrn,o.price.kop);
    detailsToStr(o,details);
    sprintf(line,"| %3d | %-15s | %-10s | %02d.%02d.%04d | %-6s | %-14s | %2d | %-7s | %9s |",
        o.id,o.client.name,o.client.phone,
        o.date.day,o.date.month,o.date.year,
        typeName(o.type),details,o.priority,statusName(o.status),price);
    os<<line;
    return os;
}

const char *LOG_SEP="+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";

void printLog(const OrderList &lg,int inQueue){
    if(lg.head==NULL){
        cout<<"Журнал порожній."<<endl;
        return;
    }
    cout<<LOG_SEP<<endl;
    cout<<"|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |"<<endl;
    cout<<LOG_SEP<<endl;
    for(OrderNode *p=lg.head;p!=NULL;p=p->next){
        cout<<p->data<<endl;
    }
    cout<<LOG_SEP<<endl;
    cout<<"Усього замовлень: "<<lg.size<<", у черзі на ремонт: "<<inQueue<<endl;
}

// ===================== Черга =====================

// вставка: вище пріоритет ближче до голови; серед рівних - у порядку надходження
void qPush(QNode *&head,Order *o){
    QNode *p=new QNode;
    p->ord=o;
    p->next=NULL;
    if(head==NULL||o->priority>head->ord->priority){
        p->next=head;
        head=p;
        return;
    }
    QNode *cur=head;
    while(cur->next!=NULL&&cur->next->ord->priority>=o->priority){cur=cur->next;}
    p->next=cur->next;
    cur->next=p;
}

Order *qPop(QNode *&head){
    if(head==NULL){return NULL;}
    QNode *p=head;
    Order *o=p->ord;
    head=p->next;
    delete p;
    return o;
}

void qRemove(QNode *&head,const Order *o){
    if(head==NULL){return;}
    if(head->ord==o){
        QNode *p=head;
        head=head->next;
        delete p;
        return;
    }
    for(QNode *cur=head;cur->next!=NULL;cur=cur->next){
        if(cur->next->ord==o){
            QNode *p=cur->next;
            cur->next=p->next;
            delete p;
            return;
        }
    }
}

int qSize(const QNode *head){
    int c=0;
    while(head!=NULL){c++;head=head->next;}
    return c;
}

void freeQueue(QNode *&head){
    while(head!=NULL){
        QNode *p=head->next;
        delete head;
        head=p;
    }
}

// ===================== Стек дій =====================

void pushAction(Action *&top,ActKind k,const Order &o){
    Action *a=new Action;
    a->kind=k;
    a->copy=o;
    a->next=top;
    top=a;
}

void freeActions(Action *&top){
    while(top!=NULL){
        Action *p=top->next;
        delete top;
        top=p;
    }
}

// ===================== Пункт 1: додавання =====================

void addOrder(OrderList &lg,QNode *&q,Action *&stk,int &nextId){
    char buf[256];
    Order o;
    memset(&o,0,sizeof(Order));
    o.id=nextId;

    cout<<"Ім'я клієнта: ";
    readLine(buf,256);
    if(!isLatinWord(buf,1,15)){cout<<"Помилка: ім'я має містити від 1 до 15 латинських літер."<<endl;return;}
    strcpy(o.client.name,buf);

    cout<<"Телефон (10 цифр): ";
    readLine(buf,256);
    if(!validPhone(buf)){cout<<"Помилка: телефон має складатися з 10 цифр і починатися з 0."<<endl;return;}
    strcpy(o.client.phone,buf);

    cout<<"Дата прийому (ДД.ММ.РРРР): ";
    readLine(buf,256);
    if(!parseDate(buf,o.date)){cout<<"Помилка: некоректна дата."<<endl;return;}

    cout<<"Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    readLine(buf,256);
    int t=0;
    if(!parseNum(buf,t)||t<1||t>3){cout<<"Помилка: тип пристрою має бути 1, 2 або 3."<<endl;return;}
    o.type=static_cast<DeviceType>(t);

    if(o.type==DeviceType::PHONE){
        cout<<"Останні 6 цифр IMEI: ";
        readLine(buf,256);
        if(strlen(buf)!=6||!allDigits(buf)){cout<<"Помилка: потрібно рівно 6 цифр."<<endl;return;}
        parseNum(buf,o.info.imei);
    } else if(o.type==DeviceType::LAPTOP){
        cout<<"Серійний номер: ";
        readLine(buf,256);
        if(!validSerial(buf)){cout<<"Помилка: серійний номер має бути від 1 до 11 великих латинських літер і цифр."<<endl;return;}
        strcpy(o.info.serial,buf);
    } else {
        cout<<"Діагональ, дюймів (від 19 до 100): ";
        readLine(buf,256);
        int d=0;
        if(!parseNum(buf,d)||d<19||d>100){cout<<"Помилка: діагональ має бути від 19 до 100."<<endl;return;}
        o.info.inches=d;
    }

    cout<<"Опис несправності: ";
    readLine(buf,256);
    if(strlen(buf)<1||strlen(buf)>80){cout<<"Помилка: опис має бути від 1 до 80 байтів."<<endl;return;}
    strcpy(o.problem,buf);

    cout<<"Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    readLine(buf,256);
    int p=0;
    if(!parseNum(buf,p)||p<1||p>3){cout<<"Помилка: пріоритет має бути 1, 2 або 3."<<endl;return;}
    o.priority=p;

    cout<<"Вартість (обернений польський запис): ";
    readLine(buf,256);
    Money price;
    if(!evalRPN(buf,price)){return;}
    o.price=price;

    o.status=Status::WAITING;

    OrderNode *node=logPushBack(lg,o);
    qPush(q,&node->data);
    pushAction(stk,ActKind::ADD,o);
    nextId++;

    cout<<"Замовлення №"<<o.id<<" додано: вартість "<<o.price<<" грн, у черзі на ремонт: "<<qSize(q)<<"."<<endl;
}

// ===================== Пункт 3: видача майстру =====================

void giveToMaster(QNode *&q,Master *&nextMaster){
    if(q==NULL){
        cout<<"Черга на ремонт порожня."<<endl;
        return;
    }
    Order *o=qPop(q);
    o->status=Status::REPAIR;
    strcpy(o->master,nextMaster->name);
    cout<<"Замовлення №"<<o->id<<" (пріоритет "<<o->priority<<") передано майстру "<<o->master<<"."<<endl;
    cout<<"Несправність: "<<o->problem<<endl;
    cout<<"У черзі залишилось: "<<qSize(q)<<endl;
    nextMaster=nextMaster->next;
}

// ===================== Пункт 4: завершення ремонту =====================

void finishRepair(OrderList &lg,Master *ring,int n){
    char buf[256];
    cout<<"Номер замовлення: ";
    readLine(buf,256);
    int id=0;
    if(!parseNum(buf,id)){cout<<"Помилка: номер замовлення має бути цілим числом."<<endl;return;}

    OrderNode *node=findById(lg,id);
    if(node==NULL){cout<<"Замовлення №"<<id<<" не знайдено."<<endl;return;}

    Order &o=node->data;
    if(o.status==Status::WAITING){cout<<"Замовлення №"<<id<<" ще не передано майстру."<<endl;return;}
    if(o.status==Status::DONE){cout<<"Замовлення №"<<id<<" уже завершено."<<endl;return;}

    o.status=Status::DONE;
    Master *m=findMaster(ring,n,o.master);
    m->repairs++;
    m->revenue=m->revenue+o.price;
    cout<<"Ремонт замовлення №"<<id<<" завершено. Майстер "<<m->name<<": виконано "<<m->repairs<<", виручка "<<m->revenue<<" грн."<<endl;
}

// ===================== Пункт 5: видалення =====================

void deleteOrder(OrderList &lg,QNode *&q,Action *&stk){
    char buf[256];
    cout<<"Номер замовлення: ";
    readLine(buf,256);
    int id=0;
    if(!parseNum(buf,id)){cout<<"Помилка: номер замовлення має бути цілим числом."<<endl;return;}

    OrderNode *node=findById(lg,id);
    if(node==NULL){cout<<"Замовлення №"<<id<<" не знайдено."<<endl;return;}
    if(node->data.status!=Status::WAITING){cout<<"Видалити можна лише замовлення, яке очікує в черзі."<<endl;return;}

    pushAction(stk,ActKind::DEL,node->data);
    qRemove(q,&node->data);
    logRemove(lg,node);
    cout<<"Замовлення №"<<id<<" видалено. У журналі: "<<lg.size<<", у черзі: "<<qSize(q)<<"."<<endl;
}

// ===================== Пункт 6: скасування =====================

void undoLast(OrderList &lg,QNode *&q,Action *&stk){
    if(stk==NULL){
        cout<<"Немає дій для скасування."<<endl;
        return;
    }
    Action *a=stk;
    stk=a->next;

    if(a->kind==ActKind::ADD){
        OrderNode *node=findById(lg,a->copy.id);
        if(node==NULL){
            // не має траплятися: видалення завжди скасовується раніше додавання
        } else if(node->data.status!=Status::WAITING){
            cout<<"Додавання замовлення №"<<a->copy.id<<" скасувати неможливо: його вже передано майстру."<<endl;
        } else {
            qRemove(q,&node->data);
            logRemove(lg,node);
            cout<<"Додавання замовлення №"<<a->copy.id<<" скасовано."<<endl;
        }
    } else {
        OrderNode *node=logPushBack(lg,a->copy);
        qPush(q,&node->data);
        cout<<"Скасовано видалення замовлення №"<<a->copy.id<<": його повернуто в кінець журналу і в чергу."<<endl;
    }
    delete a;
}

// ===================== Пункт 7: звіт =====================

// рекурсивна виручка за завершеними ремонтами
Money revenue(const OrderNode *p){
    if(p==NULL){return Money{0,0};}
    Money rest=revenue(p->next);
    if(p->data.status==Status::DONE){return p->data.price+rest;}
    return rest;
}

// true, якщо a має стояти перед b: вища вартість, при рівності менший номер
int comesBefore(const Order *a,const Order *b){
    if(b->price<a->price){return 1;}
    if(a->price<b->price){return 0;}
    return a->id<b->id;
}

void printReport(const OrderList &lg,Master *nextMaster){
    if(lg.head==NULL){
        cout<<"Журнал порожній."<<endl;
        return;
    }

    Order **arr=new Order*[lg.size];
    int k=0;
    for(OrderNode *p=lg.head;p!=NULL;p=p->next){arr[k++]=&p->data;}

    // сортування вставкою: спадання вартості
    for(int i=1;i<k;i++){
        Order *x=arr[i];
        int j=i-1;
        while(j>=0&&comesBefore(x,arr[j])){
            arr[j+1]=arr[j];
            j--;
        }
        arr[j+1]=x;
    }

    cout<<"Замовлення за вартістю:"<<endl;
    for(int i=0;i<k;i++){
        cout<<"  №"<<arr[i]->id<<"  "<<arr[i]->price<<" грн  "<<statusName(arr[i]->status)<<endl;
    }
    cout<<"Різниця між найдорожчим і найдешевшим: "<<(arr[0]->price-arr[k-1]->price)<<" грн"<<endl;
    delete[] arr;

    cout<<"Виручка за завершеними ремонтами: "<<revenue(lg.head)<<" грн"<<endl;

    cout<<"Майстри, починаючи з наступного в черзі:"<<endl;
    Master *p=nextMaster;
    do{
        cout<<"  "<<p->name<<" виконано: "<<p->repairs<<", виручка: "<<p->revenue<<" грн"<<endl;
        p=p->next;
    } while(p!=nextMaster);
}

// ===================== Пункт 8: розворот =====================

void reverseLog(OrderList &lg){
    if(lg.head==NULL){
        cout<<"Журнал порожній."<<endl;
        return;
    }
    logReverse(lg);
    cout<<"Журнал розвернуто: тепер першим іде замовлення №"<<lg.head->data.id
        <<", останнім №"<<lg.tail->data.id<<"."<<endl;
}

// ===================== Головна програма =====================

int main(){
    int n=0;
    Master *ring=readMasters(n);
    if(ring==NULL){
        return 0;
    }

    OrderList lg;
    initLog(lg);
    QNode *q=NULL;
    Action *stk=NULL;
    Master *nextMaster=ring;
    int nextId=101;

    char buf[256];
    int choice=-1;
    while(true){
        cout<<"\n1 Додати замовлення\n2 Журнал замовлень\n3 Видати замовлення майстру\n4 Завершити ремонт\n5 Видалити замовлення\n6 Скасувати останню дію\n7 Звіт\n8 Розвернути журнал\n0 Вийти\n";
        cout<<"Ваш вибір: ";
        if(!readLine(buf,256)){break;}
        if(!parseNum(buf,choice)){
            cout<<"Помилка: введіть номер пункту меню."<<endl;
            continue;
        }
        if(choice==0){break;}
        if(choice<1||choice>8){
            cout<<"Помилка: пункту "<<choice<<" немає в меню."<<endl;
            continue;
        }

        switch(choice){
            case 1: addOrder(lg,q,stk,nextId); break;
            case 2: printLog(lg,qSize(q)); break;
            case 3: giveToMaster(q,nextMaster); break;
            case 4: finishRepair(lg,ring,n); break;
            case 5: deleteOrder(lg,q,stk); break;
            case 6: undoLast(lg,q,stk); break;
            case 7: printReport(lg,nextMaster); break;
            case 8: reverseLog(lg); break;
        }
    }

    freeLog(lg);
    freeQueue(q);
    freeActions(stk);
    freeMasters(ring,n);
    return 0;
}