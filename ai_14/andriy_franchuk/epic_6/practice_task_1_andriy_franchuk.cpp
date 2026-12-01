#include <iostream>
#include <iomanip>
#include <cstring>
#include <cctype>
#include <cstdio>

using namespace std;

const int Max_size = 256;

enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionType { ADD, REMOVE };

struct Money { 
    int hrn; 
    int kop;
};

struct Date{
    int d;
    int m;
    int y;
};

struct Client{
    char name[16];
    char phone[11];
};

union DeviceInfo { int imei; char serial[12]; int inches; };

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
    Order order;
    OrderNode* next;
    OrderNode* prev;
};
struct OrderList{
    OrderNode *head;
    OrderNode *tail;
    int size;
};

struct QNode{
    Order *order;
    QNode *next;
};

struct Master{
    char name[24];
    int count;
    Money revenue;
    Master* next;
};

struct NumNode {
    Money value;
    NumNode *next;
};

struct Action{
    ActionType type;
    Order order;
    Action* next;
};

void pushNum(NumNode *&top, const Money &v);
bool popNum(NumNode *&top, Money &v);
void clearNums(NumNode *&top);
void pushAction(Action *&top, ActionType type, const Order &o);
bool popAction(Action *&top, Action &out);

OrderNode *findById(const OrderList &l, int id);
void appendOrder(const Order &o, OrderList &list);
void removeById(OrderList &l, int id, Order *copy = nullptr);
void enqueue(QNode *&head, Order &o);
void removeFromQueue(QNode *&head, int id);
int queueSize(QNode *head);
Master *create_master(int n, char *line, Master *&next_master);
Money revenue(const OrderNode *p);

bool readLine(char *buf, int size);
bool parseInt(const char *s, int &out);
bool parseNumber(const char *s, Money &value);
bool latin(char c);
bool validName(const char *s, int n);
bool validPhone(const char *s);
bool validDate(const char *s, Date &d);
bool evalRPN(const char *expr, Money &res);

const char *typeName(DeviceType t);
const char *statusName(Status s);
char **splitWords(const char *text, int &count);

void option1(OrderList &list, QNode *&queue, int &nextId, Action *&history);
void option2(const OrderList &list, QNode *queue);
void option3(QNode *&queue, Master *&nextMaster);
void option4(OrderList &list, Master *masters);
void option5(OrderList &list, QNode *&queue, Action *&history);
void option6(OrderList &list, QNode *&queue, Action *&history);
void option7(const OrderList &list, Master *masters, Master *nextMaster);
void option8(OrderList &list);

void freeWords(char **&words, int &count);
void freeMasters(Master *&masters);
void freeList(OrderList &list);
void freeQNode(QNode *&queue);
void freeAction(Action *&history);

Money operator+(const Money &a, const Money &b) {
    Money c;
    c.hrn = a.hrn + b.hrn;
    c.kop = a.kop + b.kop;
    c.hrn += c.kop/100;
    c.kop = c.kop%100;
    return c;
}
Money operator-(const Money &a, const Money &b) {
    Money c;
    c.hrn = a.hrn - b.hrn;
    c.kop = a.kop - b.kop;

    if (c.kop < 0) {
        c.hrn--;
        c.kop += 100;
    }

    return c;
}
Money operator*(const Money &a, long long b) {
    Money c;
    c.hrn = a.hrn*b;
    c.kop = a.kop*b;
    c.hrn += c.kop/100;
    c.kop = c.kop%100;
    return c;
}

bool operator<(const Money &a, const Money &b) {
    return 100*a.hrn+a.kop < 100*b.hrn+b.kop;
}

bool operator<(const Money &a, long long b) {
    return 100*a.hrn+a.kop < b;
}

bool operator<=(const Money &a, long long b) {
    return 100*a.hrn+a.kop <= b;
}

bool operator>(const Money &a, long long b) {
    return 100*a.hrn+a.kop > b;
}

ostream &operator<<(ostream &os, const Money &m) {
    os << m.hrn << '.' << setw(2) << setfill('0') << m.kop << setfill(' ');
    return os;
}

