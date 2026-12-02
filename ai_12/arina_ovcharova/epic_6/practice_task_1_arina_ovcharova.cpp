// Practice Task Epic 6 - Сервісний центр: черга ремонтів
// журнал - двозв'язний список, черга на ремонт - пріоритетна черга,
// майстри - кільцевий список, історія дій і обчислення виразу - стеки
// дозволені лише <iostream>, <iomanip>, <cstdio>, <cstring>, <cctype>

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

const int LINE_SIZE = 256;     // буфер для одного рядка вводу
const int FIRST_ID = 101;      // перший номер замовлення
const int MAX_MASTERS = 5;
const int MAX_HRN = 100000;    // межа вартості 100000.00 грн

// ---------------- переліки та прості структури ----------------

enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionType { ADD, REMOVE };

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

// яке поле заповнене, визначає поле type замовлення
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

// журнал: двозв'язний список
struct OrderNode {
    Order data;
    OrderNode *prev;
    OrderNode *next;
};

struct OrderList {
    OrderNode *head;
    OrderNode *tail;
    int size;
};

// пріоритетна черга: однозв'язний список вказівників на замовлення з журналу
struct QNode {
    Order *order;
    QNode *next;
};

// майстри утворюють кільце
struct Master {
    char name[24];
    int done;
    Money revenue;
    Master *next;
};

// запис стеку дій для скасування
struct Action {
    ActionType kind;
    Order copy;
    Action *next;
};

// вузол стеку чисел для оберненого польського запису
struct NumNode {
    Money value;
    NumNode *next;
};

// увесь стан програми в одній структурі
struct ServiceCenter {
    OrderList journal;
    QNode *queue;
    int queueSize;
    Master *nextMaster;   // хто отримає наступне замовлення
    int masterCount;
    Action *actions;      // вершина стеку дій
    int nextId;
};

// ---------------- оператори для Money ----------------

// вартість у копійках, щоб зручно порівнювати
long long toKop(const Money &m) {
    return (long long)m.hrn * 100 + m.kop;
}

Money fromKop(long long k) {
    Money m;
    m.hrn = (int)(k / 100);
    m.kop = (int)(k % 100);
    return m;
}

Money operator+(const Money &a, const Money &b) {
    Money r;
    r.hrn = a.hrn + b.hrn;
    r.kop = a.kop + b.kop;
    if (r.kop >= 100) {          // перенос копійок у гривні
        r.hrn++;
        r.kop -= 100;
    }
    return r;
}

// викликається лише коли a не менше b
Money operator-(const Money &a, const Money &b) {
    Money r;
    r.hrn = a.hrn - b.hrn;
    r.kop = a.kop - b.kop;
    if (r.kop < 0) {             // позичаю гривню
        r.hrn--;
        r.kop += 100;
    }
    return r;
}

Money operator*(const Money &a, int k) {
    return fromKop(toKop(a) * k);
}

bool operator<(const Money &a, const Money &b) {
    return toKop(a) < toKop(b);
}

ostream &operator<<(ostream &os, const Money &m) {
    return os << m.hrn << '.' << setw(2) << setfill('0') << m.kop << setfill(' ');
}

// рядок виду "1750.50" для вирівнювання в таблиці
void moneyToStr(const Money &m, char *buf) {
    sprintf(buf, "%d.%02d", m.hrn, m.kop);
}

// ---------------- допоміжні функції для enum ----------------

const char *typeName(DeviceType t) {
    if (t == DeviceType::PHONE) return "PHONE";
    if (t == DeviceType::LAPTOP) return "LAPTOP";
    return "TV";
}

const char *statusName(Status s) {
    if (s == Status::WAITING) return "WAITING";
    if (s == Status::REPAIR) return "REPAIR";
    return "DONE";
}

