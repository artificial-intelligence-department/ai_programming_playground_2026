#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;

const int MAX_LINE = 1024;              // розмір буфера для рядка вводу
const long long MAX_KOP = 10000000;     //у копійках

enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionKind { ADD, REMOVE };

struct Money {
    int hrn;
    int kop;
};

struct Date {
    int day;
    int month;
    int year;
};

struct Client {
    char name[16];
    char phone[11];
};

union DeviceInfo {
    int imei;           
    char serial[12];    
    int inches;       
};

struct Order {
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

// журнал
struct OrderNode {
    Order order;
    OrderNode *prev;
    OrderNode *next;
};

struct OrderList {
    OrderNode *head;
    OrderNode *tail;
    int size;
};

//черга
struct QNode {
    Order *order;
    QNode *next;
};

struct PQueue {
    QNode *head;
    int size;
};

// майстри
struct Master {
    char name[24];
    int done;
    Money revenue;
    Master *next;
};

// історія дій: стек
struct Action {
    ActionKind kind;
    Order order;
    Action *next;
};

// стек чисел для обчислення виразу
struct NumNode {
    Money value;
    NumNode *next;
};

struct Service {
    OrderList log;
    PQueue queue;
    Master *nextMaster;     // майстер, який отримає наступне замовлення
    int masterCount;
    Action *history;
    int nextId;
};

//money
long long toKop(const Money &m) {
    return (long long)m.hrn * 100 + m.kop;
}

Money makeMoney(long long totalKop) {
    Money m;
    m.hrn = (int)(totalKop / 100);
    m.kop = (int)(totalKop % 100);
    return m;
}

Money operator+(const Money &a, const Money &b) {
    return makeMoney(toKop(a) + toKop(b));
}

// лише якщо a >= b 
Money operator-(const Money &a, const Money &b) {
    return makeMoney(toKop(a) - toKop(b));
}

Money operator*(const Money &a, int count) {
    return makeMoney(toKop(a) * count);
}

bool operator<(const Money &a, const Money &b) {
    return toKop(a) < toKop(b);
}

ostream &operator<<(ostream &os, const Money &m) {
    os << m.hrn << ".";
    if (m.kop < 10) {
        os << "0";
    }
    os << m.kop;
    return os;
}
//  назви, ввід, перевірки
const char *deviceName(DeviceType t) {
    switch (t) {
        case DeviceType::PHONE:  return "PHONE";
        case DeviceType::LAPTOP: return "LAPTOP";
        case DeviceType::TV:     return "TV";
    }
    return "?";
}

const char *statusName(Status s) {
    switch (s) {
        case Status::WAITING: return "WAITING";
        case Status::REPAIR:  return "REPAIR";
        case Status::DONE:    return "DONE";
    }
    return "?";
}

bool readLine(char *buf, int size) {
    cin.getline(buf, size);
    if (cin.fail()) {
        if (cin.eof()) {
            buf[0] = '\0';
            return false;
        }
        // рядок задовгий
        cin.clear();
        char c;
        while (cin.get(c) && c != '\n') {
        }
    }
    int len = (int)strlen(buf);
    if (len > 0 && buf[len - 1] == '\r') {
        buf[len - 1] = '\0';
    }
    return true;
}

bool parseInt(const char *s, int &value) {
    int i = 0;
    bool negative = false;
    if (s[0] == '-') {
        negative = true;
        i = 1;
    }
    int digits = 0;
    long long result = 0;
    while (s[i] != '\0') {
        if (!isdigit((unsigned char)s[i])) {
            return false;
        }
        result = result * 10 + (s[i] - '0');
        digits++;
        i++;
    }
    if (digits < 1 || digits > 9) {
        return false;
    }
    if (negative) {
        result = -result;
    }
    value = (int)result;
    return true;
}

bool isLatinLetter(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

// cлово довжиною від minLen до maxLen
bool isLatinWord(const char *s, int minLen, int maxLen) {
    int len = (int)strlen(s);
    if (len < minLen || len > maxLen) {
        return false;
    }
    for (int i = 0; i < len; i++) {
        if (!isLatinLetter(s[i])) {
            return false;
        }
    }
    return true;
}

bool isLeapYear(int year) {
    if (year % 400 == 0) {
        return true;
    }
    if (year % 100 == 0) {
        return false;
    }
    return year % 4 == 0;
}

int daysInMonth(int month, int year) {
    if (month == 2) {
        if (isLeapYear(year)) {
            return 29;
        }
        return 28;
    }
    if (month == 4 || month == 6 || month == 9 || month == 11) {
        return 30;
    }
    return 31;
}

// 0 - дата коректна, 1 - помилка формату, 2 - такої дати не існує
int checkDate(const char *s, Date &d) {
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.') {
        return 1;
    }
    for (int i = 0; i < 10; i++) {
        if (i != 2 && i != 5 && !isdigit((unsigned char)s[i])) {
            return 1;
        }
    }
    d.day = (s[0] - '0') * 10 + (s[1] - '0');
    d.month = (s[3] - '0') * 10 + (s[4] - '0');
    d.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
    if (d.year < 2000 || d.year > 2099) {
        return 2;
    }
    if (d.month < 1 || d.month > 12) {
        return 2;
    }
    if (d.day < 1 || d.day > daysInMonth(d.month, d.year)) {
        return 2;
    }
    return 0;
}

bool isPhone(const char *s) {
    if (strlen(s) != 10 || s[0] != '0') {
        return false;
    }
    for (int i = 0; i < 10; i++) {
        if (!isdigit((unsigned char)s[i])) {
            return false;
        }
    }
    return true;
}

bool isSerial(const char *s) {
    int len = (int)strlen(s);
    if (len < 1 || len > 11) {
        return false;
    }
    for (int i = 0; i < len; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!isdigit(c) && !(c >= 'A' && c <= 'Z')) {
            return false;
        }
    }
    return true;
}
// order
ostream &operator<<(ostream &os, const Order &o) {
    char dateText[16];
    char priceText[32];
    char details[32];

    snprintf(dateText, sizeof(dateText), "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);
    snprintf(priceText, sizeof(priceText), "%d.%02d", o.price.hrn, o.price.kop);

    if (o.type == DeviceType::PHONE) {
        snprintf(details, sizeof(details), "IMEI %06d", o.info.imei);
    } else if (o.type == DeviceType::LAPTOP) {
        snprintf(details, sizeof(details), "SN %s", o.info.serial);
    } else {
        snprintf(details, sizeof(details), "%d inch", o.info.inches);
    }

    os << left;
    os << "| " << setw(3) << o.id
       << " | " << setw(15) << o.client.name
       << " | " << setw(10) << o.client.phone
       << " | " << setw(10) << dateText
       << " | " << setw(6) << deviceName(o.type)
       << " | " << setw(14) << details
       << " | " << setw(2) << o.priority
       << " | " << setw(7) << statusName(o.status)
       << " | " << right << setw(9) << priceText << " |";
    os << left;
    return os;
}

//  журнал
void initList(OrderList &list) {
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

OrderNode *appendOrder(OrderList &list, const Order &o) {
    OrderNode *n = new OrderNode;
    n->order = o;
    n->prev = list.tail;
    n->next = nullptr;
    if (list.tail != nullptr) {
        list.tail->next = n;
    } else {
        list.head = n;
    }
    list.tail = n;
    list.size++;
    return n;
}

OrderNode *findById(const OrderList &list, int id) {
    for (OrderNode *p = list.head; p != nullptr; p = p->next) {
        if (p->order.id == id) {
            return p;
        }
    }
    return nullptr;
}

// видалення вузла
void removeNode(OrderList &list, OrderNode *node) {
    if (node->prev != nullptr) {
        node->prev->next = node->next;
    } else {
        list.head = node->next;
    }
    if (node->next != nullptr) {
        node->next->prev = node->prev;
    } else {
        list.tail = node->prev;
    }
    delete node;
    list.size--;
}

// розворот на місці
void reverseList(OrderList &list) {
    OrderNode *p = list.head;
    while (p != nullptr) {
        OrderNode *following = p->next;
        p->next = p->prev;
        p->prev = following;
        p = following;
    }
    OrderNode *tmp = list.head;
    list.head = list.tail;
    list.tail = tmp;
}

void destroyList(OrderList &list) {
    while (list.head != nullptr) {
        OrderNode *t = list.head;
        list.head = list.head->next;
        delete t;
    }
    list.tail = nullptr;
    list.size = 0;
}

// рекурсивна виручка
Money revenue(const OrderNode *p) {
    if (p == nullptr) {
        Money zero;
        zero.hrn = 0;
        zero.kop = 0;
        return zero;
    }
    Money rest = revenue(p->next);
    if (p->order.status == Status::DONE) {
        return rest + p->order.price;
    }
    return rest;
}

// пріоритетна черга
void initQueue(PQueue &q) {
    q.head = nullptr;
    q.size = 0;
}

// новий елемент ставимо після всіх з пріоритетом, не меншим за його
void queuePush(PQueue &q, Order *o) {
    QNode *n = new QNode;
    n->order = o;
    n->next = nullptr;

    if (q.head == nullptr || o->priority > q.head->order->priority) {
        n->next = q.head;
        q.head = n;
    } else {
        QNode *p = q.head;
        while (p->next != nullptr && p->next->order->priority >= o->priority) {
            p = p->next;
        }
        n->next = p->next;
        p->next = n;
    }
    q.size++;
}

Order *queuePop(PQueue &q) {
    if (q.head == nullptr) {
        return nullptr;
    }
    QNode *t = q.head;
    Order *o = t->order;
    q.head = t->next;
    delete t;
    q.size--;
    return o;
}

bool queueRemove(PQueue &q, const Order *o) {
    QNode *prev = nullptr;
    QNode *p = q.head;
    while (p != nullptr && p->order != o) {
        prev = p;
        p = p->next;
    }
    if (p == nullptr) {
        return false;
    }
    if (prev == nullptr) {
        q.head = p->next;
    } else {
        prev->next = p->next;
    }
    delete p;
    q.size--;
    return true;
}

void destroyQueue(PQueue &q) {
    while (q.head != nullptr) {
        queuePop(q);
    }
}
//  Стек дій

void pushAction(Action *&top, ActionKind kind, const Order &o) {
    Action *a = new Action;
    a->kind = kind;
    a->order = o;
    a->next = top;
    top = a;
}

bool popAction(Action *&top, Action &out) {
    if (top == nullptr) {
        return false;
    }
    Action *t = top;
    out = *t;
    top = t->next;
    delete t;
    return true;
}

void destroyActions(Action *&top) {
    Action dummy;
    while (popAction(top, dummy)) {
    }
}
//  майстри(кільцевий)
Master *findMaster(Master *start, const char *name) {
    Master *p = start;
    do {
        if (strcmp(p->name, name) == 0) {
            return p;
        }
        p = p->next;
    } while (p != start);
    return nullptr;
}

void destroyMasters(Service &s) {
    Master *p = s.nextMaster;
    for (int i = 0; i < s.masterCount; i++) {
        Master *following = p->next;
        delete p;
        p = following;
    }
    s.nextMaster = nullptr;
    s.masterCount = 0;
}

//  Стек чисел (польськомий запис)
void pushNum(NumNode *&top, const Money &v) {
    NumNode *n = new NumNode;
    n->value = v;
    n->next = top;
    top = n;
}

Money popNum(NumNode *&top) {
    NumNode *t = top;
    Money v = t->value;
    top = t->next;
    delete t;
    return v;
}

void clearNums(NumNode *&top) {
    while (top != nullptr) {
        popNum(top);
    }
}

bool parseMoney(const char *s, Money &m) {
    int i = 0;
    long long hrn = 0;
    int intDigits = 0;
    while (isdigit((unsigned char)s[i])) {
        hrn = hrn * 10 + (s[i] - '0');
        intDigits++;
        i++;
    }
    if (intDigits < 1 || intDigits > 6) {
        return false;
    }
    int kop = 0;
    if (s[i] == '.') {
        i++;
        int fracDigits = 0;
        while (isdigit((unsigned char)s[i])) {
            kop = kop * 10 + (s[i] - '0');
            fracDigits++;
            i++;
        }
        if (fracDigits < 1 || fracDigits > 2) {
            return false;
        }
        if (fracDigits == 1) {
            kop = kop * 10;   
        }
    }
    if (s[i] != '\0') {
        return false;
    }
    m.hrn = (int)hrn;
    m.kop = kop;
    return true;
}

//помилка виразу і звільняє стек
bool rpnError(NumNode *&top, const char *text) {
    cout << "Помилка у виразі: " << text << endl;
    clearNums(top);
    return false;
}

bool evalRPN(const char *expr, Money &res) {
    NumNode *top = nullptr;
    int depth = 0; // скільки чисел зараз у стеку
    int tokens = 0;
    char msg[200];
    int i = 0;

    while (true) {
        while (expr[i] == ' ') {
            i++;
        }
        if (expr[i] == '\0') {
            break;
        }
        int start = i;
        while (expr[i] != ' ' && expr[i] != '\0') {
            i++;
        }
        int len = i - start;
        char tok[64];
        int copyLen = len;
        if (copyLen > 63) {
            copyLen = 63;
        }
        memcpy(tok, expr + start, copyLen);
        tok[copyLen] = '\0';
        tokens++;

        bool isOperation = (len == 1) && (tok[0] == '+' || tok[0] == '-' || tok[0] == '*');

        if (isOperation) {
            if (depth < 2) {
                snprintf(msg, sizeof(msg), "для операції «%c» бракує чисел.", tok[0]);
                return rpnError(top, msg);
            }
            Money b = popNum(top);// правий операнд знімаємо першим
            Money a = popNum(top);
            depth = depth - 2;
            Money r;

            if (tok[0] == '+') {
                r = a + b;
            } else if (tok[0] == '-') {
                if (a < b) {
                    return rpnError(top, "проміжний результат від'ємний.");
                }
                r = a - b;
            } else {
                if (b.kop != 0 || b.hrn < 1 || b.hrn > 100) {
                    return rpnError(top, "множник має бути цілим числом від 1 до 100.");
                }
                r = a * b.hrn;
            }

            // межу перевіряємо після кожного кроку
            if (toKop(r) > MAX_KOP) {
                return rpnError(top, "сума перевищує 100000.00 грн.");
            }
            pushNum(top, r);
            depth++;
        } else {
            Money v;
            if (!parseMoney(tok, v)) {
                snprintf(msg, sizeof(msg), "«%s» не є числом або операцією.", tok);
                return rpnError(top, msg);
            }
            if (toKop(v) > MAX_KOP) {
                return rpnError(top, "сума перевищує 100000.00 грн.");
            }
            pushNum(top, v);
            depth++;
        }
    }

    if (tokens == 0) {
        return rpnError(top, "порожній вираз.");
    }
    if (depth != 1) {
        snprintf(msg, sizeof(msg), "у стеку залишилось чисел: %d, а має бути одне.", depth);
        return rpnError(top, msg);
    }
    Money result = popNum(top);
    if (toKop(result) == 0) {
        return rpnError(top, "вартість не може бути нульовою.");
    }
    res = result;
    return true;
}

// початкове введення майстрів
bool readMasters(Service &s) {
    char line[MAX_LINE];
    int n = 0;

    cout << "Кількість майстрів (від 1 до 5): ";
    if (!readLine(line, MAX_LINE)) {
        return false;
    }
    if (!parseInt(line, n) || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5." << endl;
        return false;
    }

    cout << "Імена майстрів через пробіл: ";
    if (!readLine(line, MAX_LINE)) {
        return false;
    }

    char names[5][24];
    int count = 0;
    bool ok = true;
    int i = 0;
    while (ok) {
        while (line[i] == ' ') {
            i++;
        }
        if (line[i] == '\0') {
            break;
        }
        int start = i;
        while (line[i] != ' ' && line[i] != '\0') {
            i++;
        }
        int len = i - start;
        if (count >= n || len > 23) {
            ok = false;
        } else {
            memcpy(names[count], line + start, len);
            names[count][len] = '\0';
            if (!isLatinWord(names[count], 1, 23)) {
                ok = false;
            }
            count++;
        }
    }
    if (!ok || count != n) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів." << endl;
        return false;
    }
    for (int a = 0; a < n; a++) {
        for (int b = a + 1; b < n; b++) {
            if (strcmp(names[a], names[b]) == 0) {
                cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
                return false;
            }
        }
    }

    // будуємо кільце
    Master *first = nullptr;
    Master *last = nullptr;
    for (int k = 0; k < n; k++) {
        Master *m = new Master;
        strcpy(m->name, names[k]);
        m->done = 0;
        m->revenue.hrn = 0;
        m->revenue.kop = 0;
        m->next = nullptr;
        if (first == nullptr) {
            first = m;
        } else {
            last->next = m;
        }
        last = m;
    }
    last->next = first; // замикаємо кільце
    s.nextMaster = first;
    s.masterCount = n;
    return true;
}

//  Пункти меню

// 1 додати замовлення
void menuAdd(Service &s) {
    Order o;
    memset(&o, 0, sizeof(o));
    char line[MAX_LINE];
    int number = 0;

    cout << "Ім'я клієнта: ";
    if (!readLine(line, MAX_LINE)) {
        return;
    }
    if (!isLatinWord(line, 1, 15)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
        return;
    }
    strcpy(o.client.name, line);

    cout << "Телефон (10 цифр): ";
    if (!readLine(line, MAX_LINE)) {
        return;
    }
    if (!isPhone(line)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
        return;
    }
    strcpy(o.client.phone, line);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if (!readLine(line, MAX_LINE)) {
        return;
    }
    int dateResult = checkDate(line, o.date);
    if (dateResult == 1) {
        cout << "Помилка: дата має бути у форматі ДД.ММ.РРРР." << endl;
        return;
    }
    if (dateResult == 2) {
        cout << "Помилка: некоректна дата." << endl;
        return;
    }

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    if (!readLine(line, MAX_LINE)) {
        return;
    }
    if (!parseInt(line, number) || number < 1 || number > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3." << endl;
        return;
    }
    o.type = static_cast<DeviceType>(number);

    // дані пристрою залежать від типу і йдуть у відповідне поле union
    if (o.type == DeviceType::PHONE) {
        cout << "Останні 6 цифр IMEI: ";
        if (!readLine(line, MAX_LINE)) {
            return;
        }
        bool ok = (strlen(line) == 6);
        for (int i = 0; ok && i < 6; i++) {
            if (!isdigit((unsigned char)line[i])) {
                ok = false;
            }
        }
        if (!ok) {
            cout << "Помилка: потрібно рівно 6 цифр." << endl;
            return;
        }
        parseInt(line, o.info.imei);
    } else if (o.type == DeviceType::LAPTOP) {
        cout << "Серійний номер: ";
        if (!readLine(line, MAX_LINE)) {
            return;
        }
        if (!isSerial(line)) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр." << endl;
            return;
        }
        strcpy(o.info.serial, line);
    } else {
        cout << "Діагональ (дюймів): ";
        if (!readLine(line, MAX_LINE)) {
            return;
        }
        if (!parseInt(line, number) || number < 19 || number > 100) {
            cout << "Помилка: діагональ має бути від 19 до 100 дюймів." << endl;
            return;
        }
        o.info.inches = number;
    }

    cout << "Опис несправності: ";
    if (!readLine(line, MAX_LINE)) {
        return;
    }
    int problemLen = (int)strlen(line);
    if (problemLen < 1 || problemLen > 80) {
        cout << "Помилка: опис несправності має містити від 1 до 80 байтів." << endl;
        return;
    }
    strcpy(o.problem, line);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if (!readLine(line, MAX_LINE)) {
        return;
    }
    if (!parseInt(line, number) || number < 1 || number > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl;
        return;
    }
    o.priority = number;

    cout << "Вартість (обернений польський запис): ";
    if (!readLine(line, MAX_LINE)) {
        return;
    }
    if (!evalRPN(line, o.price)) {
        return;
    }

    // усе коректно номер видаємо лише тепер
    o.id = s.nextId;
    s.nextId++;
    o.status = Status::WAITING;
    o.master[0] = '\0';

    OrderNode *node = appendOrder(s.log, o);
    queuePush(s.queue, &node->order);
    pushAction(s.history, ActionKind::ADD, o);

    cout << "Замовлення №" << o.id << " додано: вартість " << o.price
         << " грн, у черзі на ремонт: " << s.queue.size << "." << endl;
}