ostream& operator<<(ostream &os, const Order& o) {
        char line[256], info[40], price[24];
        if (o.type == DeviceType::PHONE)
            sprintf(info, "IMEI %06d", o.info.imei);
        else if (o.type == DeviceType::LAPTOP)
            sprintf(info, "SN %s", o.info.serial);
        else
            sprintf(info, "%d inch", o.info.inches);
        sprintf(price, "%d.%02d", o.price.hrn, o.price.kop);
        snprintf(line, sizeof(line), "| %3d | %-15s | %-10s | %02d.%02d.%04d | %-6s | %-14s | %2d | %-7s | %9s |\n", o.id, o.client.name, o.client.phone, o.date.d, o.date.m, o.date.y, typeName(o.type), info, o.priority, statusName(o.status), price);
        os << line;
        return os;
}

int main(){
    char buf[Max_size];
    int n;
    cout << "Кількість майстрів (від 1 до 5): ";
    if (!readLine(buf, sizeof(buf)) || !parseInt(buf, n) || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути від 1 до 5.\n";
        return 0;
    }

    char line[Max_size];
    cout << "Імена майстрів через пробіл: ";
    if (!readLine(line, sizeof(line))) {
        return 0;
    }

    Master* nextmaster = nullptr;
    Master* masters = create_master(n, line, nextmaster);

    if(masters == nullptr){
        return 0;
    }

    int choice = -1;
    int id = 101;
    OrderList list = {nullptr, nullptr, 0};
    QNode* queue = nullptr;
    Action* history = nullptr;
    do{
        cout << "Меню:" << endl;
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
        if (!readLine(buf, sizeof(buf))) {
            break;
        }
        if (!parseInt(buf, choice)) {
            cout << "Помилка: введіть номер пункту меню.\n";
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1:{
                option1(list, queue, id, history);
                break;
            }
            case 2:{
                option2(list, queue);
                break;
            }
            case 3:{
                option3(queue, nextmaster);
                break;
            }
            case 4:{
                option4(list, masters);
                break;
            }
            case 5:{
                option5(list, queue, history);
                break;
            }
            case 6:{
                option6(list, queue, history);
                break;
            }
            case 7:{
                option7(list, masters, nextmaster);
                break;
            }
            case 8:{
                option8(list);
                break;
            }
            case 0:{
                break;
            }
            default:{
                cout << "Помилка: Неправильний пункт" << endl;
                break;
            }
        }
    }while(choice != 0);
    freeMasters(masters);
    freeList(list);
    freeQNode(queue);
    freeAction(history);
}

