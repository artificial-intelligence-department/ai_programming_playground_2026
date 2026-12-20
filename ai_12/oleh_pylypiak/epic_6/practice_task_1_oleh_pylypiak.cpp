#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;

enum class DeviceType {PHONE=1, LAPTOP, TV};
enum class Status {WAITING, REPAIR, DONE};
struct Money {int hrn; int kop; };

Money operator+(const Money &a, const Money &b) {
    int suma = (a.hrn*100 + a.kop) + (b.hrn*100 + b.kop);
    return {suma/100, suma%100};
}
Money operator-(const Money &a, const Money &b){
    int rizn = (a.hrn*100 + a.kop) - (b.hrn*100 + b.kop);
    return {rizn/100, rizn%100};
}
Money operator*(const Money &a, int k){
    int mnozh = (a.hrn*100+a.kop)*k;
    return {mnozh/100, mnozh%100};
}
bool operator<(const Money &a, const Money &b){
    return (a.hrn*100+a.kop) < (b.hrn*100 + b.kop);
}
ostream& operator << ( ostream &os, const Money &m){
    char text[32];
    sprintf(text, "%d.%02d", m.hrn, m.kop);
    return os << text;
}
struct Date {int day; int month; int year; };
struct Client {char name[16]; char phone[11]; };
union DeviceInfo { int imei; char serial[12]; int inches; };
struct Order {int id; Client client; Date date; DeviceType type; DeviceInfo info; 
    char problem[81]; int priority; Money price; Status status; char masterName[24]; };

struct RPNNode {
        int kop;
        RPNNode *next;
    };
void pushRPN(RPNNode *&top, int sumaKop){
        top=new RPNNode{sumaKop, top};
    }
bool popRPN(RPNNode *&top, int &sumaKop){
    if(top==nullptr) return false;
    RPNNode *temp=top;
    sumaKop=temp->kop;
    top=top->next;
    delete temp;
    return true;
}
void clearRPN(RPNNode *&top) {
    while (top != nullptr) {
        RPNNode *temp = top;
        top = top->next;
        delete temp;
    }
}
bool evalRPN(const char *expr, Money &res){
    RPNNode *top=nullptr;
    char copy[256];
    strcpy(copy, expr);
    char *tok=strtok(copy, " ");
    if(tok == nullptr){
        cout << "Помилка у виразі: порожній вираз." << endl;
        return false;
    }
    while(tok!=nullptr){
        if(strlen(tok) == 1 && (tok[0]=='+' || tok[0]=='-' || tok[0]=='*')){
            int b=0;
            int a=0;
            if (!popRPN(top, b) || !popRPN(top, a)) {
            clearRPN(top);
            cout << "Помилка у виразі: для операції «" << tok << "» бракує чисел." << endl;
            return false;
            }
            if (tok[0] == '+') {
                int r = a + b;
                if (r > 10000000) {
                    clearRPN(top);
                    cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                    return false;
                }
                pushRPN(top, r);
            }
            else if (tok[0] == '-') {
                int r = a - b;
                if (r < 0) {
                    clearRPN(top);
                    cout << "Помилка у виразі: проміжний результат від'ємний." << endl;
                    return false;
                }
                pushRPN(top, r);
            }
            else if (tok[0] == '*') {
                if (b % 100 != 0 || b / 100 < 1 || b / 100 > 100) {
                    clearRPN(top);
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100." << endl;
                    return false;
                }
                long long r = (long long)a * (b / 100);
                if (r > 10000000) {
                    clearRPN(top);
                    cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                    return false;
                }
                pushRPN(top, (int)r);
            }
        }
        else{
            int dovzhyna=strlen(tok);
            int posKrapky=-1;
            bool pravChyslo=true;
            int hrn=0, kop=0;
            int sumaKop=0;
            for(int i=0; i<dovzhyna; i++){
                if(tok[i] == '.' && posKrapky==-1){
                    posKrapky=i;
                }
                else if(tok[i] == '.' && posKrapky!=-1){
                    pravChyslo=false;
                    break;
                }
                else if(!isdigit(tok[i])){
                    pravChyslo=false;
                    break;
                }
            }
            if(pravChyslo){
                if(posKrapky==-1){
                    if(dovzhyna > 6){
                        clearRPN(top);
                        cout << "Помилка у виразі: число перевищує 100000.00 грн." << endl;
                        return false;
                    }
                    for(int i=0; i<dovzhyna; i++){
                        hrn=hrn*10+(tok[i]-'0');
                    }
                    sumaKop=hrn*100;
                }
                if(posKrapky!=-1){
                    int pislyaKrapky=dovzhyna-posKrapky-1;
                    if(dovzhyna-pislyaKrapky-1 > 6){
                        clearRPN(top);
                        cout << "Помилка у виразі: число перевищує 100000.00 грн." << endl;
                        return false;
                    }
                    if(pislyaKrapky > 2){
                        clearRPN(top);
                        cout << "Помилка у виразі: число має більше ніж два знаки після крапки." << endl;
                        return false;
                    }
                    if(posKrapky==0 || pislyaKrapky==0){
                        clearRPN(top);
                        cout << "Помилка у виразі: число має бути у форматі «грн.коп»." << endl;
                        return false;
                    }
                    for(int i=0; i<posKrapky; i++){
                        hrn=hrn*10+(tok[i]-'0');
                    }
                    if(pislyaKrapky == 2){
                        kop=(tok[posKrapky+1]-'0') * 10 + tok[posKrapky+2]-'0';
                    }
                    else{
                        kop=(tok[posKrapky+1]-'0') * 10;
                    }
                    sumaKop=hrn*100+kop;
                }
            }
            if(!pravChyslo){
                clearRPN(top);
                cout << "Помилка у виразі: «" << tok << "» не є дійсним числом." << endl;
                return false;
            }
            if(sumaKop > 10000000){
                clearRPN(top);
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                return false;
            }
            pushRPN(top, sumaKop);
        }
        tok=strtok(nullptr, " ");
    }
    int count = 0;
    for (RPNNode *p=top; p!=nullptr; p=p->next) {
        count++;
    }
    if (count!=1) {
        clearRPN(top);
        cout << "Помилка у виразі: у стеку залишилось чисел: " << count << ", а має бути одне." << endl;
        return false;
    }
    int finalKop=0;
    popRPN(top, finalKop);
    if (finalKop==0) {
        cout << "Помилка у виразі: вартість не може бути 0.00 грн." << endl;
        return false;
    }
    res={finalKop/100, finalKop%100};
    return true;
}

