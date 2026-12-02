#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;


enum class DeviceType{
    PHONE = 1,
    LAPTOP,
    TV   
};
enum class Status{
    WAITING,
    REPAIR,
    DONE
};
enum class ActionType{
    ADD,
    DELETE
};
union DeviceInfo{
    int imei;
    char serial[12];
    int inches;
};
struct Money{
    int bills;
    int coins;
};

long long toKop(const Money &m){
    return (long long)m.bills*100+m.coins;
}
Money fromKop(long long k){
    Money m;
    m.coins=k%100;
    m.bills=k/100;
    return m;
}
Money operator+(const Money &a, const Money &b){
     long long x1,x2;
    x1= toKop(a);
    x2= toKop(b);
    return fromKop(x1+x2);
}
Money operator-(const Money &a, const Money &b){
    long long x1,x2;
    x1= toKop(a);
    x2= toKop(b);
    return fromKop(x1-x2);
}
Money operator*(const Money &a, int n){
    long long coins = toKop(a);
    coins*=n;
    return fromKop(coins);
}
bool operator<(const Money &a, const Money &b){
    long long x1,x2;
    x1= toKop(a);
    x2= toKop(b);
    return x1<x2;
}
ostream &operator<<(ostream &out, const Money &m){
    if(m.coins<1){
        out<<m.bills<<"."<<"00";
    }else if(m.coins<10){
        out<<m.bills<<"."<<"0"<<m.coins;
    }else{
    out<<m.bills<<"."<<m.coins;
    }
    return out;
}

bool parseInt(const char *s, int &out, int minV, int maxV){
    size_t len = strlen(s);
    if (len < 1 || len > 9) return false;      

    int val = 0;
    for (size_t i = 0; i < len; i++){
        if (!isdigit((unsigned char)s[i])) return false;   
        val = val * 10 + (s[i] - '0');
    }

    if (val < minV || val > maxV) return false;
    out = val;                                
    return true;
}

struct Date{
    int day;
    int month;
    int year;
};
struct Client{
    char name[16];
    char phone_number[11];
};
struct Order{
    int number;
    Client client;
    Date date;
    DeviceType type;
    DeviceInfo info;
    char description[81];
    int priority;
    Money price;
    Status status;
    char masters_name[24];
};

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
void initList(OrderList &list){
    list.head=list.tail=nullptr;
    list.size=0;
}
OrderNode *pushBack(OrderList &list, const Order &o){
    if (list.head == nullptr){
        list.head = new OrderNode{o, nullptr, nullptr};
        list.tail = list.head;
    } else {
        OrderNode *temp = list.tail;
        list.tail = new OrderNode{o, temp, nullptr};
        temp->next = list.tail;
    }
    list.size++;
    return list.tail;
}
OrderNode *findById(const OrderList &list, int id){
    OrderNode *p = list.head;
    while (p != nullptr){
        if (p->data.number == id) return p;
        p = p->next;
    }
    return nullptr;
}
void removeNode(OrderList &list, OrderNode *node){
    if (node == nullptr) return;

    if (node->prev != nullptr){
        node->prev->next = node->next;   
    } else {
        list.head = node->next;          
    }

    if (node->next != nullptr){
        node->next->prev = node->prev;   
    } else {
        list.tail = node->prev;          
    }

    delete node;
    list.size--;
}
void reverseList(OrderList &list){
    OrderNode *p = list.head;
    while (p != nullptr){
        OrderNode *tmp = p->next;       
        p->next = p->prev;
        p->prev = tmp;
        p = tmp;                         
    }
    OrderNode *t = list.head;
    list.head = list.tail;
    list.tail = t;
}
void clearList(OrderList &list){
    OrderNode *p = list.head;
    while (p != nullptr){
        OrderNode *nxt = p->next;
        delete p;
        p = nxt;
    }
    initList(list);
}