bool latin(char c){
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

char **splitWords(const char *text, int &count){
    char buf[Max_size];
    strcpy(buf, text);
    char **words = new char*[Max_size];
    count = 0;
    char *t = strtok(buf, " ");
    while (t != NULL) {
        words[count] = new char[strlen(t) + 1];
        strcpy(words[count], t);
        count++;
        t = strtok(NULL, " ");
    }
    return words;
}

void freeWords(char **&words, int &count) {
    for(int i = 0; i < count; i++){
        delete[] words[i];
        words[i] = nullptr;
    }
    delete[] words;
    words = nullptr;
    count = 0;
}

void freeMasters(Master* &masters) {
    if (!masters) return;

    Master* p = masters->next;

    while (p != masters) {
        Master* next = p->next;
        delete p;
        p = next;
    }

    delete masters;
    masters = nullptr;
}

void freeList(OrderList &list) {
    OrderNode* p = list.head;
    OrderNode* n = p;
    while(n){
        n = p->next;
        delete p;
        p = n;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

void freeQNode(QNode* &queue) {
    QNode* p = queue;
    while(p){
        p = queue->next;
        delete queue;
        queue = p;
    }
    queue = nullptr;
}

void freeAction(Action* &action) {
    Action* p = action;
    while(p){
        p = action->next;
        delete action;
        action = p;
    }
    action = nullptr;
}



OrderNode *findById(const OrderList &l, int id) {
    for (OrderNode *p = l.head; p; p = p->next)
        if (p->order.id == id) return p;
    return nullptr;
}

void pushNum(NumNode *&top, const Money &v) {
    NumNode *n = new NumNode;
    n->value.kop = v.kop;
    n->value.hrn = v.hrn;
    n->next = top;
    top = n;
}

void pushAction(Action *&top, ActionType type, const Order &o) {
    Action *a = new Action;
    a->type = type;
    a->order = o;
    a->next = top;
    top = a;
}
bool popAction(Action *&top, Action &out) {
    if (!top) return 0;
    Action *p = top;
    out = *p;
    top = p->next;
    delete p;
    return 1;
}

bool popNum(NumNode *&top, Money &v) {
    if (!top) return 0;
    NumNode *p = top;
    v.hrn = p->value.hrn;
    v.kop = p->value.kop;
    top = p->next;
    delete p;
    return 1;
}

void clearNums(NumNode *&top) {
    while (top) {
        NumNode *n = top->next;
        delete top;
        top = n;
    }
}

Money revenue(const OrderNode *p) {
    if (!p) return Money{0, 0};
    Money rest = revenue(p->next);
    if (p->order.status == Status::DONE) return p->order.price + rest;
    return rest;
}

bool readLine(char *buf, int size) {
    if (!cin.getline(buf, size)) {
        if (cin.eof()) return 0;
        cin.clear();
        cin.ignore(10000, '\n');
        buf[0] = '\0';
    }
    return 1;
}

bool parseInt(const char *s, int &out) {
    if (!s || !*s) return 0;
    int i = 0;
    bool neg = 0;
    if (s[0] == '-') {
        neg = 1;
        i = 1;
        if (!s[1]) return 0;
    }
    long long val = 0;
    for (; s[i]; ++i) {
        if (!isdigit((unsigned char)s[i])) return 0;
        val = val * 10 + (s[i] - '0');
        if (val > 1000000000LL) return 0; // захист від переповнення int
    }
    out = neg ? -(int)val : (int)val;
    return 1;
}

void removeById(OrderList &l, int id, Order *copy) {
    OrderNode *p = findById(l, id);
    if (!p) return;
    if (copy) *copy = p->order;
    if (p->prev) p->prev->next = p->next;
    else l.head = p->next;
    if (p->next) p->next->prev = p->prev;
    else l.tail = p->prev;
    delete p;
    --l.size;
    return;
}

void removeFromQueue(QNode *&head, int id) {
    QNode *p = head, *prev = nullptr;
    while (p) {
        if (p->order->id == id) {
            if (prev) prev->next = p->next;
            else head = p->next;
            delete p;
            return;
        }
        prev = p;
        p = p->next;
    }
    return;
}

bool parseNumber(const char *s, Money &value) {
    if (!s || !*s) return 0;
    int before = 0, after = 0;
    long long whole = 0, frac = 0;
    bool dot = 0;
    for (int i = 0; s[i]; ++i) {
        if (s[i] == '.') {
            if (dot) return 0;
            dot = 1;
            continue;
        }
        if (!isdigit((unsigned char)s[i])) return 0;
        if (!dot) {
            if (++before > 6) return 0;
            whole = whole * 10 + (s[i] - '0');
        } else {
            if (++after > 2) return 0;
            frac = frac * 10 + (s[i] - '0');
        }
    }
    if (before == 0 || (dot && after == 0)) return 0;
    if (after == 1) frac *= 10;
    value.hrn = whole;
    value.kop = frac;
    return value <= 10000000;
}

const char* typeName(DeviceType t){
    if(t == DeviceType::PHONE){
        return (char*)"Phone";
    }else if(t == DeviceType::LAPTOP){
        return (char*)"Laptop";
    }else{
        return (char*)"TV";
    }
}

const char* statusName(Status s){
    if(s == Status::WAITING){
        return (char*)"Waiting";
    }else if(s == Status::REPAIR){
        return (char*)"Repair";
    }else{
        return (char*)"Done";
    }
}



bool validName(const char *s, int n){
    if(strlen(s) > n || strlen(s) < 1){
        cout << "Помилка: кожне ім'я має до "<< n << " символів." << endl;
        return 0;
    }
    for (int i = 0; s[i]; ++i){
        if (!isalpha((unsigned char)s[i]) || (unsigned char)s[i] > 127){
            cout << "Помилка: ім'я має містити тільки латинські літери" << endl;
            return 0;
        }
    }
    return 1;
}

bool validPhone(const char *s) {
    if (strlen(s) != 10 || s[0] != '0') return 0;
    for (int i = 0; s[i]; ++i) if (!isdigit((unsigned char)s[i])) return 0;
    return 1;
}

bool validDate(const char *s, Date &d) {
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.') return 0;
    for (int i = 0; i < 10; ++i)
        if (i != 2 && i != 5 && !isdigit((unsigned char)s[i])) return 0;
    d.d = (s[0]-'0')*10 + s[1]-'0';
    d.m = (s[3]-'0')*10 + s[4]-'0';
    d.y = (s[6]-'0')*1000 + (s[7]-'0')*100 + (s[8]-'0')*10 + s[9]-'0';
    if (d.y < 2000 || d.y > 2099 || d.m < 1 || d.m > 12) return 0;
    int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    bool leap = (d.y % 4 == 0);
    if (leap) days[1] = 29;
    return d.d >= 1 && d.d <= days[d.m - 1];
}

bool evalRPN(const char *expr, Money &res){
    char buf[512];
    strcpy(buf, expr);
    NumNode* st = nullptr;
    bool any = 0;
    char* tok = strtok(buf, " ");
    while(tok){
        any = 1;
        if (strcmp(tok, "+") == 0 || strcmp(tok, "-") == 0 || strcmp(tok, "*") == 0) {
            Money b, a;
            if (!popNum(st, b) || !popNum(st, a)) {
                cout << "Помилка у виразі: для операції \"" << tok << "\" бракує чисел.\n";
                clearNums(st); return 0;
            }
            Money r = {0, 0};
            if (tok[0] == '+'){
                r = a + b;
            }
            else if (tok[0] == '-') {
                if (a < b) {
                    cout << "Помилка у виразі: проміжний результат від'ємний.\n";
                    clearNums(st); return 0;
                }
                r = a - b;
            } else {
                if(b.kop != 0 || b.hrn < 1 || b.hrn > 100){
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                    clearNums(st); return 0;
                }
                r = a * b.hrn;
            }
            if (r > 10000000) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                clearNums(st); return 0;
            }
            pushNum(st, r);
        }else{
            Money v;
            if (!parseNumber(tok, v)) {
                cout << "Помилка у виразі: \"" << tok << "\" не є числом або операцією.\n";
                clearNums(st); 
                return 0;
            }
            pushNum(st, v);
    }
    tok = strtok(nullptr, " \t");
    }
    
    if (!any) {
        cout << "Помилка у виразі: порожній вираз.\n";
        clearNums(st); return 0;
    }
    if (!st || st->next) {
        cout << "Помилка у ви+разі: у стеку залишилось чисел: ";
        int count = 0;
        for (NumNode *p = st; p; p = p->next) ++count;
        cout << count << ", а має бути одне.\n";
        clearNums(st); return 0;
    }
    Money v;
    popNum(st, v);
    if (v <= 0) {
        cout << "Помилка у виразі: вартість не може дорівнювати 0.00 грн.\n";
        return 0;
    }
    res = v;
    return 1;
}


Master* create_master(int n, char* line, Master* &next_master){
    for(int i = 0; i < strlen(line); i++){
        if(!latin(line[i]) && line[i] != ' '){
            cout << "Помилка: кожне ім'я має бути з латинських літер, до 23 символів." << endl;
            return nullptr;
        }
    }

    int count = 0;
    char **names = splitWords(line, count);
    if(count != n){
        cout << "Помилка: кількість імен має дорівнювати " << n << endl;
        freeWords(names, count);
        return nullptr;
    }

    for(int i = 0; i < n; i++){
        if(!validName(names[i], 23)){
            freeWords(names, count);
            return nullptr;
        }
        for(int j = i+1; j < n; j++){
            if(!strcmp(names[i], names[j])){
                cout << "Помилка: імена майстрів не повинні повторюватися."<< endl;
                freeWords(names, count);
                return nullptr;
            }
        }
    }
    Master* masters[5];
    masters[0] = new Master{"", 0, {0, 0}, nullptr};
    strcpy(masters[0]->name, names[0]);
    for(int i = 1; i < n; i++){
        masters[i] = new Master{"", 0, {0, 0}, nullptr};
        strcpy(masters[i]->name, names[i]);
        masters[i-1]->next = masters[i];
    }
    masters[n-1]->next = masters[0];
    next_master = masters[0];
    freeWords(names, count);
    return masters[0];
}

void appendOrder(const Order &o, OrderList &list){
    OrderNode* p = new OrderNode;
    p->order = o;
    p->next = nullptr;
    p->prev = list.tail;
    if(list.tail){
        list.tail->next = p;
    }else{
        list.head = p;
    }
    list.tail = p;
    list.size++;
}

void enqueue(QNode *&head, Order &o){
    QNode* p = new QNode;
    p->order = &o;
    p->next = nullptr;
    if(!head || o.priority > head->order->priority){
        p->next = head;
        head = p;
        return;
    }

    QNode* n = head;
    while(n->next && o.priority <= n->next->order->priority){
        n = n->next;
    }

    p->next = n->next;
    n->next = p;
}

int queueSize(QNode* head){
    int n = 0;
    while(head){
        n++;
        head = head->next;
    }
    return n;
}

void option1(OrderList &list, QNode* &queue, int &nextId, Action* &history){
    Order o;
    char b[Max_size];
    cout << "Ім'я клієнта: ";
    if (!readLine(b, sizeof(b)) || !validName(b, 15)) {
        return;
    }
    strcpy(o.client.name, b);

    cout << "Телефон (10 цифр): ";
    if (!readLine(b, sizeof(b)) || !validPhone(b)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return;
    }
    strcpy(o.client.phone, b);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if (!readLine(b, sizeof(b)) || !validDate(b, o.date)) {
        cout << "Помилка: некоректна дата.\n";
        return;
    }

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    int type = 0;
    if (!readLine(b, sizeof(b)) || !parseInt(b, type) || type < 1 || type > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";
        return;
    }
    o.type = (DeviceType)type;

    if (o.type == DeviceType::PHONE) {
        cout << "Останні 6 цифр IMEI: ";
        if (!readLine(b, sizeof(b)) || strlen(b) != 6) {
            cout << "Помилка: потрібно рівно 6 цифр.\n";
            return;
        }
        o.type = (DeviceType)type;

        for (int i = 0; i < 6; ++i){
            if (!isdigit((unsigned char)b[i])){
                cout << "Помилка: потрібно рівно 6 цифр.\n"; 
                return; 
            }
        }
        o.info.imei = 0;
        for (int i = 0; i < 6; ++i){
            o.info.imei = o.info.imei * 10 + b[i] - '0';
        } 
    } else if (o.type == DeviceType::LAPTOP) {
        cout << "Серійний номер: ";
        if (!readLine(b, sizeof(b))) return;
        int len = (int)strlen(b);
        if (len < 1 || len > 11) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр.\n";
            return;
        }
        for (int i = 0; i < len; ++i) {
            if (!(isdigit((unsigned char)b[i]) || (b[i] >= 'A' && b[i] <= 'Z'))) {
                cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр.\n";
                return;
            }
        }
        strcpy(o.info.serial, b);
    } else {
        cout << "Діагональ (19-100 дюймів): ";
        if (!readLine(b, sizeof(b)) || !parseInt(b, o.info.inches) || o.info.inches < 19 || o.info.inches > 100) {
            cout << "Помилка: діагональ має бути від 19 до 100.\n";
            return;
        }
    }


    cout << "Опис несправності: ";
    if (!readLine(b, sizeof(b)) || strlen(b) < 1 || strlen(b) > 80) {
        cout << "Помилка: опис має містити від 1 до 80 байтів.\n";
        return;
    }
    strcpy(o.problem, b);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if (!readLine(b, sizeof(b)) || !parseInt(b, o.priority) || o.priority < 1 || o.priority > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return;
    }

    cout << "Вартість (обернений польський запис): ";
    if (!readLine(b, sizeof(b)) || !evalRPN(b, o.price)) {
        return;
    }

    o.id = nextId++;
    o.status = Status::WAITING;
    o.master[0] = '\0';
    appendOrder(o, list);
    OrderNode *p = list.tail;
    enqueue(queue, p->order);
    pushAction(history, ActionType::ADD, o);
    cout << "Замовлення №" << o.id << " додано: вартість " << o.price
         << " грн, у черзі на ремонт: " << queueSize(queue) << ".\n";
}

void option2(const OrderList &list, QNode *queue){
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    cout << "| №   | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  | Вартість  |\n";
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    for(OrderNode* p = list.head; p; p = p->next){
        cout << p->order;
    }
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    cout << "Усього замовлень: " << list.size << ", у черзі на ремонт: " << queueSize(queue) << "\n";
}

void option3(QNode* &queue, Master* &nextMaster){
    Order *o;
    if(!queue){
        o = nullptr;
    }else{
        QNode *tmp = queue;
        o = queue->order;
        queue = queue->next;
        delete tmp;
    }

    if (!o){
        cout << "Черга на ремонт порожня.\n"; 
        return; 
    }
    o->status = Status::REPAIR;
    strcpy(o->master, nextMaster->name);
    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority
         << ") передано майстру " << nextMaster->name << ".\n";
    cout << "Несправність: " << o->problem << "\n";
    cout << "У черзі залишилось: " << queueSize(queue) << "\n";
    nextMaster = nextMaster->next;
}

void option4(OrderList &list, Master *masters) {
    char b[Max_size];
    int id = 0;
    cout << "Номер замовлення: ";
    if (!readLine(b, sizeof(b)) || !parseInt(b, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return;
    }
    OrderNode *p = findById(list, id);
    if (!p) { cout << "Замовлення №" << id << " не знайдено.\n"; return; }
    if (p->order.status == Status::WAITING) { cout << "Замовлення №" << id << " ще не передано майстру.\n"; return; }
    if (p->order.status == Status::DONE) { cout << "Замовлення №" << id << " уже завершено.\n"; return; }
    Master *m = masters;
    if (m) do {
        if (strcmp(m->name, p->order.master) == 0) break;
        m = m->next;
    } while (m != masters);
    if (!m) return;
    p->order.status = Status::DONE;
    ++m->count;
    m->revenue = m->revenue + p->order.price;
    cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name
         << ": виконано " << m->count << ", виручка " << m->revenue << " грн.\n";
}

void option5(OrderList &list, QNode *&queue, Action *&history) {
    char b[Max_size];
    int id = 0;
    cout << "Номер замовлення: ";
    if (!readLine(b, sizeof(b)) || !parseInt(b, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return;
    }
    OrderNode *p = findById(list, id);
    if (!p) { cout << "Замовлення №" << id << " не знайдено.\n"; return; }
    if (p->order.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n"; return;
    }
    Order copy;
    removeFromQueue(queue, id);
    removeById(list, id, &copy);
    pushAction(history, ActionType::REMOVE, copy);
    cout << "Замовлення №" << id << " видалено. У журналі: " << list.size
         << ", у черзі: " << queueSize(queue) << ".\n";
}

void option6(OrderList &list, QNode *&queue, Action *&history) {
    Action a;
    if (!popAction(history, a)) { cout << "Немає дій для скасування.\n"; return; }
    if (a.type == ActionType::ADD) {
        OrderNode *p = findById(list, a.order.id);
        if (!p || p->order.status != Status::WAITING) {
            cout << "Додавання замовлення №" << a.order.id
                 << " скасувати неможливо: його вже передано майстру.\n";
            return;
        }
        removeFromQueue(queue, a.order.id);
        removeById(list, a.order.id);
        cout << "Скасовано додавання замовлення №" << a.order.id << ".\n";
    } else {
        appendOrder(a.order, list);
        OrderNode *p = list.tail;
        enqueue(queue, p->order);
        cout << "Скасовано видалення замовлення №" << a.order.id
             << ": його повернуто в кінець журналу і в чергу.\n";
    }
}

void option7(const OrderList &list, Master *masters, Master *nextMaster) {
    if (!list.size) {
        cout << "Журнал порожній.\n";
    } else {
        Order **arr = new Order*[list.size];
        int i = 0;
        for (OrderNode *p = list.head; p; p = p->next) arr[i++] = &p->order;
        for (int a = 0; a < list.size - 1; ++a)
            for (int b = 0; b < list.size - a - 1; ++b) {
                bool swapIt = arr[b]->price < arr[b+1]->price;
                if (!(arr[b+1]->price < arr[b]->price) &&
                    !(arr[b]->price < arr[b+1]->price) &&
                    arr[b]->id > arr[b+1]->id) swapIt = 1;
                if (swapIt) { Order *t = arr[b]; arr[b] = arr[b+1]; arr[b+1] = t; }
            }
        cout << "Замовлення за вартістю:\n";
        for (int k = 0; k < list.size; ++k)
            cout << " №" << arr[k]->id << " " << arr[k]->price << " грн "
                 << statusName(arr[k]->status) << "\n";
        Money diff = arr[0]->price - arr[list.size - 1]->price;
        cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн\n";
        delete[] arr;
    }
    cout << "Виручка за завершеними ремонтами: " << revenue(list.head) << " грн\n";
    cout << "Майстри, починаючи з наступного в черзі:\n";
    if (masters && nextMaster) {
        Master *m = nextMaster;
        do {
            cout << " " << left << setw(12) << m->name << " виконано: "
                 << m->count << ", виручка: " << m->revenue << " грн\n";
            m = m->next;
        } while (m != nextMaster);
    }
}

void option8(OrderList &list) {
    if (!list.head) { cout << "Журнал порожній.\n"; return; }
    OrderNode *p = list.head;
    while (p) {
        OrderNode *tmp = p->next;
        p->next = p->prev;
        p->prev = tmp;
        p = tmp;
    }
    OrderNode *tmp = list.head;
    list.head = list.tail;
    list.tail = tmp;
    cout << "Журнал розвернуто: тепер першим іде замовлення №"
         << list.head->order.id << ", останнім №" << list.tail->order.id << ".\n";
}