struct OrderNode {
    Order data;
    OrderNode *prev;
    OrderNode *next;
};

struct OrderList {
    OrderNode *head = nullptr;
    OrderNode *tail = nullptr;
    int size = 0;
};

struct QNode {
    Order *order;
    QNode *next;
};

struct Master {
    char name[24];
    int doneCount = 0;
    Money revenue = {0, 0};
    Master *next = nullptr;
};

enum class ActionType { ADD, DEL };

struct Action {
    ActionType type;
    Order order;
    Action *next;
};

////ZHurnal

Order *addOrder(OrderList &list, const Order &order){
    OrderNode *newNode=new OrderNode{order, list.tail, nullptr};
    if(list.tail!=nullptr){
        list.tail->next=newNode;
    }
    else{
        list.head=newNode;
    }
    list.tail=newNode;
    list.size++;
    return &newNode->data;
}

OrderNode *findById(const OrderList &list, int id){
    for(OrderNode *p=list.head; p!=nullptr; p=p->next){
        if(p->data.id == id){
            return p;
        }
    }
    return nullptr;
}

void deleteOrder(OrderList &list, OrderNode *node){
    if(node==nullptr) return;
    if(node->prev != nullptr){
        node->prev->next=node->next;
    }
    else{
        list.head=node->next;
    }

    if(node->next != nullptr){
        node->next->prev=node->prev;
    }
    else{
        list.tail=node->prev;
    }
    delete node;
    list.size--;
}

void reverseList(OrderList &list){
    OrderNode *curr=list.head;
    while(curr != nullptr){
        OrderNode *temp=curr->next;
        curr->next=curr->prev;
        curr->prev=temp;
        curr=temp;
    }
    OrderNode *temp=list.head;
    list.head=list.tail;
    list.tail=temp;
}