struct QNode{
    Order *ord;
    QNode *next;
};
void qInsert(QNode *&qhead, Order *o){
    QNode *n = new QNode{o, nullptr};

    if (qhead == nullptr || qhead->ord->priority < o->priority){
        n->next = qhead;
        qhead = n;
        return;
    }
    QNode *p = qhead;
    while (p->next != nullptr && p->next->ord->priority >= o->priority){
        p = p->next;
    }
    n->next = p->next;
    p->next = n;
}
Order *qPop(QNode *&qhead){
    if (qhead == nullptr) return nullptr;
    QNode *t = qhead;
    Order *o = t->ord;
    qhead = t->next;
    delete t;                 
    return o;
}
bool qRemove(QNode *&qhead, const Order *o){
    if (qhead == nullptr) return false;

    if (qhead->ord == o){
        QNode *t = qhead;
        qhead = t->next;
        delete t;
        return true;
    }

    QNode *p = qhead;
    while (p->next != nullptr && p->next->ord != o){
        p = p->next;
    }
    if (p->next == nullptr) return false;

    QNode *t = p->next;
    p->next = t->next;        
    delete t;
    return true;
}
int qCount(const QNode *qhead){
    int c = 0;
    while (qhead != nullptr){
        c++;
        qhead = qhead->next;
    }
    return c;
}
void qClear(QNode *&qhead){
    while (qhead != nullptr){
        QNode *t = qhead;
        qhead = qhead->next;
        delete t;
    }
}

struct Action{
    ActionType type;
    Order order;
    Action *next;
};
void pushAction(Action *&top, ActionType t, const Order &o){
    top = new Action{t, o, top};
}
bool popAction(Action *&top, Action &out){
    if (top == nullptr) return false;
    Action *t = top;
    out = *t;               
    top = t->next;
    delete t;
    return true;
}
bool isActionEmpty(const Action *top){
    return top == nullptr;
}
int countActions(const Action *top){
    int c = 0;
    while (top != nullptr){
        c++;
        top = top->next;
    }
    return c;
}
void clearActions(Action *&top){
    while (top != nullptr){
        Action *t = top;
        top = top->next;
        delete t;
    }
}