// оператор << друкує один рядок журналу
ostream &operator<<(ostream &os, const Order &o) {
    char details[24];
    if (o.type == DeviceType::PHONE) {
        sprintf(details, "IMEI %06d", o.info.imei);
    } else if (o.type == DeviceType::LAPTOP) {
        sprintf(details, "SN %s", o.info.serial);
    } else {
        sprintf(details, "%d inch", o.info.inches);
    }
    char date[16];
    sprintf(date, "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);
    char price[16];
    moneyToStr(o.price, price);
    return os << "| " << right << setw(3) << o.id
              << " | " << left << setw(15) << o.client.name
              << " | " << setw(10) << o.client.phone
              << " | " << setw(10) << date
              << " | " << setw(6) << typeName(o.type)
              << " | " << setw(14) << details
              << " | " << right << setw(2) << o.priority
              << " | " << left << setw(7) << statusName(o.status)
              << " | " << right << setw(9) << price << " |" << left;
}

// ---------------- ввід ----------------

// читаю рядок через cin.getline
// повертає 1 - успіх, 0 - рядок задовгий (залишок відкинуто), -1 - кінець вводу
int readLine(const char *prompt, char *buf) {
    cout << prompt;
    cin.getline(buf, LINE_SIZE);
    if (cin.eof() && buf[0] == '\0') {
        return -1;
    }
    if (cin.fail()) {            // рядок довший за буфер
        cin.clear();
        cin.ignore(100000, '\n');
        buf[0] = '\0';
        return 0;
    }
    return 1;
}

// ціле число без зайвих символів (допускаю пробіли по краях)
bool parseInt(const char *s, int &value) {
    while (*s == ' ') s++;
    bool neg = false;
    if (*s == '-' || *s == '+') {
        neg = (*s == '-');
        s++;
    }
    if (!isdigit((unsigned char)*s)) return false;
    long long v = 0;
    while (isdigit((unsigned char)*s)) {
        v = v * 10 + (*s - '0');
        if (v > 1000000000) return false;
        s++;
    }
    while (*s == ' ') s++;
    if (*s != '\0') return false;
    value = (int)(neg ? -v : v);
    return true;
}

bool isLatinWord(const char *s, int maxLen) {
    int len = strlen(s);
    if (len < 1 || len > maxLen) return false;
    for (int i = 0; i < len; i++) {
        if (!isalpha((unsigned char)s[i])) return false;
    }
    return true;
}

bool isValidPhone(const char *s) {
    if (strlen(s) != 10 || s[0] != '0') return false;
    for (int i = 0; i < 10; i++) {
        if (!isdigit((unsigned char)s[i])) return false;
    }
    return true;
}

bool isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
}

// 0 - коректна дата, 1 - помилка формату, 2 - такої дати не існує
int parseDate(const char *s, Date &d) {
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.') return 1;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit((unsigned char)s[i])) return 1;
    }
    d.day = (s[0] - '0') * 10 + (s[1] - '0');
    d.month = (s[3] - '0') * 10 + (s[4] - '0');
    d.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
    int daysIn[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (isLeap(d.year)) daysIn[2] = 29;
    if (d.year < 2000 || d.year > 2099) return 2;
    if (d.month < 1 || d.month > 12) return 2;
    if (d.day < 1 || d.day > daysIn[d.month]) return 2;
    return 0;
}

// ---------------- стек чисел і обернений польський запис ----------------

void pushNum(NumNode *&top, const Money &m, int &count) {
    NumNode *p = new NumNode;
    p->value = m;
    p->next = top;
    top = p;
    count++;
}

Money popNum(NumNode *&top, int &count) {
    NumNode *p = top;
    Money m = p->value;
    top = p->next;
    delete p;
    count--;
    return m;
}

void freeNums(NumNode *&top) {
    while (top != NULL) {
        NumNode *p = top;
        top = top->next;
        delete p;
    }
}

// 1 - число, 0 - не число, 2 - забагато цифр цілої частини
int parseNumber(const char *t, Money &m) {
    int i = 0;
    long long hrn = 0;
    int intDigits = 0;
    while (isdigit((unsigned char)t[i])) {
        if (intDigits < 7) hrn = hrn * 10 + (t[i] - '0');
        intDigits++;
        i++;
    }
    if (intDigits == 0) return 0;
    int kop = 0;
    if (t[i] == '.') {
        i++;
        int fracDigits = 0;
        while (isdigit((unsigned char)t[i])) {
            if (fracDigits < 2) kop = kop * 10 + (t[i] - '0');
            fracDigits++;
            i++;
        }
        if (fracDigits < 1 || fracDigits > 2) return 0;
        if (fracDigits == 1) kop *= 10;
    }
    if (t[i] != '\0') return 0;
    if (intDigits > 6) return 2;
    m.hrn = (int)hrn;
    m.kop = kop;
    return 1;
}