//Priorytetna cherha

void enqueue(QNode *&head, Order *order){
    QNode *newNode=new QNode{order, nullptr};
    if(head==nullptr || order->priority > head->order->priority){
        newNode->next=head;
        head=newNode;
        return;
    }
    
    else{
        QNode *curr=head;
        while( curr->next != nullptr && curr->next->order->priority >= order->priority){
            curr=curr->next;
        }
        newNode->next=curr->next;
        curr->next=newNode;
    }
}

Order *dequeue(QNode *&head){
    if(head==nullptr) return nullptr;
    QNode *temp=head;
    Order *order=head->order;
    head=head->next;
    delete temp;
    return order;
}

void removeFromQueue(QNode *&head, const Order *order){
    if(head==nullptr) return;
    if(head->order==order){
        QNode *temp=head;
        head=head->next;
        delete temp;
        return;
    }
    QNode *curr=head;
    while(curr->next != nullptr && curr->next->order != order){
        curr=curr->next;
    }
    if(curr->next != nullptr){
        QNode *temp=curr->next;
        curr->next=curr->next->next;
        delete temp;
    }
}

//Postavyty|zabraty

void pushAction(Action *&top, ActionType type, const Order &order){
    Action *newAction=new Action{type, order, top};
    top=newAction;
}

bool popAction(Action *&top, ActionType &type, Order &order){
    if(top==nullptr) return false;
    type=top->type;
    order=top->order;
    Action *temp=top;
    top=top->next;
    delete temp;
    return true;
}

//Mastera

void addMaster(Master *&head, Master *&tail, const char *name){
    Master *newMaster=new Master;
    strcpy(newMaster->name, name);
    newMaster->doneCount=0;
    newMaster->revenue={0, 0};
    if(head==nullptr){
        head=tail=newMaster;
        newMaster->next=head;
    }
    else{
        tail->next=newMaster;
        tail=newMaster;
        tail->next=head;
    }
}

bool perevirkaInt(const char *s, int &res) {
    if (s[0] == '\0' || strlen(s) > 9) return false;
    int chyslo=0;
    for (int i=0; s[i] != '\0'; i++) {
        if (!isdigit((unsigned char)s[i])) return false;
        chyslo = chyslo * 10 + (s[i] - '0');
    }
    res=chyslo;
    return true;
}

//punkt 1

bool vysokosniyRik(int y){
    return y%4==0;
}

bool isValidDate(const char *s, Date &d){
    if(strlen(s)!=10 || s[2]!='.' || s[5]!='.') return false;
    for(int i=0; i<10; i++){
        if(i==2 || i==5) continue;
        if(!isdigit((unsigned char)s[i])) return false;
    }
    d.day=(s[0]-'0')*10+(s[1]-'0');
    d.month=(s[3]-'0')*10+(s[4]-'0');
    d.year=(s[6]-'0')*1000+(s[7]-'0')*100+(s[8]-'0')*10+(s[9]-'0');
    if(d.year<2000 || d.year>2099 || d.month<1 || d.month>12) return false;
    int daysInMonth[]={0,31,28,31,30,31,30,31,31,30,31,30,31};
    if(vysokosniyRik(d.year)) daysInMonth[2]=29;
    return d.day>=1 && d.day<=daysInMonth[d.month];
}