struct NumStack{
    Money val;
    NumStack* next;
};
void pushNum(NumStack *&top, const Money &v){
    top = new NumStack{v, top};
}
bool popNum(NumStack *&top, Money &out){
    if(top==nullptr){
        return false;
    }else{
        NumStack* temp=top;
        out=top->val;
        top=top->next;
        delete temp;
        return true;
    }
}
int countNums(const NumStack *top){
    const NumStack* current= top;
    int counter = 0;
    while(current!=nullptr){
        counter++;
        current=current->next;
    }
    return counter;
}
void clearNums(NumStack *&top){
    while(top!=nullptr){
        NumStack * temp = top;
        top=top->next;
        delete temp;
    }
}
bool parseMoney(const char *tok, Money &m){
    char whole[8];
    char frac[4];
    bool hasFrac = false;
    const char *dot = strchr(tok, '.');

    if (dot == nullptr){
        size_t len = strlen(tok);
        if (len < 1 || len > 6) return false;
        strcpy(whole, tok);
        strcpy(frac, "0");
    } else {
        hasFrac = true;
        size_t wlen = dot - tok;          
        size_t flen = strlen(dot + 1);    
        if (wlen < 1 || wlen > 6) return false;
        if (flen < 1 || flen > 2) return false;
        strncpy(whole, tok, wlen);
        whole[wlen] = '\0';
        strcpy(frac, dot + 1);
    }

    int h, k;
    if (!parseInt(whole, h, 0, 999999)) return false;
    if (!parseInt(frac, k, 0, 99)) return false;
    if (hasFrac && strlen(frac) == 1) k *= 10;   
    long long total = (long long)h * 100 + k;

    m = fromKop(total);                           
    return true;
}
const long long LIMIT_KOP = 10000000;   
bool rpnFail(NumStack *&top){           
    clearNums(top);
    return false;
}
bool evalRPN(const char *expr, Money &res){
    NumStack *top = nullptr;
    int tokens = 0;
    size_t i = 0;

    while (true){
        while (expr[i] == ' ') i++;
        if (expr[i] == '\0') break;

        char tok[64];
        int len = 0;
        bool tooLong = false;
        while (expr[i] != '\0' && expr[i] != ' '){
            if (len < 63) tok[len++] = expr[i];
            else tooLong = true;
            i++;
        }
        tok[len] = '\0';
        tokens++;

        bool isOp = !tooLong && len == 1 &&
                    (tok[0] == '+' || tok[0] == '-' || tok[0] == '*');

        if (isOp){
            Money a, b;
            if (!popNum(top, b) || !popNum(top, a)){
                cout << "Помилка у виразі: для операції «" << tok[0]
                     << "» бракує чисел." << endl;
                return rpnFail(top);
            }
            Money r;
            if (tok[0] == '+'){
                if (toKop(a) + toKop(b) > LIMIT_KOP){
                    cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                    return rpnFail(top);
                }
                r = a + b;
            } else if (tok[0] == '-'){
                if (a < b){
                    cout << "Помилка у виразі: проміжний результат від'ємний." << endl;
                    return rpnFail(top);
                }
                r = a - b;
            } else {
                if (b.coins != 0 || b.bills < 1 || b.bills > 100){
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100." << endl;
                    return rpnFail(top);
                }
                if (toKop(a) * b.bills > LIMIT_KOP){
                    cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                    return rpnFail(top);
                }
                r = a * b.bills;
            }
            pushNum(top, r);
        } else {
            Money v;
            if (tooLong || !parseMoney(tok, v)){
                cout << "Помилка у виразі: «" << tok
                     << "» не є числом або операцією." << endl;
                return rpnFail(top);
            }
            if (toKop(v) > LIMIT_KOP){
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                return rpnFail(top);
            }
            pushNum(top, v);
        }
    }

    if (tokens == 0){
        cout << "Помилка у виразі: порожній вираз." << endl;
        return rpnFail(top);
    }
    int cnt = countNums(top);
    if (cnt != 1){
        cout << "Помилка у виразі: у стеку залишилось чисел: " << cnt
             << ", а має бути одне." << endl;
        return rpnFail(top);
    }

    Money result;
    popNum(top, result);              
    if (toKop(result) == 0){
        cout << "Помилка у виразі: вартість не може дорівнювати 0.00." << endl;
        return false;
    }
    res = result;                        
    return true;
}

struct Master{
    char name[24];
    int done; 
    Money revenue;
    Master *next;
};
void addMaster(Master *&head, const char *name){
    Master *m = new Master;
    strncpy(m->name, name, 23);
    m->name[23] = '\0';
    m->done = 0;
    m->revenue = Money{0, 0};

    if (head == nullptr){
        head = m;
        m->next = m;
    } else {
        Master *last = head;
        while (last->next != head) last = last->next;
        last->next = m;
        m->next = head;
    }
}
Master *takeNext(Master *&cur){
    if (cur == nullptr) return nullptr;
    Master *res = cur;
    cur = cur->next;
    return res;
}
void printMasters(const Master *cur){
    if (cur == nullptr) return;
    const Master *p = cur;
    do {
        cout << "  " << left << setw(12) << p->name << right
             << " виконано: " << p->done
             << ", виручка: " << p->revenue << " грн" << endl;
        p = p->next;
    } while (p != cur);
}
void clearMasters(Master *&head){
    if (head == nullptr) return;

    Master *last = head;
    while (last->next != head) last = last->next;
    last->next = nullptr;               

    while (head != nullptr){
        Master *t = head;
        head = head->next;
        delete t;
    }
}
bool parseMasterNames(const char *line, int n, char names[][24]){
    int count = 0;
    size_t i = 0;

    while (true){
        while (line[i] == ' ') i++;
        if (line[i] == '\0') break;

        size_t start = i;
        while (line[i] != '\0' && line[i] != ' ') i++;
        size_t len = i - start;

        if (count >= n) return false;          
        if (len > 23) return false;             

        for (size_t j = start; j < i; j++){
            if (!isalpha((unsigned char)line[j])) return false;
        }

        strncpy(names[count], line + start, len);
        names[count][len] = '\0';

        for (int k = 0; k < count; k++){
            if (strcmp(names[k], names[count]) == 0) return false;   
        }
        count++;
    }
    return count == n;                          
}