bool overLimit(const Money &m) {
    Money limit = {MAX_HRN, 0};
    return limit < m;
}

// обчислює вираз в оберненому польському записі за допомогою стеку
bool evalRPN(const char *expr, Money &res) {
    char copy[LINE_SIZE];
    strcpy(copy, expr);
    NumNode *top = NULL;
    int count = 0;
    char *tok = strtok(copy, " \t");
    if (tok == NULL) {
        cout << "Помилка у виразі: порожній вираз.\n";
        return false;
    }
    while (tok != NULL) {
        bool isOp = strlen(tok) == 1 && (tok[0] == '+' || tok[0] == '-' || tok[0] == '*');
        if (isOp) {
            if (count < 2) {
                cout << "Помилка у виразі: для операції «" << tok[0] << "» бракує чисел.\n";
                freeNums(top);
                return false;
            }
            Money b = popNum(top, count);   // правий операнд
            Money a = popNum(top, count);   // лівий операнд
            Money r;
            if (tok[0] == '+') {
                r = a + b;
            } else if (tok[0] == '-') {
                if (a < b) {
                    cout << "Помилка у виразі: проміжний результат від'ємний.\n";
                    freeNums(top);
                    return false;
                }
                r = a - b;
            } else {
                if (b.kop != 0 || b.hrn < 1 || b.hrn > 100) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                    freeNums(top);
                    return false;
                }
                r = a * b.hrn;
            }
            if (overLimit(r)) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                freeNums(top);
                return false;
            }
            pushNum(top, r, count);
        } else {
            Money m;
            int kind = parseNumber(tok, m);
            if (kind == 0) {
                cout << "Помилка у виразі: «" << tok << "» не є числом або операцією.\n";
                freeNums(top);
                return false;
            }
            if (kind == 2 || overLimit(m)) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                freeNums(top);
                return false;
            }
            pushNum(top, m, count);
        }
        tok = strtok(NULL, " \t");
    }
    if (count != 1) {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << count << ", а має бути одне.\n";
        freeNums(top);
        return false;
    }
    res = popNum(top, count);
    if (res.hrn == 0 && res.kop == 0) {
        cout << "Помилка у виразі: вартість має бути більшою за 0.00 грн.\n";
        return false;
    }
    return true;
}

// ---------------- журнал: двозв'язний список ----------------

// додаю замовлення в кінець журналу, повертаю вказівник на дані у вузлі
Order *journalPushBack(OrderList &list, const Order &o) {
    OrderNode *node = new OrderNode;
    node->data = o;
    node->next = NULL;
    node->prev = list.tail;
    if (list.tail != NULL) {
        list.tail->next = node;
    } else {
        list.head = node;
    }
    list.tail = node;
    list.size++;
    return &node->data;
}

OrderNode *findById(const OrderList &list, int id) {
    for (OrderNode *p = list.head; p != NULL; p = p->next) {
        if (p->data.id == id) return p;
    }
    return NULL;
}

// вилучаю вузол з будь-якого місця і звільняю його
void journalRemove(OrderList &list, OrderNode *node) {
    if (node->prev != NULL) {
        node->prev->next = node->next;
    } else {
        list.head = node->next;         // це була голова
    }
    if (node->next != NULL) {
        node->next->prev = node->prev;
    } else {
        list.tail = node->prev;         // це був хвіст
    }
    list.size--;
    delete node;
}

// розворот на місці: у кожному вузлі міняю prev і next, потім head і tail
void journalReverse(OrderList &list) {
    OrderNode *p = list.head;
    while (p != NULL) {
        OrderNode *oldNext = p->next;
        p->next = p->prev;
        p->prev = oldNext;
        p = oldNext;
    }
    OrderNode *t = list.head;
    list.head = list.tail;
    list.tail = t;
}

void journalFree(OrderList &list) {
    while (list.head != NULL) {
        OrderNode *p = list.head;
        list.head = p->next;
        delete p;
    }
    list.tail = NULL;
    list.size = 0;
}

