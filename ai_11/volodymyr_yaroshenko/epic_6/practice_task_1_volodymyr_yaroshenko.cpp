/*  
Практичне завдання
Ярошенко Володимир 
11 група 
*/
#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;

enum class DeviceType { PHONE = 1, LAPTOP = 2, TV = 3};
enum class Status { WAITING, REPAIR, DONE };
enum class ActionType { ADD, REMOVE };
struct Money { int hrn; int kop; };
struct Date { int date, month, year; };
struct Client { char name[16]; char phone[11];};
union DeviceInfo { int imei; char serial[12]; int inches; };

struct Order {
int id;
Client client;
Date date;
DeviceType type;
DeviceInfo info;
char problem[81];
int priority;
Money cost;
Status status;
char masterName[24];
};
struct OrderNode {
    Order data;
    OrderNode* prev;
    OrderNode* next;
};
struct OrderList {
    OrderNode* head = nullptr;
    OrderNode* tail = nullptr;
    int size = 0;
};
struct QNode{ Order* order; QNode* next; };

struct Master{
    char name[24];
    int  repairs;
    Money revenue;
    Master* next;
};
struct Action{
    ActionType type;
    Order      order;  
    Action*    next;
};
struct SNode {
    int kop;
    SNode* next;
};
bool isDigit(char c) { return c >= '0' && c <= '9'; }
bool isLatin(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
void freeMasterList(Master*& first) {
    while (first != nullptr) {
        Master* temp = first;
        first = first->next;
        delete temp;
    }
}
void removeFromQueue(QNode*& head, Order* o) {
    QNode* prev = nullptr;
    for (QNode* p = head; p; prev = p, p = p->next) {
        if (p->order == o) {
            if (prev) prev->next = p->next;
            else head = p->next;
            delete p;
            return;
}
}
}
bool readMasters(Master*& first) {
int n;
cout << "Кількість майстрів: ";
cin >> n;
char line[256];
cin.getline(line, 256);
if (n <= 0 || n > 5) {
    cout << "Некоректна кількість майстрів.\n";
    return false;
}
cout << "Імена майстрів через пробіл: ";
cin.getline(line, 255);
if (cin.fail()) {
    cout << "Не вдалося прочитати імена.\n";
    return false;
}
int len = strlen(line);
line[len] = ' ';
line[len + 1] = '\0';                  
Master* last = nullptr;
int count = 0;
char word[24];
int w = 0;
for (int i = 0; line[i] != '\0'; i++) {
    char c = line[i];
    if (c != ' ') {
    if (w >= 23) {             
        cout << "Некоректне ім'я: задовге.\n";
        freeMasterList(first);
        return false;
        }
        word[w++] = c;
        continue;
    }
    if (w == 0) continue;            
    word[w] = '\0';
    
    bool ok = true;
    for (size_t j = 0; j < w; j++){
        char ch = word[j];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z'))) ok = false;
    }
    for (Master* p = first; p; p = p->next) 
        if (strcmp(p->name, word) == 0) ok = false;
    if (!ok) {
        cout << "Некоректне або повторюване ім'я \n";
        freeMasterList(first);
        return false;
    }
    
    Master* m = new Master;
    strcpy(m->name, word);
        m->repairs = 0;
        m->revenue = {0, 0};
        m->next = nullptr;
    
    if (!first) first = m;
        else last->next = m;
        last = m;
        count++;
        w = 0;
    }   
    if (count != n) {
        cout << "Очікувалось " << n << " імен\n";
        freeMasterList(first);
        return false;
    }
    last->next = first;  
    return true;
}
bool validDate(const char* s, Date& d) {
    if (strlen(s) != 10) return false;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) {
            if (s[i] != '.') return false;
        } else {
            if (s[i] < '0' || s[i] > '9') return false;
        }
    }
    int day = (s[0] - '0') * 10 + (s[1] - '0');
    int month = (s[3] - '0') * 10 + (s[4] - '0');
    int year  = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
    if(year < 2000 || year > 2099) return false;
    if(month < 1 || month > 12) return false;
    int maxDay = 0;
    if(month == 2) {
        if(year % 4 == 0) maxDay = 29;
        else maxDay = 28;
    }
    else if (month == 4 || month == 6 || month == 9 || month == 11) {
        maxDay = 30;
    }
    else {
        maxDay = 31;
    }
    if (day < 1 || day > maxDay) return false;
    d.date = day;     
    d.month = month;
    d.year = year;
    return true;
}
bool toInt(const char* s, int& r) {
    int len = strlen(s);
    if (len == 0 || len > 9) return false;
    r = 0;
    for (int i = 0; i < len; i++) {
        if (s[i] < '0' || s[i] > '9') return false;
        r = r * 10 + (s[i] - '0');
    }
    return true;
}
void trimEnd(char* s) {
    int L = strlen(s);
    while (L > 0 && (s[L - 1] == '\r' || s[L - 1] == ' ')) s[--L] = '\0';
}