bool readLine(char *buf, int size){
    cin.getline(buf, size);

    if (cin.eof() && cin.gcount() == 0) return false;
    if (cin.bad()) return false;

    if (cin.fail() && !cin.eof()){
        cin.clear();
        char c;
        while (cin.get(c) && c != '\n'){
        }
    }

    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\r') buf[len - 1] = '\0';

    return true;
}
bool isLatinWord(const char *s, int minLen, int maxLen){
    int len=strlen(s);
    for (int i = 0; i < len; i++)
    {
        if(!isalpha((unsigned char)s[i])){
            return false;
        }
    }
    if(len<minLen){
        return false;
    }
    if(len>maxLen){
        return false;
    }
    return true;    
}
bool isPhone(const char *s){
    size_t len = strlen(s);
    if (len!=10) return false;
    if(s[0]!='0') return false;
    for (size_t i = 0; i < len; i++)
    {
        if(!isdigit((unsigned char)s[i])){
            return false;
        }
    }
    return true;
}
bool isLeap(int y){
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}
int daysInMonth(int m, int y){
    switch (m){
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            if (isLeap(y)){
                return 29;
            }
            return 28;
        default:
            return 0;
    }
}
bool parseDate(const char *s, Date &d){
    if (strlen(s) != 10) return false;
    if (s[2] != '.' || s[5] != '.') return false;

    for (int i = 0; i < 10; i++){
        if (i == 2 || i == 5) continue;              
        if (!isdigit((unsigned char)s[i])) return false;
    }

    int day   = (s[0] - '0') * 10 + (s[1] - '0');
    int month = (s[3] - '0') * 10 + (s[4] - '0');
    int year  = (s[6] - '0') * 1000 + (s[7] - '0') * 100
              + (s[8] - '0') * 10 + (s[9] - '0');

    if (year < 2000 || year > 2099) return false;
    if (month < 1 || month > 12) return false;
    if (day < 1 || day > daysInMonth(month, year)) return false;

    d.day = day;
    d.month = month;
    d.year = year;                                     
    return true;
}
bool parseImei(const char *s, int &out){
    if (strlen(s) != 6) return false;
    int val = 0;
    for (int i = 0; i < 6; i++){
        if (!isdigit((unsigned char)s[i])) return false;
        val = val * 10 + (s[i] - '0');
    }
    out = val;
    return true;
}
bool isSerial(const char *s){
    size_t len = strlen(s);
    if (len < 1 || len > 11) return false;
    for (size_t i = 0; i < len; i++){
        bool upper = (s[i] >= 'A' && s[i] <= 'Z');
        bool digit = (s[i] >= '0' && s[i] <= '9');
        if (!upper && !digit) return false;
    }
    return true;
}
bool parseInches(const char *s, int &out){
    return parseInt(s, out, 19, 100);
}
bool isProblem(const char *s){
    size_t len = strlen(s);
    return len >= 1 && len <= 80;
}