// ---------------- пріоритетна черга ----------------

// стає за всіма замовленнями з таким самим або вищим пріоритетом
void queuePush(ServiceCenter &sc, Order *o) {
    QNode *node = new QNode;
    node->order = o;
    node->next = NULL;
    if (sc.queue == NULL || sc.queue->order->priority < o->priority) {
        node->next = sc.queue;
        sc.queue = node;
    } else {
        QNode *p = sc.queue;
        while (p->next != NULL && p->next->order->priority >= o->priority) {
            p = p->next;
        }
        node->next = p->next;
        p->next = node;
    }
    sc.queueSize++;
}

// беру замовлення з голови (найвищий пріоритет)
Order *queuePop(ServiceCenter &sc) {
    if (sc.queue == NULL) return NULL;
    QNode *p = sc.queue;
    Order *o = p->order;
    sc.queue = p->next;
    delete p;
    sc.queueSize--;
    return o;
}

// вилучаю з черги конкретне замовлення (за номером)
void queueRemove(ServiceCenter &sc, int id) {
    QNode *prev = NULL;
    QNode *p = sc.queue;
    while (p != NULL && p->order->id != id) {
        prev = p;
        p = p->next;
    }
    if (p == NULL) return;
    if (prev == NULL) {
        sc.queue = p->next;
    } else {
        prev->next = p->next;
    }
    delete p;
    sc.queueSize--;
}

void queueFree(ServiceCenter &sc) {
    while (sc.queue != NULL) {
        QNode *p = sc.queue;
        sc.queue = p->next;
        delete p;
    }
    sc.queueSize = 0;
}

// ---------------- стек дій ----------------

void pushAction(ServiceCenter &sc, ActionType kind, const Order &o) {
    Action *a = new Action;
    a->kind = kind;
    a->copy = o;
    a->next = sc.actions;
    sc.actions = a;
}

void freeActions(ServiceCenter &sc) {
    while (sc.actions != NULL) {
        Action *a = sc.actions;
        sc.actions = a->next;
        delete a;
    }
}

// ---------------- кільце майстрів ----------------

// додаю майстра в кінець кільця; last - останній доданий
void addMaster(Master *&first, Master *&last, const char *name) {
    Master *m = new Master;
    strcpy(m->name, name);
    m->done = 0;
    m->revenue.hrn = 0;
    m->revenue.kop = 0;
    if (first == NULL) {
        first = m;
    } else {
        last->next = m;
    }
    last = m;
    m->next = first;               // останній вказує на першого
}

Master *findMaster(Master *start, const char *name) {
    if (start == NULL) return NULL;
    Master *m = start;
    do {
        if (strcmp(m->name, name) == 0) return m;
        m = m->next;
    } while (m != start);
    return NULL;
}

void freeMasters(Master *&start, int count) {
    for (int i = 0; i < count; i++) {
        Master *m = start;
        start = start->next;
        delete m;
    }
    start = NULL;
}

// зчитую кількість та імена майстрів; false - некоректні дані
bool readMasters(ServiceCenter &sc) {
    char line[LINE_SIZE];
    int n;
    if (readLine("Кількість майстрів (від 1 до 5): ", line) != 1 ||
        !parseInt(line, n) || n < 1 || n > MAX_MASTERS) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5.\n";
        return false;
    }
    if (readLine("Імена майстрів через пробіл: ", line) != 1) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів.\n";
        return false;
    }
    char names[MAX_MASTERS][24];
    int count = 0;
    bool ok = true;
    char *tok = strtok(line, " \t");
    while (tok != NULL) {
        if (count >= n || !isLatinWord(tok, 23)) {
            ok = false;
            break;
        }
        strcpy(names[count], tok);
        count++;
        tok = strtok(NULL, " \t");
    }
    if (!ok || count != n) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів.\n";
        return false;
    }
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(names[i], names[j]) == 0) {
                cout << "Помилка: імена майстрів не повинні повторюватися.\n";
                return false;
            }
        }
    }
    Master *last = NULL;
    for (int i = 0; i < n; i++) {
        addMaster(sc.nextMaster, last, names[i]);
    }
    sc.masterCount = n;
    return true;
}