bool evalRPN(const char *expr, Money &res) {
    const int LIMIT = 10000000;
    SNode* top = nullptr;
    int count = 0;
    bool ok = true;
    int i = 0;
    while (ok && expr[i] != '\0') {
        if (expr[i] == ' ') {
            i++;
            continue;
        }
        char c = expr[i];
        bool isOp = (c == '+' || c == '-' || c == '*') && (expr[i + 1] == ' ' || expr[i + 1] == '\0');
        if (isOp) {
            i++;
            if (count < 2) {
                cout << "Помилка у виразі: для операції «"  << c << "» бракує чисел.\n";
                ok = false;
                break;
            }
            SNode* t = top;
            int b = t->kop;
            top = top->next;
            delete t;
            int a = top->kop;
            int r = 0;
            if (c == '+') {
                r = a + b;
                if (r> LIMIT) {
                    cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                    ok = false;
                }
            } else if (c == '-') {
                r = a - b;
                if (r < 0) {
                    cout << "Помилка у виразі: проміжний результат від'ємний.\n";
                    ok = false;
                }
            } else {
                if (b % 100 != 0 || b < 100 || b > 10000) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                    ok = false;
                } else {
                    r = a * (b / 100);
                    if (r > LIMIT) {
                        cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                        ok = false;
            }
            }
            }
            if (!ok) break;
            top->kop = r;
            count--;
        } else {
            int hrn = 0, kop = 0, d = 0, f = 0;
            while (expr[i] >= '0' && expr[i] <= '9' && d < 7) {
                hrn = hrn * 10 + (expr[i] - '0');
                i++;
                d++;
            }
            bool krapka = false;
            if (d >= 1 && expr[i] == '.') {
                krapka = true;
                i++;
                while (expr[i] >= '0' && expr[i] <= '9' && f < 3) {
                    kop = kop * 10 + (expr[i] - '0');
                    i++;
                    f++;
                }
                if (f == 1) kop *= 10;
            }
            bool endOk = (expr[i] == ' ' || expr[i] == '\0');
            if (d < 1 || d > 6 ||
                (krapka && (f < 1 || f > 2)) || !endOk) {
                cout << "Помилка у виразі: некоректне число або невідома операція.\n";
                ok = false;
                break;
            }
            int total = hrn * 100 + kop;
            if (total > LIMIT) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                ok = false;
                break;
            }
            top = new SNode{total, top};
            count++;
    }
    }
    if (ok && count != 1) {
        cout << "Помилка у виразі: у стеку залишилось чисел: "
             << count << ", а має бути одне.\n";
        ok = false;
    }
    if (ok && top->kop == 0) {
        cout << "Помилка у виразі: вартість не може дорівнювати 0.00 грн.\n";
        ok = false;
    }
    if (ok) {
        res = {top->kop / 100, top->kop % 100};
    }
    while (top) {
        SNode* t = top;
        top = top->next;
        delete t;
    }
    return ok;
}