const char *typeName(DeviceType t){
    if (t == DeviceType::PHONE) return "PHONE";
    if (t == DeviceType::LAPTOP) return "LAPTOP";
    return "TV";
}
const char *statusName(Status s){
    if (s == Status::WAITING) return "WAITING";
    if (s == Status::REPAIR) return "REPAIR";
    return "DONE";
}
void formatDetails(const Order &o, char *buf){
    if (o.type == DeviceType::PHONE) sprintf(buf, "IMEI %06d", o.info.imei);
    else if (o.type == DeviceType::LAPTOP) sprintf(buf, "SN %s", o.info.serial);
    else sprintf(buf, "%d inch", o.info.inches);
}
void formatMoney(const Money &m, char *buf){
    char tmp[16];
    sprintf(tmp, "%d.%02d", m.bills, m.coins);
    sprintf(buf, "%9s", tmp);
}
ostream &operator<<(ostream &os, const Order &o){
    char det[32], price[32], line[200];
    formatDetails(o, det);
    formatMoney(o.price, price);
    sprintf(line, "| %3d | %-15s | %-10s | %02d.%02d.%04d | %-6s | %-14s | %2d | %-7s | %s |",o.number, o.client.name, o.client.phone_number,o.date.day, o.date.month, o.date.year,typeName(o.type), det, o.priority,statusName(o.status), price);
    os << line;
    return os;
}
void printHeader(){
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+" << endl;
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |" << endl;
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+" << endl;
}
void printTable(const OrderList &list, int queueCount){
    if (list.head == nullptr){
        cout << "Журнал порожній." << endl;
        return;
    }
    printHeader();
    for (const OrderNode *p = list.head; p != nullptr; p = p->next){
        cout << p->data << endl;
    }
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+" << endl;
    cout << "Усього замовлень: " << list.size << ", у черзі на ремонт: " << queueCount << endl;
}


// ================= МЕНЮ =================

// пункт 1
void menuAddOrder(OrderList &list, QNode *&qhead, Action *&actions, int &nextId){
    char buf[256];
    Order o{};
    int t = 0, p = 0;

    cout << "Ім'я клієнта: ";
    if (!readLine(buf, 256)) return;
    if (!isLatinWord(buf, 1, 15)){
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl; return;
    }
    strcpy(o.client.name, buf);

    cout << "Телефон (10 цифр): ";
    if (!readLine(buf, 256)) return;
    if (!isPhone(buf)){
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl; return;
    }
    strcpy(o.client.phone_number, buf);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if (!readLine(buf, 256)) return;
    if (!parseDate(buf, o.date)){
        cout << "Помилка: некоректна дата." << endl; return;
    }

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    if (!readLine(buf, 256)) return;
    if (!parseInt(buf, t, 1, 3)){
        cout << "Помилка: тип пристрою має бути 1, 2 або 3." << endl; return;
    }
    o.type = (DeviceType)t;
    o.info = DeviceInfo{};

    if (o.type == DeviceType::PHONE){
        cout << "Останні 6 цифр IMEI: ";
        if (!readLine(buf, 256)) return;
        if (!parseImei(buf, o.info.imei)){
            cout << "Помилка: потрібно рівно 6 цифр." << endl; return;
        }
    } else if (o.type == DeviceType::LAPTOP){
        cout << "Серійний номер (великі літери й цифри, до 11): ";
        if (!readLine(buf, 256)) return;
        if (!isSerial(buf)){
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр." << endl; return;
        }
        strcpy(o.info.serial, buf);
    } else {
        cout << "Діагональ (дюймів, 19-100): ";
        if (!readLine(buf, 256)) return;
        if (!parseInches(buf, o.info.inches)){
            cout << "Помилка: діагональ має бути від 19 до 100 дюймів." << endl; return;
        }
    }

    cout << "Опис несправності: ";
    if (!readLine(buf, 256)) return;
    if (!isProblem(buf)){
        cout << "Помилка: опис має містити від 1 до 80 байтів." << endl; return;
    }
    strcpy(o.description, buf);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if (!readLine(buf, 256)) return;
    if (!parseInt(buf, p, 1, 3)){
        cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl; return;
    }
    o.priority = p;

    cout << "Вартість (обернений польський запис): ";
    if (!readLine(buf, 256)) return;
    if (!evalRPN(buf, o.price)) return;

    o.number = nextId;
    o.status = Status::WAITING;
    o.masters_name[0] = '\0';

    OrderNode *n = pushBack(list, o);
    qInsert(qhead, &n->data);
    pushAction(actions, ActionType::ADD, o);
    nextId++;

    cout << "Замовлення №" << o.number << " додано: вартість " << o.price
         << " грн, у черзі на ремонт: " << qCount(qhead) << "." << endl;
}

// пункт 2
void menuList(const OrderList &list, const QNode *qhead){
    printTable(list, qCount(qhead));
}