// ---------------- пункти меню ----------------

// 1. Додати замовлення; false - кінець вводу
bool addOrder(ServiceCenter &sc) {
    char line[LINE_SIZE];
    Order o;
    memset(&o, 0, sizeof(o));

    int r = readLine("Ім'я клієнта: ", line);
    if (r < 0) return false;
    if (r == 0 || !isLatinWord(line, 15)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return true;
    }
    strcpy(o.client.name, line);

    r = readLine("Телефон (10 цифр): ", line);
    if (r < 0) return false;
    if (r == 0 || !isValidPhone(line)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return true;
    }
    strcpy(o.client.phone, line);

    r = readLine("Дата прийому (ДД.ММ.РРРР): ", line);
    if (r < 0) return false;
    int dateCode = (r == 0) ? 1 : parseDate(line, o.date);
    if (dateCode == 1) {
        cout << "Помилка: дата має бути у форматі ДД.ММ.РРРР.\n";
        return true;
    }
    if (dateCode == 2) {
        cout << "Помилка: некоректна дата.\n";
        return true;
    }

    r = readLine("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ", line);
    if (r < 0) return false;
    int type;
    if (r == 0 || !parseInt(line, type) || type < 1 || type > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";
        return true;
    }
    o.type = (DeviceType)type;

    // дані пристрою записую у відповідне поле union
    if (o.type == DeviceType::PHONE) {
        r = readLine("Останні 6 цифр IMEI: ", line);
        if (r < 0) return false;
        bool ok = (r == 1 && strlen(line) == 6);
        for (int i = 0; ok && i < 6; i++) {
            if (!isdigit((unsigned char)line[i])) ok = false;
        }
        if (!ok) {
            cout << "Помилка: потрібно рівно 6 цифр.\n";
            return true;
        }
        o.info.imei = 0;
        for (int i = 0; i < 6; i++) {
            o.info.imei = o.info.imei * 10 + (line[i] - '0');
        }
    } else if (o.type == DeviceType::LAPTOP) {
        r = readLine("Серійний номер (до 11 великих латинських літер і цифр): ", line);
        if (r < 0) return false;
        int len = strlen(line);
        bool ok = (r == 1 && len >= 1 && len <= 11);
        for (int i = 0; ok && i < len; i++) {
            bool upper = line[i] >= 'A' && line[i] <= 'Z';
            if (!upper && !isdigit((unsigned char)line[i])) ok = false;
        }
        if (!ok) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр.\n";
            return true;
        }
        strcpy(o.info.serial, line);
    } else {
        r = readLine("Діагональ (від 19 до 100 дюймів): ", line);
        if (r < 0) return false;
        int inches;
        if (r == 0 || !parseInt(line, inches) || inches < 19 || inches > 100) {
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100.\n";
            return true;
        }
        o.info.inches = inches;
    }

    r = readLine("Опис несправності: ", line);
    if (r < 0) return false;
    int len = strlen(line);
    if (r == 0 || len < 1 || len > 80) {
        cout << "Помилка: опис має містити від 1 до 80 байтів.\n";
        return true;
    }
    strcpy(o.problem, line);

    r = readLine("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ", line);
    if (r < 0) return false;
    if (r == 0 || !parseInt(line, o.priority) || o.priority < 1 || o.priority > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return true;
    }

    r = readLine("Вартість (обернений польський запис): ", line);
    if (r < 0) return false;
    if (r == 0) {
        cout << "Помилка у виразі: вираз задовгий.\n";
        return true;
    }
    if (!evalRPN(line, o.price)) {
        return true;
    }

    // замовлення коректне
    o.id = sc.nextId++;
    o.status = Status::WAITING;
    o.master[0] = '\0';
    Order *stored = journalPushBack(sc.journal, o);
    queuePush(sc, stored);
    pushAction(sc, ActionType::ADD, o);
    cout << "Замовлення №" << o.id << " додано: вартість " << o.price
         << " грн, у черзі на ремонт: " << sc.queueSize << ".\n";
    return true;
}