OrderNode* pushBack(OrderList& list, const Order& o) {
    OrderNode* n = new OrderNode{o, list.tail, nullptr};
    if (list.tail) list.tail->next = n;
    else list.head = n;
    list.tail = n;
    list.size++;
    return n;
}
int queueSize(QNode* head) {
    int c = 0;
    for (QNode* p = head; p; p = p->next) c++;
    return c;
}
void enqueue(QNode*& head, Order* o) {
    QNode* n = new QNode{o, nullptr};
    if (!head || o->priority > head->order->priority) {
        n->next = head;
        head = n;
        return;
    }
    QNode* p = head;
    while (p->next && p->next->order->priority >= o->priority)
        p = p->next;
    n->next = p->next;
    p->next = n;
}
void pushAction(Action*& top, ActionType type, const Order& o) {
    top = new Action{type, o, top};
}
ostream& operator<<(ostream& os, const Money& m) {
    os << m.hrn << ".";
    os << setfill('0') << setw(2) << m.kop << setfill(' ');
    return os << " грн";
}
OrderList journal;
QNode* queueHead = nullptr;
Action* actions = nullptr;
int nextId = 101;
bool case1(OrderList& journal, QNode*& queueHead, Action*& actions, int& nextId) {
    cout << "Ваш вибір 1:\n";
    char s[256];
    int x;
    Order o;
    char name[256];
    cin.clear();
    cin.getline(s, 256);
    cout << "Ім'я клієнта: ";
        cin.getline(name, 256);
        trimEnd(name);
        if (strlen(name) == 0 || strlen(name) > 15) {
        cout << "Ім'я має містити від 1 до 15 символів.\n";
        return false;
    }
        for(int i =0; i < strlen(name); i++) {
        char c = name[i];
        if(!isLatin(c)) {
            cout << "Ім'я має містити лише латинські літери.\n";
            return false;
        }
    }
        strcpy(o.client.name, name);
    cout << "Телефон (10 цифр): ";
        cin.getline(s, 256);
        trimEnd(s);
        if(strlen(s) != 10) {
        cout << "Телефон має містити 10 цифр.\n";
        return false;
    }
        else if(s[0] != '0') { 
        cout << "Номер телефону має починатися з 0";
        return false;
    }
        for(int i =0; i< strlen(s); i++) {
        if(s[i] < '0' || s[i] > '9') {
            cout << "Телефон має містити тільки цифри\n";
            return false;
        }
    }
        strcpy(o.client.phone, s);
    cout << "Дата прийому (ДД.ММ.РРРР): ";
        cin.getline(s, 256);
        trimEnd(s);
        if(!validDate(s, o.date)) {
        cout << "Введіть реальну дату\n";
        return false;
    }
    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор):";
        cin.getline(s, 256);
        trimEnd(s);
        if(cin.fail() || !toInt(s, x) || x < 1 || x >3) {
        cout << "Помилка некоректний тип пристрою\n";
        return false;
    }
        o.type = (DeviceType)x;
    switch (o.type) {
    case DeviceType::PHONE:
        cout << "Останні 6 цифр IMEI: ";
        cin.getline(s, 256);
        trimEnd(s);
        if (cin.fail() || strlen(s) != 6 || !toInt(s, o.info.imei)) {
        cout << "IMEI має містити рівно 6 цифр\n";
        return false;
    }   
        break;
    case DeviceType::LAPTOP: {
        cout << "Введіть серійний номер ноутбука: ";
        cin.getline(s, 256);
        trimEnd(s);
        int len = strlen(s);
        if (cin.fail() || len < 1 || len > 11) {
        cout << "Серійний номер має містити від 1 до 11 символів\n";
        return false;
    }
        for (int i = 0; i < len; i++) {
        if (!isLatin(s[i]) && !isDigit(s[i])) {
        cout << "Серійний номер: лише латинські літери й цифри\n";
        return false;
    }
    } 
        strcpy(o.info.serial, s);
        break;
    }
    case DeviceType::TV: 
        cout << "Введіть діагональ екрану: ";
        cin.getline(s, 256);
        trimEnd(s);
        if(cin.fail() || !toInt(s, o.info.inches) || o.info.inches < 1 || o.info.inches > 130) {
        cout << "Діагональ екрану має містити тільки цифри, від 1 до 130\n";
        return false;
    }
        break;   
}
    cout << "Опис несравності: ";
        cin.getline(s, 256);
        trimEnd(s);
        int len = strlen(s);
        if(cin.fail() || len < 1 || len > 80) {
        cout << "Опис має містити від 1 до 80 байтів (до 40 кириличних літер)\n";
        return false;
        }
        for (int i = 0; i < len; i++) {
        if (s[i] >= '0' && s[i] <= '9') {
        cout << "Опис не повинен містити цифр\n";
        return false;
    }
    }
        strcpy(o.problem, s);
    cout << "Пріорітет (1 звичайний, 2 підвищений, 3 терміновий): ";
        cin.getline(s, 256);
        trimEnd(s);
        if(cin.fail() || !toInt(s, o.priority) || o.priority < 1 || o.priority > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return false;
    }
    cout << "Вартість (обернений польський запис): ";
    cin.getline(s, 256);
    trimEnd(s);
    if(cin.fail() || !evalRPN(s, o.cost)) {
        return false;
    };
    o.id = nextId++;
    o.status = Status::WAITING;
    o.masterName[0] = '\0';
    OrderNode* node = pushBack(journal, o);
    enqueue(queueHead, &node->data);
    pushAction(actions, ActionType::ADD, node->data);
     cout << "Замовлення №" << node->data.id << " додано: вартість " << node->data.cost << ", у черзі на ремонт: " << queueSize(queueHead) << ".\n";
    return true;
}