void addOrderMenu(OrderList &list, QNode *&queueHead, Action *&historyTop, int &nextId){
    char ryadok[256];
    Order o;
    o.id=nextId;
    o.status=Status::WAITING;
    o.masterName[0]='\0';
    // 1. Ім'я клієнта
    cout << "Ім'я клієнта: ";
    if(!cin.getline(ryadok, sizeof(ryadok))) return;
    int len=strlen(ryadok);
    bool ok=(len>=1 && len<=15);
    for(int i=0; ok && i<len; i++){
        if(!isalpha((unsigned char)ryadok[i])) ok=false;
    }
    if(!ok){
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
        return;
    }
    strcpy(o.client.name, ryadok);
    // 2. Телефон
    cout << "Телефон (10 цифр): ";
    if(!cin.getline(ryadok, sizeof(ryadok))) return;
    ok=(strlen(ryadok)==10 && ryadok[0]=='0');
    for(int i=0; ok && i<10; i++){
        if(!isdigit((unsigned char)ryadok[i])) ok=false;
    }
    if(!ok){
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
        return;
    }
    strcpy(o.client.phone, ryadok);
    // 3. Дата прийому
    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if(!cin.getline(ryadok, sizeof(ryadok))) return;
    if(!isValidDate(ryadok, o.date)){
        cout << "Помилка: некоректна дата." << endl;
        return;
    }
    // 4. Тип пристрою
    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    if(!cin.getline(ryadok, sizeof(ryadok))) return;
    int t=0;
    if(!perevirkaInt(ryadok, t) || t<1 || t>3){
        cout << "Помилка: тип пристрою має бути 1, 2 або 3." << endl;
        return;
    }
    o.type=(DeviceType)t;
    // 5. Дані пристрою
    if(o.type==DeviceType::PHONE){
        cout << "Останні 6 цифр IMEI: ";
        if(!cin.getline(ryadok, sizeof(ryadok))) return;
        ok=(strlen(ryadok)==6);
        for(int i=0; ok && i<6; i++){
            if(!isdigit((unsigned char)ryadok[i])) ok=false;
        }
        if(!ok){
            cout << "Помилка: потрібно рівно 6 цифр." << endl;
            return;
        }
        int imei=0;
        for(int i=0; i<6; i++) imei=imei*10+(ryadok[i]-'0');
        o.info.imei=imei;
    }
    else if(o.type==DeviceType::LAPTOP){
        cout << "Серійний номер: ";
        if(!cin.getline(ryadok, sizeof(ryadok))) return;
        len=strlen(ryadok);
        ok=(len>=1 && len<=11);
        for(int i=0; ok && i<len; i++){
            char c=ryadok[i];
            if(!((c>='A' && c<='Z') || isdigit((unsigned char)c))) ok=false;
        }
        if(!ok){
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер або цифр." << endl;
            return;
        }
        strcpy(o.info.serial, ryadok);
    }
    else{
        cout << "Діагональ (від 19 до 100 дюймів): ";
        if(!cin.getline(ryadok, sizeof(ryadok))) return;
        int inc=0;
        if(!perevirkaInt(ryadok, inc) || inc<19 || inc>100){
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100." << endl;
            return;
        }
        o.info.inches=inc;
    }
    // 6. Опис несправності
    cout << "Опис несправності: ";
    if(!cin.getline(ryadok, sizeof(ryadok))) return;
    len=strlen(ryadok);
    if(len<1 || len>80){
        cout << "Помилка: опис має містити від 1 до 80 байтів." << endl;
        return;
    }
    strcpy(o.problem, ryadok);
    // 7. Пріоритет
    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if(!cin.getline(ryadok, sizeof(ryadok))) return;
    int pr=0;
    if(!perevirkaInt(ryadok, pr) || pr<1 || pr>3){
        cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl;
        return;
    }
    o.priority=pr;
    // 8. Вартість
    cout << "Вартість (обернений польський запис): ";
    if(!cin.getline(ryadok, sizeof(ryadok))) return;
    if(!evalRPN(ryadok, o.price)){
        return;
    }
    Order *added=addOrder(list, o);
    enqueue(queueHead, added);
    pushAction(historyTop, ActionType::ADD, o);
    nextId++;
    int qCount=0;
    for(const QNode *q=queueHead; q!=nullptr; q=q->next) qCount++;
    cout << "Замовлення №" << o.id << " додано: вартість " << o.price << " грн, у черзі на ремонт: " << qCount << "." << endl;
}

//Punkt 2