// 2. Журнал замовлень
void printJournal(const ServiceCenter &sc) {
    if (sc.journal.head == NULL) {
        cout << "Журнал порожній.\n";
        return;
    }
    const char *border = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << border << '\n';
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n";
    cout << border << '\n';
    for (OrderNode *p = sc.journal.head; p != NULL; p = p->next) {
        cout << p->data << '\n';
    }
    cout << border << '\n';
    cout << "Усього замовлень: " << sc.journal.size
         << ", у черзі на ремонт: " << sc.queueSize << '\n';
}

// 3. Видати замовлення наступному майстру в кільці
void issueOrder(ServiceCenter &sc) {
    Order *o = queuePop(sc);
    if (o == NULL) {
        cout << "Черга на ремонт порожня.\n";
        return;
    }
    Master *m = sc.nextMaster;
    o->status = Status::REPAIR;
    strcpy(o->master, m->name);
    sc.nextMaster = m->next;          // наступне отримає наступний по колу
    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority
         << ") передано майстру " << m->name << ".\n";
    cout << "Несправність: " << o->problem << '\n';
    cout << "У черзі залишилось: " << sc.queueSize << '\n';
}

// зчитую номер замовлення для пунктів 4 і 5
// 1 - є номер, 0 - помилка (повідомлення виведено), -1 - кінець вводу
int readId(int &id) {
    char line[LINE_SIZE];
    int r = readLine("Номер замовлення: ", line);
    if (r < 0) return -1;
    if (r == 0 || !parseInt(line, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return 0;
    }
    return 1;
}

// 4. Завершити ремонт
bool finishRepair(ServiceCenter &sc) {
    int id;
    int r = readId(id);
    if (r < 0) return false;
    if (r == 0) return true;
    OrderNode *node = findById(sc.journal, id);
    if (node == NULL) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return true;
    }
    Order &o = node->data;
    if (o.status == Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру.\n";
        return true;
    }
    if (o.status == Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено.\n";
        return true;
    }
    Master *m = findMaster(sc.nextMaster, o.master);
    o.status = Status::DONE;
    m->done++;
    m->revenue = m->revenue + o.price;
    cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name
         << ": виконано " << m->done << ", виручка " << m->revenue << " грн.\n";
    return true;
}

// 5. Видалити замовлення (лише WAITING)
bool deleteOrder(ServiceCenter &sc) {
    int id;
    int r = readId(id);
    if (r < 0) return false;
    if (r == 0) return true;
    OrderNode *node = findById(sc.journal, id);
    if (node == NULL) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return true;
    }
    if (node->data.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return true;
    }
    pushAction(sc, ActionType::REMOVE, node->data);   // копія для скасування
    queueRemove(sc, id);
    journalRemove(sc.journal, node);
    cout << "Замовлення №" << id << " видалено. У журналі: " << sc.journal.size
         << ", у черзі: " << sc.queueSize << ".\n";
    return true;
}

// 6. Скасувати останню дію
void undoAction(ServiceCenter &sc) {
    if (sc.actions == NULL) {
        cout << "Немає дій для скасування.\n";
        return;
    }
    Action *a = sc.actions;
    sc.actions = a->next;              // знімаю дію з вершини стеку
    int id = a->copy.id;
    if (a->kind == ActionType::ADD) {
        OrderNode *node = findById(sc.journal, id);
        if (node == NULL) {
            cout << "Замовлення №" << id << " уже немає в журналі.\n";
        } else if (node->data.status != Status::WAITING) {
            cout << "Додавання замовлення №" << id
                 << " скасувати неможливо: його вже передано майстру.\n";
        } else {
            queueRemove(sc, id);
            journalRemove(sc.journal, node);
            cout << "Скасовано додавання замовлення №" << id
                 << ": його вилучено з журналу і черги.\n";
        }
    } else {
        Order *stored = journalPushBack(sc.journal, a->copy);
        queuePush(sc, stored);
        cout << "Скасовано видалення замовлення №" << id
             << ": його повернуто в кінець журналу і в чергу.\n";
    }
    delete a;
}

// сортування вставками: за спаданням вартості, при рівній - за зростанням номера
bool goesBefore(const Order *a, const Order *b) {
    if (b->price < a->price) return true;
    if (a->price < b->price) return false;
    return a->id < b->id;
}