const char* statusName(Status s) {
    switch (s) {
        case Status::WAITING:return "WAITING";
        case Status::REPAIR:return "REPAIR";
        default:return "DONE";
    }
}
const char* typeName(DeviceType t) {
    switch (t) {
        case DeviceType::PHONE:return "PHONE";
        case DeviceType::LAPTOP:return "LAPTOP";
        default:return "TV";
    }
}
ostream &operator<<(ostream &os, const Order &o) {
    char details[32], cost[16], date[16], row[200];
    if (o.type == DeviceType::PHONE)
        sprintf(details, "IMEI %6d", o.info.imei);  
    else if (o.type == DeviceType::LAPTOP)
        sprintf(details, "SN %s", o.info.serial);
    else
        sprintf(details, "%d inch", o.info.inches);

    sprintf(cost, "%d.%02d", o.cost.hrn, o.cost.kop);
    sprintf(date, "%02d.%02d.%04d", o.date.date, o.date.month, o.date.year);

    sprintf(row, "| %3d | %-15s | %-10s | %-10s | %-6s | %-14s | %2d | %-7s | %9s |",
            o.id, o.client.name, o.client.phone, date, typeName(o.type),
            details, o.priority, statusName(o.status), cost);
    return os << row;
}
void case2(const OrderList& journal, QNode* queueHead) {
    cout << "Ваш вибір 2:\n";
    if (journal.size == 0) {
        cout << "Журнал порожній.\n";
        return;
    }
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n";
    for (OrderNode* p = journal.head; p; p = p->next) cout << p->data << "\n";
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    cout << "Усього замовлень: " << journal.size << " , у черзі на ремонт: " <<  queueSize(queueHead) << "\n";
}

void case3(QNode*& queueHead, Master*& nextMaster) {
    cout << "Ваш вибір 3:\n";
    if (!queueHead) {
        cout << "Черга порожня.\n";
        return;
    }
    QNode* q = queueHead;              
    Order* o = q->order;
    queueHead = q->next;              
    delete q;
    o->status = Status::REPAIR;
    strcpy(o->masterName, nextMaster->name);
    Master* given = nextMaster;
    nextMaster = nextMaster->next;
    cout << "Замовлення №" << o->id << "(пріоритет " << o->priority << ") передано майстру " << given->name << "\nНесправність: " << o->problem
         << "\nУ черзі залишилось: " << queueSize(queueHead) << "\n";
}
int toKop(const Money& m) { return m.hrn * 100 + m.kop;}
Money fromKop(int total) { return { total / 100, total % 100 };}
Money operator+(const Money& a, const Money& b) { return fromKop(toKop(a) + toKop(b));}
Money operator-(const Money& a, const Money& b) { return fromKop(toKop(a) - toKop(b));}
Money operator*(const Money& a, int b) { return fromKop(toKop(a) * b);}
bool operator<(const Money& a, const Money& b) {return toKop(a) < toKop(b);}
OrderNode *findById(const OrderList &list, int id) {
   for (OrderNode* p = list.head; p; p = p->next)
        if (p->data.id == id) return p;
    return nullptr;
}
Master* findMaster(Master* first, const char* name) {
    if (!first) return nullptr;
    Master* p = first;
    do {
        if (strcmp(p->name, name) == 0) return p;
        p = p->next;
    } while (p != first);
    return nullptr;
}