ostream &operator<<(ostream &os, const Order &o) {
    char datePriyomu[16];
    sprintf(datePriyomu, "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);
    const char *typeStr = "";
    char infoBuf[32];
    if (o.type == DeviceType::PHONE) {
        typeStr = "PHONE";
        sprintf(infoBuf, "IMEI %06d", o.info.imei);
    } else if (o.type == DeviceType::LAPTOP) {
        typeStr = "LAPTOP";
        sprintf(infoBuf, "SN %s", o.info.serial);
    } else {
        typeStr = "TV";
        sprintf(infoBuf, "%d inch", o.info.inches);
    }
    const char *statusStr = "";
    if (o.status == Status::WAITING) {
        statusStr = "WAITING";
    } else if (o.status == Status::REPAIR) {
        statusStr = "REPAIR";
    } else {
        statusStr = "DONE";
    }
    char priceBuf[16];
    sprintf(priceBuf, "%d.%02d", o.price.hrn, o.price.kop);
    os << "| " << right << setw(3)  << o.id
       << " | " << left  << setw(15) << o.client.name
       << " | " << left  << setw(10) << o.client.phone
       << " | " << left  << setw(10) << datePriyomu
       << " | " << left  << setw(6)  << typeStr
       << " | " << left  << setw(14) << infoBuf
       << " | " << left  << setw(2)  << o.priority
       << " | " << left  << setw(7)  << statusStr
       << " | " << right << setw(9)  << priceBuf << " |";
    return os;
}

void printJournal(const OrderList &list, const QNode *queueHead) {
    if (list.head == nullptr) {
        cout << "Журнал порожній.\n";
        return;
    }
    const char *line = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    cout << line
         << "| №   | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  | Вартість  |\n"
         << line;
    for (const OrderNode *p = list.head; p != nullptr; p = p->next) {
        cout << p->data << '\n';
    }
    cout << line;
    int qCount = 0;
    for (const QNode *q = queueHead; q != nullptr; q = q->next) {
        qCount++;
    }
    cout << "Усього замовлень: " << list.size << ", у черзі на ремонт: " << qCount << '\n';
}

//punkt 3

void assignOrder(QNode *&queueHead, Master *&nextMaster) {
    if (queueHead == nullptr) {
        cout << "Черга на ремонт порожня.\n";
        return;
    }
    Order *order = dequeue(queueHead);
    order->status = Status::REPAIR;
    strcpy(order->masterName, nextMaster->name);
    int qCount = 0;
    for (const QNode *q = queueHead; q != nullptr; q = q->next) {
        qCount++;
    }
    cout << "Замовлення №" << order->id << " (пріоритет " << order->priority << ") передано майстру " << nextMaster->name << ".\n";
    cout << "Несправність: " << order->problem << "\n";
    cout << "У черзі залишилось: " << qCount << "\n";
    nextMaster = nextMaster->next;
}

//punkt 4

Master *findMaster(Master *head, const char *name) {
    if (head == nullptr) return nullptr;
    Master *curr = head;
    do {
        if (strcmp(curr->name, name) == 0) {
            return curr;
        }
        curr = curr->next;
    } while (curr != head);
    return nullptr;
}

void completeOrder(OrderList &list, Master *masterHead) {
    char ryadok[64];
    cout << "Номер замовлення: ";
    if (!cin.getline(ryadok, sizeof(ryadok))) return;
    int id=0;
    if (!perevirkaInt(ryadok, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }
    OrderNode *node=findById(list, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (node->data.status==Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру." << endl;
        return;
    }
    if (node->data.status==Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено." << endl;
        return;
    }
    node->data.status=Status::DONE;
    Master *m=findMaster(masterHead, node->data.masterName);
    if (m != nullptr) {
        m->doneCount++;
        m->revenue = m->revenue + node->data.price;
        cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name << ": виконано " << m->doneCount << ", виручка " << m->revenue << " грн." << endl;
    }
}

//punkt 5

void removeOrder(OrderList &list, QNode *&queueHead, Action *&historyTop) {
    char ryadok[64];
    cout << "Номер замовлення: ";
    if (!cin.getline(ryadok, sizeof(ryadok))) return;
    int id=0;
    if (!perevirkaInt(ryadok, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }
    OrderNode *node=findById(list, id);
    if (node==nullptr) {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (node->data.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }
    Order copy=node->data;
    removeFromQueue(queueHead, &node->data);
    deleteOrder(list, node);
    pushAction(historyTop, ActionType::DEL, copy);
    int qCount=0;
    for (const QNode *q=queueHead; q != nullptr; q=q->next) {
        qCount++;
    }
    cout << "Замовлення №" << id << " видалено. У журналі: " << list.size << ", у черзі: " << qCount << endl;
}

//punkt 6

void undoLastAction(OrderList &list, QNode *&queueHead, Action *&historyTop) {
    ActionType type;
    Order ord;
    if (!popAction(historyTop, type, ord)) {
        cout << "Немає дій для скасування." << endl;
        return;
    }

    if (type==ActionType::ADD) {
        OrderNode *node=findById(list, ord.id);
        if (node==nullptr || node->data.status != Status::WAITING) {
            cout << "Додавання замовлення №" << ord.id << " скасувати неможливо: його вже передано майстру." << endl;
            return;
        }
        removeFromQueue(queueHead, &node->data);
        deleteOrder(list, node);
        cout << "Скасовано додавання замовлення №" << ord.id << endl;
    } else {
        Order *added=addOrder(list, ord);
        enqueue(queueHead, added);
        cout << "Скасовано видалення замовлення №" << ord.id << ": його повернуто в кінець журналу і в чергу." << endl;
    }
}

//punkt 7

Money revenue(const OrderNode *p) {
    if (p == nullptr) return {0, 0};
    Money rest = revenue(p->next);
    if (p->data.status == Status::DONE) {
        return p->data.price + rest;
    }
    return rest;
}

void printReport(const OrderList &list, const Master *nextMaster) {
    if (list.size==0) {
        cout << "Журнал порожній." << endl;
    } else {
        Order **arr=new Order*[list.size];
        int i=0;
        for (OrderNode *curr=list.head; curr != nullptr; curr=curr->next) {
            arr[i++]=&curr->data;
        }
        for(int a = 0; a < list.size - 1; a++){
            for (int b=0; b < list.size-1-a; b++){
                bool swapNeeded=false;
                if(arr[b]->price < arr[b+1]->price){
                    swapNeeded=true;
                }
                else if(!(arr[b+1]->price < arr[b]->price) && arr[b]->id > arr[b+1]->id) {
                    swapNeeded=true;
                }
                if(swapNeeded){
                    Order *tmp=arr[b];
                    arr[b]=arr[b+1];
                    arr[b+1]=tmp;
                }
            }
        }
        cout << "Замовлення за вартістю:" << endl;
        for (int k = 0; k < list.size; k++) {
            const char *st = "WAITING";
            if (arr[k]->status == Status::REPAIR) st = "REPAIR";
            else if (arr[k]->status == Status::DONE) st = "DONE";
            cout << "№" << arr[k]->id << " " << arr[k]->price << " грн " << st << endl;
        }
        Money diff = arr[0]->price - arr[list.size - 1]->price;
        cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн" << endl;
        cout << "Виручка за завершеними ремонтами: " << revenue(list.head) << " грн" << endl;
        delete[] arr;
    }
    if (nextMaster != nullptr) {
        cout << "Майстри, починаючи з наступного в черзі:" << endl;
        const Master *m = nextMaster;
        do {
            cout << m->name << " виконано: " << m->doneCount
                 << ", виручка: " << m->revenue << " грн" << endl;
            m = m->next;
        } while (m != nextMaster);
    }
}

//punkt 8

void reverseJournal(OrderList &list) {
    if (list.head==nullptr) {
        cout << "Журнал порожній." << endl;
        return;
    }
    OrderNode *curr=list.head;
    OrderNode *temp=nullptr;
    while (curr != nullptr) {
        temp=curr->prev;
        curr->prev=curr->next;
        curr->next=temp;
        curr=curr->prev;
    }
    temp=list.head;
    list.head=list.tail;
    list.tail=temp;
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head->data.id << ", останнім №" << list.tail->data.id << "." << endl;
}

//punkt 9

void clearJournal(OrderList &list) {
    OrderNode *curr=list.head;
    while (curr != nullptr) {
        OrderNode *next=curr->next;
        delete curr;
        curr=next;
    }
    list.head=nullptr;
    list.tail=nullptr;
    list.size=0;
}

void clearQueue(QNode *&queueHead) {
    while (queueHead != nullptr) {
        QNode *next=queueHead->next;
        delete queueHead;
        queueHead=next;
    }
}

void clearHistory(Action *&historyTop) {
    while (historyTop != nullptr) {
        Action *next=historyTop->next;
        delete historyTop;
        historyTop=next;
    }
}

void clearMasters(Master *&masterHead) {
    if (masterHead==nullptr) return;
    Master *curr=masterHead->next;
    while (curr != masterHead) {
        Master *next=curr->next;
        delete curr;
        curr=next;
    }
    delete masterHead;
    masterHead=nullptr;
}

bool readMasters(Master *&masterHead) {
    char ryadok[256];
    cout << "Кількість майстрів (від 1 до 5): ";
    if(!cin.getline(ryadok, sizeof(ryadok))) return false;
    int n=0;
    if(!perevirkaInt(ryadok, n) || n<1 || n>5){
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5." << endl;
        return false;
    }
    cout << "Імена майстрів через пробіл: ";
    if(!cin.getline(ryadok, sizeof(ryadok))) return false;
    Master *tail=nullptr;
    int count=0;
    char *tok=strtok(ryadok, " ");
    while(tok!=nullptr) {
        int len=strlen(tok);
        bool ok=(len>=1 && len<=23);
        for(int i=0; ok && i<len; i++){
            if(!isalpha((unsigned char)tok[i])) ok=false;
        }
        if(count>=n || !ok){
            cout << "Помилка: кількість імен має дорівнювати " << n << ", кожне ім'я з латинських літер, до 23 символів." << endl;
            clearMasters(masterHead);
            return false;
        }
        for(Master *p=masterHead; p!=nullptr; p=p->next){
            if (strcmp(p->name, tok)==0) {
                cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
                clearMasters(masterHead);
                return false;
            }
        }
        Master *m=new Master;
        strcpy(m->name, tok);
        m->doneCount=0;
        m->revenue={0, 0};
        m->next=nullptr;
        if (masterHead==nullptr) masterHead=m;
        else tail->next=m;
        tail=m;
        count++;
        tok=strtok(nullptr, " ");
    }
    if(count!=n){
        cout << "Помилка: кількість імен має дорівнювати " << n << ", кожне ім'я з латинських літер, до 23 символів." << endl;
        clearMasters(masterHead);
        return false;
    }
    tail->next=masterHead;
    return true;
}

int main() {
    OrderList list={nullptr, nullptr, 0};
    QNode *queueHead=nullptr;
    Action *historyTop=nullptr;
    Master *masterHead=nullptr;
    if(!readMasters(masterHead)){
        return 0;
    }
    Master *nextMaster=masterHead;
    int nextId=101;
    char ryadok[64];
    bool running=true;
    while (running) {
        cout << endl << "=== Меню ===" << endl;
        cout << "1. Додати замовлення" << endl;
        cout << "2. Журнал замовлень" << endl;
        cout << "3. Видати замовлення майстру" << endl;
        cout << "4. Завершити ремонт" << endl;
        cout << "5. Видалити замовлення" << endl;
        cout << "6. Скасувати останню дію" << endl;
        cout << "7. Звіт" << endl;
        cout << "8. Розвернути журнал" << endl;
        cout << "0. Вийти" << endl;
        cout << "Ваш вибір: ";
        if(!cin.getline(ryadok, sizeof(ryadok))) break;
        int choice=0;
        if(!perevirkaInt(ryadok, choice)){
            cout << "Помилка: введіть номер пункту меню." << endl;
            continue;
        }
        switch (choice) {
            case 1:
                addOrderMenu(list, queueHead, historyTop, nextId);
                break;
            case 2:
                printJournal(list, queueHead);
                break;
            case 3:
                assignOrder(queueHead, nextMaster);
                break;
            case 4:
                completeOrder(list, masterHead);
                break;
            case 5:
                removeOrder(list, queueHead, historyTop);
                break;
            case 6:
                undoLastAction(list, queueHead, historyTop);
                break;
            case 7:
                printReport(list, nextMaster);
                break;
            case 8:
                reverseJournal(list);
                break;
            case 0:
                running=false;
                break;
            default:
                cout << "Помилка: пункту " << choice << " немає в меню." << endl;
                break;
        }
    }
    clearQueue(queueHead);
    clearHistory(historyTop);
    clearJournal(list);
    clearMasters(masterHead);
    return 0;
}