void insertionSort(Order **arr, int n) {
    for (int i = 1; i < n; i++) {
        Order *key = arr[i];
        int j = i - 1;
        while (j >= 0 && goesBefore(key, arr[j])) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// рекурсивна виручка за завершеними ремонтами
Money revenue(const OrderNode *p) {
    if (p == NULL) {
        Money zero = {0, 0};
        return zero;
    }
    Money rest = revenue(p->next);
    if (p->data.status == Status::DONE) {
        return rest + p->data.price;
    }
    return rest;
}

// 7. Звіт
void report(const ServiceCenter &sc) {
    int n = sc.journal.size;
    if (n == 0) {
        cout << "Журнал порожній, замовлень для звіту немає.\n";
    } else {
        // динамічний масив вказівників, сам журнал не змінюється
        Order **arr = new Order *[n];
        int i = 0;
        for (OrderNode *p = sc.journal.head; p != NULL; p = p->next) {
            arr[i++] = &p->data;
        }
        insertionSort(arr, n);
        cout << "Замовлення за вартістю:\n";
        for (i = 0; i < n; i++) {
            char price[16];
            moneyToStr(arr[i]->price, price);
            cout << "  №" << arr[i]->id << right << setw(11) << price << left
                 << " грн  " << statusName(arr[i]->status) << '\n';
        }
        Money diff = arr[0]->price - arr[n - 1]->price;
        cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн\n";
        delete[] arr;
    }
    cout << "Виручка за завершеними ремонтами: " << revenue(sc.journal.head) << " грн\n";
    cout << "Майстри, починаючи з наступного в черзі:\n";
    Master *m = sc.nextMaster;
    do {
        cout << "  " << left << setw(13) << m->name << "виконано: " << m->done
             << ", виручка: " << m->revenue << " грн\n";
        m = m->next;
    } while (m != sc.nextMaster);
}

// 8. Розвернути журнал
void reverseJournal(ServiceCenter &sc) {
    if (sc.journal.head == NULL) {
        cout << "Журнал порожній.\n";
        return;
    }
    journalReverse(sc.journal);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << sc.journal.head->data.id
         << ", останнім №" << sc.journal.tail->data.id << ".\n";
}

// звільнення пам'яті всіх структур
void freeAll(ServiceCenter &sc) {
    queueFree(sc);                  // спочатку черга, бо вона вказує на дані журналу
    journalFree(sc.journal);
    freeActions(sc);
    freeMasters(sc.nextMaster, sc.masterCount);
}

void printMenu() {
    cout << "\n1 - Додати замовлення\n"
         << "2 - Журнал замовлень\n"
         << "3 - Видати замовлення майстру\n"
         << "4 - Завершити ремонт\n"
         << "5 - Видалити замовлення\n"
         << "6 - Скасувати останню дію\n"
         << "7 - Звіт\n"
         << "8 - Розвернути журнал\n"
         << "0 - Вийти\n";
}

int main() {
    ServiceCenter sc;
    sc.journal.head = NULL;
    sc.journal.tail = NULL;
    sc.journal.size = 0;
    sc.queue = NULL;
    sc.queueSize = 0;
    sc.nextMaster = NULL;
    sc.masterCount = 0;
    sc.actions = NULL;
    sc.nextId = FIRST_ID;

    if (!readMasters(sc)) {
        return 1;
    }

    bool running = true;
    while (running) {
        printMenu();
        char line[LINE_SIZE];
        int r = readLine("Ваш вибір: ", line);
        if (r < 0) break;                 // кінець вводу
        int choice;
        if (r == 0 || !parseInt(line, choice)) {
            cout << "Помилка: введіть номер пункту меню.\n";
            continue;
        }
        switch (choice) {
            case 1: running = addOrder(sc); break;
            case 2: printJournal(sc); break;
            case 3: issueOrder(sc); break;
            case 4: running = finishRepair(sc); break;
            case 5: running = deleteOrder(sc); break;
            case 6: undoAction(sc); break;
            case 7: report(sc); break;
            case 8: reverseJournal(sc); break;
            case 0: running = false; break;
            default:
                cout << "Помилка: пункту " << choice << " немає в меню.\n";
        }
    }
    freeAll(sc);
    cout << "Роботу завершено.\n";
    return 0;
}