void case4(const OrderList& journal, Master* masters) {
    cout << "Ваш вибір 4:\n";
    char s[256];
    int id;
    cin.getline(s, 256);                 
    cout << "Номер замовлення: ";
    cin.getline(s, 256);
    trimEnd(s);
    if (!toInt(s, id)) {
        cout << "Помилка: номер замовлення має бути числом.\n";
        return;
    }
    OrderNode* node = findById(journal, id);
    if (!node) {
        cout << "Помилка: замовлення №" << id << " не знайдено.\n";
        return;
    }
    Order& o = node->data;
    if (o.status == Status::WAITING) {
        cout << "Помилка: замовлення №" << id << " ще не передано майстру.\n";
        return;
    }
    if (o.status == Status::DONE) {
        cout << "Помилка: замовлення №" << id << " вже завершено.\n";
        return;
    }
    o.status = Status::DONE;
    Master* m = findMaster(masters, o.masterName);
    if (m) {
        m->repairs++;
        m->revenue = m->revenue + o.cost;  
    }
    cout << "Замовлення №" << o.id << " завершено. Майстер " << o.masterName
         << ": виконано " << m->repairs  << ", виручка "<< o.cost << ".\n";
}

void case5(OrderList& journal, QNode*& queueHead, Action*& actions) {
    cout << "Ваш вибір 5:\n";
    char s[256];
    int id;
    cin.getline(s, 256);                 
    cout << "Номер замовлення: ";
    cin.getline(s, 256);
    trimEnd(s);
    if (!toInt(s, id)) {
        cout << "Помилка: номер замовлення має бути числом.\n";
        return;
    }
     OrderNode* node = findById(journal, id);
     if(!node) {
         cout << "Помилка: замовлення №" << id << " не знайдено.\n";
        return;
     }
     if (node->data.status != Status::WAITING) {
        cout << "Помилка: видалити можна лише замовлення яке очікує в черзі.\n";
        return;
    }
    removeFromQueue(queueHead, &node->data);
    pushAction(actions, ActionType::REMOVE, node->data);
    if (node->prev) node->prev->next = node->next;
    else journal.head = node->next;          
    if (node->next) node->next->prev = node->prev;
    else journal.tail = node->prev;
    journal.size--;
    delete node;
     cout << "Замовлення №" << id << " видалено. У журналі: " << journal.size << ", у черзі: " 
     << queueSize(queueHead) << ".\n";
}
void case6(OrderList& journal, QNode*& queueHead, Action*& actions) {
    cout << "Ваш вибір 6:\n";
    if (!actions) {
        cout << "Немає дій для скасування.\n";
        return;
    }
    Action* a = actions;
    actions = a->next;
    if (a->type == ActionType::ADD) {
        OrderNode* node = findById(journal, a->order.id);
        if (!node) {
            cout << "Замовлення №" << a->order.id << " уже відсутнє в журналі.\n";
        }
        else if (node->data.status != Status::WAITING) {
            cout << "Не можна скасувати додавання замовлення №" << a->order.id << ": воно вже передане майстру.\n";
        }
        else {
        removeFromQueue(queueHead, &node->data);    
        if (node->prev) node->prev->next = node->next;  
        else journal.head = node->next;
        if (node->next) node->next->prev = node->prev;
        else journal.tail = node->prev;
        journal.size--;
        delete node;
        cout << "Скасовано додавання замовлення №" << a->order.id << "У журналі: "<< 
        journal.size << ", у черзі: " << queueSize(queueHead) << ".\n";}
}       else{
    OrderNode* node = pushBack(journal, a->order);   
        enqueue(queueHead, &node->data);                
        cout << "Скасовано видалення замовлення №" << a->order.id << ": його повернуто в кінець журналу і в чергу.\n";
}
        delete a;
}
bool isSwap(const Order* a, const Order* b) {
    int ka = toKop(a->cost), kb = toKop(b->cost);
    if (ka != kb) return ka < kb;
    return a->id > b->id;
}
Money revenue(const OrderNode* p) {
    if (!p) return {0, 0};
    Money rest = revenue(p->next);
    if (p->data.status == Status::DONE) return p->data.cost + rest;
    return rest;
}
void case7(const OrderList& journal, Master* nextMaster) {
    cout << "Ваш вибір 7:\n";
    char tmp[256];
    cin.getline(tmp, 256);
    if (journal.size == 0) {
        cout << "Журнал порожній.\n";
        return;
    }
    int n = journal.size;
    Order** arr = new Order*[n];
    int k = 0;
    for(OrderNode* p = journal.head; p; p=p->next)  arr[k++] = &p->data;
    for (int i = 0; i < n - 1; i++) {
    bool swapped = false;
    for (int j =0; j < n -1-i;j++) {
        if (isSwap(arr[j], arr[j + 1])) {
            Order* t = arr[j];
            arr[j] = arr[j + 1];
            arr[j + 1] = t;
            swapped = true;
}
}
        if (!swapped) break;
    }
    cout << "Замовлення за вартістю:\n";
    for (int i = 0; i < n; i++) {
        char cost[16], line[100];
        sprintf(cost, "%d.%02d", arr[i]->cost.hrn, arr[i]->cost.kop);
        sprintf(line, "  №%-4d %10s грн  %s", arr[i]->id, cost, statusName(arr[i]->status));
        cout << line << "\n";
    }
    cout << "Різниця між найдорожчим і найдешевшим: " << (arr[0]->cost - arr[n - 1]->cost) << "\n";
    delete[] arr;
    cout << "Виручка за завершеними ремонтами: " << revenue(journal.head) << "\n";
    cout << "Майстри, починаючи з наступного в черзі:\n";
    Master* m = nextMaster;
    do {
        char line[100];
        sprintf(line, "  %-12s виконано: %d, виручка: ", m->name, m->repairs);
        cout << line << m->revenue << "\n";
        m = m->next;
    } while (m != nextMaster);
}
void case8(OrderList& journal) {
    cout << "Ваш вибір 8:\n";
    char tmp[256];
    cin.getline(tmp, 256);              
    if (journal.size == 0) {
        cout << "Журнал порожній.\n";
        return;
    }
    OrderNode* p = journal.head;
    while (p) {
        OrderNode* nextNode = p->next; 
        p->next = p->prev;
        p->prev = nextNode;
        p = nextNode;               
    }
    OrderNode* t = journal.head;
    journal.head = journal.tail;
    journal.tail = t;
    cout << "Журнал розвернуто. Перше замовлення: №" << journal.head->data.id << ", останнє: №" << journal.tail->data.id << ".\n";
}
void freeJournal(OrderList& journal) {
    OrderNode* p = journal.head;
    while (p) {
        OrderNode* nextNode = p->next;  
        delete p;
        p = nextNode;
    }
    journal.head = nullptr;
    journal.tail = nullptr;
    journal.size = 0;
}