// пункт 3
void menuAssign(QNode *&qhead, Master *&cur){
    Order *o = qPop(qhead);
    if (o == nullptr){
        cout << "Черга на ремонт порожня." << endl;
        return;
    }
    Master *m = takeNext(cur);
    o->status = Status::REPAIR;
    strcpy(o->masters_name, m->name);
    cout << "Замовлення №" << o->number << " (пріоритет " << o->priority
         << ") передано майстру " << m->name << "." << endl;
    cout << "Несправність: " << o->description << endl;
    cout << "У черзі залишилось: " << qCount(qhead) << endl;
}

// пункт 4
void menuFinish(OrderList &list, Master *head){
    char buf[256];
    int id;
    cout << "Номер замовлення: ";
    if (!readLine(buf, 256)) return;
    if (!parseInt(buf, id, 0, 999999999)){
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }
    OrderNode *n = findById(list, id);
    if (n == nullptr){
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (n->data.status == Status::WAITING){
        cout << "Замовлення №" << id << " ще не передано майстру." << endl;
        return;
    }
    if (n->data.status == Status::DONE){
        cout << "Замовлення №" << id << " уже завершено." << endl;
        return;
    }
    Master *m = head;
    do {
        if (strcmp(m->name, n->data.masters_name) == 0) break;
        m = m->next;
    } while (m != head);

    n->data.status = Status::DONE;
    m->done++;
    m->revenue = m->revenue + n->data.price;
    cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name
         << ": виконано " << m->done << ", виручка " << m->revenue << " грн." << endl;
}

// пункт 5
void menuDelete(OrderList &list, QNode *&qhead, Action *&actions){
    char buf[256];
    int id;
    cout << "Номер замовлення: ";
    if (!readLine(buf, 256)) return;
    if (!parseInt(buf, id, 0, 999999999)){
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }
    OrderNode *n = findById(list, id);
    if (n == nullptr){
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (n->data.status != Status::WAITING){
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }
    pushAction(actions, ActionType::DELETE, n->data);
    qRemove(qhead, &n->data);
    removeNode(list, n);
    cout << "Замовлення №" << id << " видалено. У журналі: " << list.size
         << ", у черзі: " << qCount(qhead) << "." << endl;
}

// пункт 6
void menuUndo(OrderList &list, QNode *&qhead, Action *&actions){
    Action a;
    if (!popAction(actions, a)){
        cout << "Немає дій для скасування." << endl;
        return;
    }
    int id = a.order.number;
    if (a.type == ActionType::ADD){
        OrderNode *n = findById(list, id);
        if (n == nullptr) return;
        if (n->data.status != Status::WAITING){
            cout << "Додавання замовлення №" << id
                 << " скасувати неможливо: його вже передано майстру." << endl;
            return;
        }
        qRemove(qhead, &n->data);
        removeNode(list, n);
        cout << "Скасовано додавання замовлення №" << id << "." << endl;
    } else {
        OrderNode *n = pushBack(list, a.order);
        qInsert(qhead, &n->data);
        cout << "Скасовано видалення замовлення №" << id
             << ": його повернуто в кінець журналу і в чергу." << endl;
    }
}

// пункт 7
Money revenue(const OrderNode *p){
    if (p == nullptr) return Money{0, 0};
    Money r = revenue(p->next);
    if (p->data.status == Status::DONE) r = r + p->data.price;
    return r;
}

bool before(const Order *a, const Order *b){
    if (b->price < a->price) return true;
    if (a->price < b->price) return false;
    return a->number < b->number;
}

void sortOrders(Order **arr, int n){
    for (int i = 1; i < n; i++){
        Order *key = arr[i];
        int j = i - 1;
        while (j >= 0 && before(key, arr[j])){
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void menuReport(const OrderList &list, const Master *cur){
    if (list.head == nullptr){
        cout << "Журнал порожній." << endl;
        return;
    }
    int n = list.size;
    Order **arr = new Order*[n];
    int i = 0;
    for (OrderNode *p = list.head; p != nullptr; p = p->next) arr[i++] = &p->data;

    sortOrders(arr, n);

    cout << "Замовлення за вартістю:" << endl;
    for (i = 0; i < n; i++){
        char tmp[24], line[100];
        sprintf(tmp, "%d.%02d", arr[i]->price.bills, arr[i]->price.coins);
        sprintf(line, "  №%d%11s грн  %s", arr[i]->number, tmp, statusName(arr[i]->status));
        cout << line << endl;
    }
    cout << "Різниця між найдорожчим і найдешевшим: "
         << (arr[0]->price - arr[n - 1]->price) << " грн" << endl;
    delete[] arr;

    cout << "Виручка за завершеними ремонтами: " << revenue(list.head) << " грн" << endl;
    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    printMasters(cur);
}

// пункт 8
void menuReverse(OrderList &list){
    if (list.head == nullptr){
        cout << "Журнал порожній." << endl;
        return;
    }
    reverseList(list);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head->data.number
         << ", останнім №" << list.tail->data.number << "." << endl;
}

// чи є в рядку повтор слів (щоб вибрати текст помилки)
bool hasDuplicateWords(const char *line){
    char w[32][24];
    int c = 0;
    size_t i = 0;
    while (true){
        while (line[i] == ' ') i++;
        if (line[i] == '\0') break;
        size_t s = i;
        while (line[i] != '\0' && line[i] != ' ') i++;
        size_t len = i - s;
        if (len > 23 || c >= 32) return false;
        strncpy(w[c], line + s, len);
        w[c][len] = '\0';
        for (int k = 0; k < c; k++)
            if (strcmp(w[k], w[c]) == 0) return true;
        c++;
    }
    return false;
}
void printMenu(){
    cout << endl;
    cout << "===== Сервісний центр =====" << endl;
    cout << "1. Додати замовлення" << endl;
    cout << "2. Журнал замовлень" << endl;
    cout << "3. Видати замовлення майстру" << endl;
    cout << "4. Завершити ремонт" << endl;
    cout << "5. Видалити замовлення" << endl;
    cout << "6. Скасувати останню дію" << endl;
    cout << "7. Звіт" << endl;
    cout << "8. Розвернути журнал" << endl;
    cout << "0. Вийти" << endl;
}
int main(){
    char buf[256];
    int n;

    cout << "Кількість майстрів (від 1 до 5): ";
    if (!readLine(buf, 256)) return 0;
    if (!parseInt(buf, n, 1, 5)){
        cout << "Помилка: кількість майстрів має бути від 1 до 5." << endl;
        return 0;
    }
    cout << "Імена майстрів через пробіл: ";
    if (!readLine(buf, 256)) return 0;
    char names[5][24];
    if (!parseMasterNames(buf, n, names)){
        if (hasDuplicateWords(buf))
            cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
        else
            cout << "Помилка: кількість імен має дорівнювати " << n
                 << ", кожне ім'я з латинських літер, до 23 символів." << endl;
        return 0;
    }

    Master *head = nullptr;
    for (int i = 0; i < n; i++) addMaster(head, names[i]);
    Master *cur = head;

    OrderList list;
    initList(list);
    QNode *queue = nullptr;
    Action *actions = nullptr;
    int nextId = 101;

    while (true){
        printMenu();
        cout << "Ваш вибір: ";
        if (!readLine(buf, 256)) break;
        int c;
        if (!parseInt(buf, c, 0, 999999999)){
            cout << "Помилка: введіть номер пункту меню." << endl;
            continue;
        }
        if (c == 0) break;
        switch (c){
            case 1: menuAddOrder(list, queue, actions, nextId); break;
            case 2: menuList(list, queue); break;
            case 3: menuAssign(queue, cur); break;
            case 4: menuFinish(list, head); break;
            case 5: menuDelete(list, queue, actions); break;
            case 6: menuUndo(list, queue, actions); break;
            case 7: menuReport(list, cur); break;
            case 8: menuReverse(list); break;
            default:
                cout << "Помилка: пункту " << c << " немає в меню." << endl;
        }
    }

    qClear(queue);
    clearActions(actions);
    clearList(list);
    clearMasters(head);
    return 0;
}