// 2 журнал замовлень
void menuLog(Service &s) {
    if (s.log.size == 0) {
        cout << "Журнал порожній." << endl;
        return;
    }
    const char *border = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << border << endl;
    cout << "| №   | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |" << endl;
    cout << border << endl;
    for (OrderNode *p = s.log.head; p != nullptr; p = p->next) {
        cout << p->order << endl;
    }
    cout << border << endl;
    cout << "Усього замовлень: " << s.log.size
         << ", у черзі на ремонт: " << s.queue.size << endl;
}

// 3 видати замовлення майстру
void menuAssign(Service &s) {
    Order *o = queuePop(s.queue);
    if (o == nullptr) {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }
    Master *m = s.nextMaster;
    s.nextMaster = m->next;         // далі по колу

    o->status = Status::REPAIR;
    strcpy(o->master, m->name);

    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority
         << ") передано майстру " << m->name << "." << endl;
    cout << "Несправність: " << o->problem << endl;
    cout << "У черзі залишилось: " << s.queue.size << endl;
}

// зчитує номер замовлення
bool readOrderId(int &id) {
    char line[MAX_LINE];
    cout << "Номер замовлення: ";
    if (!readLine(line, MAX_LINE)) {
        return false;
    }
    if (!parseInt(line, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return false;
    }
    return true;
}

// 4 завершити ремонт
void menuFinish(Service &s) {
    int id = 0;
    if (!readOrderId(id)) {
        return;
    }
    OrderNode *node = findById(s.log, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (node->order.status == Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру." << endl;
        return;
    }
    if (node->order.status == Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено." << endl;
        return;
    }
    node->order.status = Status::DONE;
    Master *m = findMaster(s.nextMaster, node->order.master);
    m->done++;
    m->revenue = m->revenue + node->order.price;

    cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name
         << ": виконано " << m->done << ", виручка " << m->revenue << " грн." << endl;
}

// 5 видалити замовлення
void menuRemove(Service &s) {
    int id = 0;
    if (!readOrderId(id)) {
        return;
    }
    OrderNode *node = findById(s.log, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (node->order.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }
    pushAction(s.history, ActionKind::REMOVE, node->order);// копія для скасування
    queueRemove(s.queue, &node->order);
    removeNode(s.log, node);

    cout << "Замовлення №" << id << " видалено. У журналі: " << s.log.size
         << ", у черзі: " << s.queue.size << "." << endl;
}

// 6 скасувати останню дію
void menuUndo(Service &s) {
    Action act;
    if (!popAction(s.history, act)) {
        cout << "Немає дій для скасування." << endl;
        return;
    }
    int id = act.order.id;

    if (act.kind == ActionKind::ADD) {
        OrderNode *node = findById(s.log, id);
        if (node == nullptr) {
            cout << "Замовлення №" << id << " не знайдено, скасовувати нічого." << endl;
        } else if (node->order.status != Status::WAITING) {
            cout << "Додавання замовлення №" << id
                 << " скасувати неможливо: його вже передано майстру." << endl;
        } else {
            queueRemove(s.queue, &node->order);
            removeNode(s.log, node);
            cout << "Скасовано додавання замовлення №" << id
                 << ": його видалено з журналу і з черги." << endl;
        }
    } else {
        OrderNode *node = appendOrder(s.log, act.order);
        queuePush(s.queue, &node->order);
        cout << "Скасовано видалення замовлення №" << id
             << ": його повернуто в кінець журналу і в чергу." << endl;
    }
}

// true, якщо замовлення a має стояти в звіті раніше за b
bool goesBefore(const Order *a, const Order *b) {
    if (b->price < a->price) {
        return true;
    }
    if (a->price < b->price) {
        return false;
    }
    return a->id < b->id;
}

// 7 звіт
void menuReport(Service &s) {
    if (s.log.size == 0) {
        cout << "Журнал порожній." << endl;
        return;
    }
    int n = s.log.size;
    Order **arr = new Order *[n];
    int k = 0;
    for (OrderNode *p = s.log.head; p != nullptr; p = p->next) {
        arr[k] = &p->order;
        k++;
    }

    //за спаданням вартості
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (goesBefore(arr[j + 1], arr[j])) {
                Order *t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
            }
        }
    }

    cout << "Замовлення за вартістю:" << endl;
    for (int i = 0; i < n; i++) {
        cout << "№" << arr[i]->id << " " << arr[i]->price << " грн "
             << statusName(arr[i]->status) << endl;
    }
    Money diff = arr[0]->price - arr[n - 1]->price;
    cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн" << endl;
    cout << "Виручка за завершеними ремонтами: " << revenue(s.log.head) << " грн" << endl;

    delete[] arr;

    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    Master *m = s.nextMaster;
    do {
        cout << left << setw(12) << m->name << right
             << " виконано: " << m->done << ", виручка: " << m->revenue << " грн" << endl;
        m = m->next;
    } while (m != s.nextMaster);
}

//8 розвернути журнал
void menuReverse(Service &s) {
    if (s.log.size == 0) {
        cout << "Журнал порожній." << endl;
        return;
    }
    reverseList(s.log);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << s.log.head->order.id
         << ", останнім №" << s.log.tail->order.id << "." << endl;
}

void printMenu() {
    cout << endl;
    cout << "1 - Додати замовлення" << endl;
    cout << "2 - Журнал замовлень" << endl;
    cout << "3 - Видати замовлення майстру" << endl;
    cout << "4 - Завершити ремонт" << endl;
    cout << "5 - Видалити замовлення" << endl;
    cout << "6 - Скасувати останню дію" << endl;
    cout << "7 - Звіт" << endl;
    cout << "8 - Розвернути журнал" << endl;
    cout << "0 - Вийти" << endl;
}

int main() {
    Service s;
    initList(s.log);
    initQueue(s.queue);
    s.nextMaster = nullptr;
    s.masterCount = 0;
    s.history = nullptr;
    s.nextId = 101;

    if (!readMasters(s)) {
        return 0;// нічого ще не виділено, звільняти нічого
    }

    char line[MAX_LINE];
    bool running = true;
    while (running) {
        printMenu();
        cout << "Ваш вибір: ";
        if (!readLine(line, MAX_LINE)) {
            break ; // кінець вводу
        }
        int choice = 0;
        if (!parseInt(line, choice)) {
            cout << "Помилка: введіть номер пункту меню." << endl;
        } else {
            switch (choice) {
                case 0:
                    running = false;
                    break;
                case 1:
                    menuAdd(s);
                    break;
                case 2:
                    menuLog(s);
                    break;
                case 3:
                    menuAssign(s);
                    break;
                case 4:
                    menuFinish(s);
                    break;
                case 5:
                    menuRemove(s);
                    break;
                case 6:
                    menuUndo(s);
                    break;
                case 7:
                    menuReport(s);
                    break;
                case 8:
                    menuReverse(s);
                    break;
                default:
                    cout << "Помилка: пункту " << choice << " немає в меню." << endl;
                    break;
            }
        }
    }

    // звільнення пам'яті
    destroyList(s.log);
    destroyQueue(s.queue);
    destroyActions(s.history);
    destroyMasters(s);
    return 0;
}