void freeQueue(QNode*& queueHead) {
    while (queueHead) {
        QNode* t = queueHead;
        queueHead = queueHead->next;
        delete t;                        
    }
}

void freeActions(Action*& actions) {
    while (actions) {
        Action* t = actions;
        actions = actions->next;
        delete t;
    }
}

void freeMasters(Master*& masters) {
    if (!masters) return;
    Master* p = masters->next;
    while (p != masters) {
        Master* t = p;
        p = p->next;
        delete t;
    }
    delete masters;                     
    masters = nullptr;
}

int main() {
Master* masters = nullptr;
if (!readMasters(masters)) return 1;
int choise =0;
OrderList journal;
QNode* queueHead = nullptr;
Action* actions = nullptr;
Master* nextMaster = masters;
int nextId = 101;
do { menu:
cout << "1)" << "Додати замовлення\n";
cout << "2)" << "Журнал замовлень\n";
cout << "3)" << "Видати замовлення майстру\n";
cout << "4)" << "Завершити ремонт\n";
cout << "5)" << "Видалити замовлення\n";
cout << "6)" << "Скасувати останню дію\n";
cout << "7)" << "Звіт\n";
cout << "8)" << "Розвернути журнал\n";
cout << "0)" << "Вийти\n";
if(!(cin >> choise)) {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "Введіть коректний пункт меню!\n";
    goto menu;
}
if(choise < 0 || choise > 8){
    cout << "Введіть коректний пункт меню!\n";
    goto menu;
}
switch(choise) {
    case 1: case1(journal, queueHead, actions, nextId);
    break;
    case 2: case2(journal, queueHead);
    break; 
    case 3: case3(queueHead, nextMaster);
    break;
    case 4: case4(journal, masters);
    break;
    case 5: case5(journal, queueHead, actions);
    break;
    case 6: case6(journal, queueHead, actions);
    break;
    case 7: case7(journal, nextMaster);
    break;
    case 8: case8(journal);
    break;
    case 0: cout << "Ваш вибір вийти\n";
    break;
} 
}
while(choise != 0);
freeJournal(journal);
freeQueue(queueHead);
freeActions(actions);
freeMasters(masters);
return 0;
}
