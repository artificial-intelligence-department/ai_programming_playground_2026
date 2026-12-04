
/*
    Задача: Practice task
    Автор: Лисенко Катерина
    Група: ШІ-12
*/
#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;

const int LINE_SIZE = 512;          // розмір буфера для рядка вводу
const long long MAX_KOP = 10000000; // 100000.00 грн у копійках

bool g_eof = false;                 // досягнуто кінця вводу


//Типи даних
enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionKind { ADD, REMOVE };

struct Money { int hrn; int kop; };
struct Date { int day; int month; int year; };
struct Client { char name[16]; char phone[11]; };

union DeviceInfo { int imei; char serial[12]; int inches; };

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

struct QNode {
    Order *order;
    QNode *next;
};

struct PQueue {
    QNode *head;
    int size;
};

struct Master {
    char name[24];
    int done;
    Money revenue;
    Master *next;
};

struct Action {
    ActionKind kind;
    Order order;
    Action *next;
};

struct NumNode {
    Money val;
    NumNode *next;
};

struct State {
    OrderList list;
    PQueue queue;
    Master *turn;   // майстер, який отримає наступне замовлення
    Action *undo;   // вершина стеку дій
    int nextId;
};

//Гроші
long long toKop(const Money &m) { return (long long)m.hrn * 100 + m.kop; }

Money fromKop(long long k) {
    Money m;
    m.hrn = (int)(k / 100);
    m.kop = (int)(k % 100);
    return m;
}

Money operator+(const Money &a, const Money &b) { return fromKop(toKop(a) + toKop(b)); }
Money operator-(const Money &a, const Money &b) { return fromKop(toKop(a) - toKop(b)); }
Money operator*(const Money &a, int n) { return fromKop(toKop(a) * n); }
bool operator<(const Money &a, const Money &b) { return toKop(a) < toKop(b); }

ostream &operator<<(ostream &os, const Money &m) {
    char buf[40];
    sprintf(buf, "%d.%02d", m.hrn, m.kop);
    return os << buf;
}

//Замовлення
static const char *typeName(DeviceType t) {
    switch (t) {
        case DeviceType::PHONE:  return "PHONE";
        case DeviceType::LAPTOP: return "LAPTOP";
        default:                 return "TV";
    }
}

static const char *statusName(Status s) {
    switch (s) {
        case Status::WAITING: return "WAITING";
        case Status::REPAIR:  return "REPAIR";
        default:              return "DONE";
    }
}

// Рядок журналу (без символу кінця рядка)
ostream &operator<<(ostream &os, const Order &o) {
    char details[48];
    if (o.type == DeviceType::PHONE)
        sprintf(details, "IMEI %06d", o.info.imei);
    else if (o.type == DeviceType::LAPTOP)
        sprintf(details, "SN %s", o.info.serial);
    else
        sprintf(details, "%d inch", o.info.inches);

    char price[48];
    sprintf(price, "%d.%02d", o.price.hrn, o.price.kop);

    char row[256];
    sprintf(row, "| %3d | %-15s | %-10s | %02d.%02d.%04d | %-6s | %-14s | %2d | %-7s | %9s |",
            o.id, o.client.name, o.client.phone,
            o.date.day, o.date.month, o.date.year,
            typeName(o.type), details, o.priority,
            statusName(o.status), price);
    return os << row;
}

//Вивід
// Зчитує рядок; false — кінець вводу. Занадто довгий рядок
// замінюється недопустимим рядком "\x01", який відхиляє будь-яка перевірка.
bool readLine(char *buf) {
    buf[0] = '\0';
    if (g_eof) return false;
    cin.getline(buf, LINE_SIZE);
    if (cin.fail()) {
        if (cin.gcount() >= LINE_SIZE - 1) {
            cin.clear();
            char junk[256];
            for (;;) {
                cin.getline(junk, 256);
                if (!cin.fail()) break;
                if (cin.eof()) break;
                cin.clear();
            }
            buf[0] = '\x01';
            buf[1] = '\0';
            return true;
        }
        g_eof = true;
        buf[0] = '\0';
        return false;
    }
    int len = (int)strlen(buf);
    if (len > 0 && buf[len - 1] == '\r') buf[len - 1] = '\0';
    return true;
}

bool ask(const char *prompt, char *buf) {
    cout << prompt << flush;
    return readLine(buf);
}

// 0 - не ціле число; 1 - коректне; 2 - ціле, але завелике за модулем
int parseInteger(const char *s, int &v) {
    int i = 0;
    bool neg = false;
    if (s[0] == '-') { neg = true; i = 1; }
    int digits = 0;
    long long val = 0;
    for (; s[i]; i++) {
        if (!isdigit((unsigned char)s[i])) return 0;
        digits++;
        if (digits <= 9) val = val * 10 + (s[i] - '0');
    }
    if (digits == 0) return 0;
    if (digits > 9) return 2;
    v = (int)(neg ? -val : val);
    return 1;
}

static bool allDigits(const char *s, int minLen, int maxLen) {
    int n = (int)strlen(s);
    if (n < minLen || n > maxLen) return false;
    for (int i = 0; i < n; i++)
        if (!isdigit((unsigned char)s[i])) return false;
    return true;
}

static bool allLetters(const char *s, int minLen, int maxLen) {
    int n = (int)strlen(s);
    if (n < minLen || n > maxLen) return false;
    for (int i = 0; i < n; i++)
        if (!isalpha((unsigned char)s[i])) return false;
    return true;
}

static bool isLeap(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

static int daysInMonth(int m, int y) {
    static const int d[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m == 2 && isLeap(y)) return 29;
    return d[m - 1];
}

// 0 - коректна; 1 - хибний формат; 2 - неіснуюча дата
static int parseDate(const char *s, Date &d) {
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.') return 1;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit((unsigned char)s[i])) return 1;
    }
    d.day = (s[0] - '0') * 10 + (s[1] - '0');
    d.month = (s[3] - '0') * 10 + (s[4] - '0');
    d.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
    if (d.year < 2000 || d.year > 2099) return 2;
    if (d.month < 1 || d.month > 12) return 2;
    if (d.day < 1 || d.day > daysInMonth(d.month, d.year)) return 2;
    return 0;
}

static bool validSerial(const char *s) {
    int n = (int)strlen(s);
    if (n < 1 || n > 11) return false;
    for (int i = 0; i < n; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))) return false;
    }
    return true;
}

static bool validProblem(const char *s) {
    int n = (int)strlen(s);
    if (n < 1 || n > 80) return false;
    for (int i = 0; i < n; i++)
        if ((unsigned char)s[i] < 32) return false;
    return true;
}

//Стек чисел та обернений польський запис
static void pushNum(NumNode *&top, const Money &v) {
    NumNode *n = new NumNode;
    n->val = v;
    n->next = top;
    top = n;
}

static bool popNum(NumNode *&top, Money &v) {
    if (!top) return false;
    NumNode *t = top;
    v = t->val;
    top = t->next;
    delete t;
    return true;
}

static void freeNums(NumNode *&top) {
    Money tmp;
    while (popNum(top, tmp)) {}
}

static bool rpnFail(NumNode *&top) {
    freeNums(top);
    return false;
}

// число: 1-6 цифр, за потреби крапка і 1-2 цифри
static bool parseNumberToken(const char *t, Money &out) {
    int i = 0, intDigits = 0;
    long long ip = 0;
    while (isdigit((unsigned char)t[i])) {
        ip = ip * 10 + (t[i] - '0');
        intDigits++;
        i++;
        if (intDigits > 6) return false;
    }
    if (intDigits == 0) return false;
    int frac = 0, fd = 0;
    if (t[i] == '.') {
        i++;
        while (isdigit((unsigned char)t[i])) {
            frac = frac * 10 + (t[i] - '0');
            fd++;
            i++;
            if (fd > 2) return false;
        }
        if (fd == 0) return false;
        if (fd == 1) frac *= 10;
    }
    if (t[i] != '\0') return false;
    out.hrn = (int)ip;
    out.kop = frac;
    return true;
}

bool evalRPN(const char *expr, Money &res) {
    NumNode *top = nullptr;
    int cnt = 0, tokens = 0;
    const char *p = expr;
    const Money limit = fromKop(MAX_KOP);

    for (;;) {
        while (*p == ' ' || *p == '\t') p++;
        if (!*p) break;
        char tok[LINE_SIZE];
        int n = 0;
        while (*p && *p != ' ' && *p != '\t') {
            if (n < LINE_SIZE - 1) tok[n++] = *p;
            p++;
        }
        tok[n] = '\0';
        tokens++;

        if (n == 1 && (tok[0] == '+' || tok[0] == '-' || tok[0] == '*')) {
            Money b, a;
            if (cnt < 2) {
                cout << "Помилка у виразі: для операції «" << tok << "» бракує чисел.\n";
                return rpnFail(top);
            }
            popNum(top, b);
            popNum(top, a);
            cnt -= 2;
            Money r;
            if (tok[0] == '+') {
                r = a + b;
            } else if (tok[0] == '-') {
                if (a < b) {
                    cout << "Помилка у виразі: проміжний результат від'ємний.\n";
                    return rpnFail(top);
                }
                r = a - b;
            } else {
                if (b.kop != 0 || b.hrn < 1 || b.hrn > 100) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                    return rpnFail(top);
                }
                r = a * b.hrn;
            }
            if (limit < r) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                return rpnFail(top);
            }
            pushNum(top, r);
            cnt++;
        } else {
            Money v;
            if (!parseNumberToken(tok, v)) {
                cout << "Помилка у виразі: «" << tok << "» не є числом або операцією.\n";
                return rpnFail(top);
            }
            if (limit < v) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                return rpnFail(top);
            }
            pushNum(top, v);
            cnt++;
        }
    }

    if (tokens == 0) {
        cout << "Помилка у виразі: порожній вираз.\n";
        return rpnFail(top);
    }
    if (cnt != 1) {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << cnt << ", а має бути одне.\n";
        return rpnFail(top);
    }
    Money result;
    popNum(top, result);
    if (toKop(result) == 0) {
        cout << "Помилка у виразі: вартість має бути більшою за 0.00 грн.\n";
        return false;
    }
    res = result;
    return true;
}

// Журнал(двозв'язний списк)
void initList(OrderList &l) { l.head = l.tail = nullptr; l.size = 0; }

OrderNode *appendNode(OrderList &l, const Order &o) {
    OrderNode *n = new OrderNode;
    n->data = o;
    n->prev = l.tail;
    n->next = nullptr;
    if (l.tail) l.tail->next = n; else l.head = n;
    l.tail = n;
    l.size++;
    return n;
}

OrderNode *findById(const OrderList &list, int id) {
    for (OrderNode *p = list.head; p; p = p->next)
        if (p->data.id == id) return p;
    return nullptr;
}

void removeNode(OrderList &l, OrderNode *n) {
    if (n->prev) n->prev->next = n->next; else l.head = n->next;
    if (n->next) n->next->prev = n->prev; else l.tail = n->prev;
    delete n;
    l.size--;
}

void reverseList(OrderList &l) {
    OrderNode *cur = l.head;
    while (cur) {
        OrderNode *nx = cur->next;
        cur->next = cur->prev;
        cur->prev = nx;
        cur = nx;
    }
    OrderNode *t = l.head;
    l.head = l.tail;
    l.tail = t;
}

void freeList(OrderList &l) {
    OrderNode *p = l.head;
    while (p) {
        OrderNode *nx = p->next;
        delete p;
        p = nx;
    }
    initList(l);
}

// Рекурсивна виручка за завершеними ремонтами
Money revenue(const OrderNode *p) {
    if (!p) return fromKop(0);
    Money rest = revenue(p->next);
    if (p->data.status == Status::DONE) return p->data.price + rest;
    return rest;
}

//Пріоритетна черга
void enqueue(PQueue &q, Order *o) {
    QNode *n = new QNode;
    n->order = o;
    n->next = nullptr;
    if (!q.head || q.head->order->priority < o->priority) {
        n->next = q.head;
        q.head = n;
    } else {
        QNode *c = q.head;
        while (c->next && c->next->order->priority >= o->priority) c = c->next;
        n->next = c->next;
        c->next = n;
    }
    q.size++;
}

Order *dequeue(PQueue &q) {
    if (!q.head) return nullptr;
    QNode *t = q.head;
    Order *o = t->order;
    q.head = t->next;
    delete t;
    q.size--;
    return o;
}

bool removeFromQueue(PQueue &q, const Order *o) {
    QNode *prev = nullptr;
    for (QNode *c = q.head; c; prev = c, c = c->next) {
        if (c->order == o) {
            if (prev) prev->next = c->next; else q.head = c->next;
            delete c;
            q.size--;
            return true;
        }
    }
    return false;
}

void freeQueue(PQueue &q) {
    while (dequeue(q)) {}
}

//Стек дій
void pushAction(Action *&top, ActionKind kind, const Order &o) {
    Action *a = new Action;
    a->kind = kind;
    a->order = o;
    a->next = top;
    top = a;
}

Action *popAction(Action *&top) {
    Action *a = top;
    if (a) top = a->next;
    return a;
}

void freeActions(Action *&top) {
    Action *a;
    while ((a = popAction(top)) != nullptr) delete a;
}

//Кільце майстрів
void freeRing(Master *&turn) {
    if (!turn) return;
    Master *cur = turn->next;
    while (cur != turn) {
        Master *nx = cur->next;
        delete cur;
        cur = nx;
    }
    delete turn;
    turn = nullptr;
}

Master *findMaster(Master *turn, const char *name) {
    if (!turn) return nullptr;
    Master *c = turn;
    do {
        if (strcmp(c->name, name) == 0) return c;
        c = c->next;
    } while (c != turn);
    return nullptr;
}

// Зчитує майстрів; false — вводити нема чого або дані некоректні
bool setupMasters(State &st) {
    char line[LINE_SIZE];
    if (!ask("Кількість майстрів (від 1 до 5): ", line)) return false;
    int n = 0;
    if (parseInteger(line, n) != 1 || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5.\n";
        return false;
    }
    if (!ask("Імена майстрів через пробіл: ", line)) return false;

    char names[5][24];
    int cnt = 0;
    bool bad = false;
    const char *p = line;
    for (;;) {
        while (*p == ' ' || *p == '\t') p++;
        if (!*p) break;
        char tok[LINE_SIZE];
        int len = 0;
        while (*p && *p != ' ' && *p != '\t') {
            if (len < LINE_SIZE - 1) tok[len++] = *p;
            p++;
        }
        tok[len] = '\0';
        if (!allLetters(tok, 1, 23)) bad = true;
        else if (cnt < 5) strcpy(names[cnt], tok);
        cnt++;
    }
    if (bad || cnt != n) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів.\n";
        return false;
    }
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (strcmp(names[i], names[j]) == 0) {
                cout << "Помилка: імена майстрів не повинні повторюватися.\n";
                return false;
            }

    Master *first = nullptr, *last = nullptr;
    for (int i = 0; i < n; i++) {
        Master *m = new Master;
        strcpy(m->name, names[i]);
        m->done = 0;
        m->revenue = fromKop(0);
        m->next = nullptr;
        if (last) last->next = m; else first = m;
        last = m;
    }
    last->next = first;     // замикаємо кільце
    st.turn = first;
    return true;
}

// Пункти меню
// 1. Додати замовлення
void cmdAdd(State &st) {
    Order o;
    memset(&o, 0, sizeof(o));
    char line[LINE_SIZE];

    if (!ask("Ім'я клієнта: ", line)) return;
    if (!allLetters(line, 1, 15)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return;
    }
    strcpy(o.client.name, line);

    if (!ask("Телефон (10 цифр): ", line)) return;
    if (!allDigits(line, 10, 10) || line[0] != '0') {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return;
    }
    strcpy(o.client.phone, line);

    if (!ask("Дата прийому (ДД.ММ.РРРР): ", line)) return;
    int dr = parseDate(line, o.date);
    if (dr == 1) {
        cout << "Помилка: дата має бути у форматі ДД.ММ.РРРР.\n";
        return;
    }
    if (dr == 2) {
        cout << "Помилка: некоректна дата.\n";
        return;
    }

    if (!ask("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ", line)) return;
    if (strcmp(line, "1") == 0) o.type = DeviceType::PHONE;
    else if (strcmp(line, "2") == 0) o.type = DeviceType::LAPTOP;
    else if (strcmp(line, "3") == 0) o.type = DeviceType::TV;
    else {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";
        return;
    }

    if (o.type == DeviceType::PHONE) {
        if (!ask("Останні 6 цифр IMEI: ", line)) return;
        if (!allDigits(line, 6, 6)) {
            cout << "Помилка: потрібно рівно 6 цифр.\n";
            return;
        }
        int v = 0;
        parseInteger(line, v);
        o.info.imei = v;
    } else if (o.type == DeviceType::LAPTOP) {
        if (!ask("Серійний номер (1-11 символів: великі латинські літери і цифри): ", line)) return;
        if (!validSerial(line)) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр.\n";
            return;
        }
        strcpy(o.info.serial, line);
    } else {
        if (!ask("Діагональ у дюймах (від 19 до 100): ", line)) return;
        int v = 0;
        if (parseInteger(line, v) != 1 || v < 19 || v > 100) {
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100.\n";
            return;
        }
        o.info.inches = v;
    }

    if (!ask("Опис несправності: ", line)) return;
    if (!validProblem(line)) {
        cout << "Помилка: опис має містити від 1 до 80 байтів.\n";
        return;
    }
    strcpy(o.problem, line);

    if (!ask("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ", line)) return;
    if (strcmp(line, "1") != 0 && strcmp(line, "2") != 0 && strcmp(line, "3") != 0) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return;
    }
    o.priority = line[0] - '0';

    if (!ask("Вартість (обернений польський запис): ", line)) return;
    if (!evalRPN(line, o.price)) return;

    o.id = st.nextId++;
    o.status = Status::WAITING;
    o.master[0] = '\0';

    OrderNode *node = appendNode(st.list, o);
    enqueue(st.queue, &node->data);
    pushAction(st.undo, ActionKind::ADD, node->data);

    cout << "Замовлення №" << o.id << " додано: вартість " << o.price
         << " грн, у черзі на ремонт: " << st.queue.size << ".\n";
}

// 2. Журнал замовлень
void cmdJournal(State &st) {
    if (!st.list.head) {
        cout << "Журнал порожній.\n";
        return;
    }
    const char *sep = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << sep << "\n";
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n";
    cout << sep << "\n";
    for (const OrderNode *p = st.list.head; p; p = p->next)
        cout << p->data << "\n";
    cout << sep << "\n";
    cout << "Усього замовлень: " << st.list.size << ", у черзі на ремонт: " << st.queue.size << "\n";
}

// 3. Видати замовлення майстру
void cmdAssign(State &st) {
    Order *o = dequeue(st.queue);
    if (!o) {
        cout << "Черга на ремонт порожня.\n";
        return;
    }
    Master *m = st.turn;
    st.turn = st.turn->next;
    o->status = Status::REPAIR;
    strcpy(o->master, m->name);
    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority
         << ") передано майстру " << m->name << ".\n";
    cout << "Несправність: " << o->problem << "\n";
    cout << "У черзі залишилось: " << st.queue.size << "\n";
}

// зчитує номер замовлення; повертає 0 - скасовано/помилка, 1 - вузол знайдено, 2 - не знайдено
static int readOrderNode(State &st, OrderNode *&node) {
    char line[LINE_SIZE];
    node = nullptr;
    if (!ask("Номер замовлення: ", line)) return 0;
    int id = 0;
    int r = parseInteger(line, id);
    if (r == 0) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return 0;
    }
    if (r == 2 || !(node = findById(st.list, id))) {
        node = nullptr;
        if (r == 2) cout << "Замовлення №" << line << " не знайдено.\n";
        else cout << "Замовлення №" << id << " не знайдено.\n";
        return 0;
    }
    return 1;
}

// 4. Завершити ремонт
void cmdFinish(State &st) {
    OrderNode *n;
    if (!readOrderNode(st, n)) return;
    if (n->data.status == Status::WAITING) {
        cout << "Замовлення №" << n->data.id << " ще не передано майстру.\n";
        return;
    }
    if (n->data.status == Status::DONE) {
        cout << "Замовлення №" << n->data.id << " уже завершено.\n";
        return;
    }
    n->data.status = Status::DONE;
    Master *m = findMaster(st.turn, n->data.master);
    m->done++;
    m->revenue = m->revenue + n->data.price;
    cout << "Ремонт замовлення №" << n->data.id << " завершено. Майстер " << m->name
         << ": виконано " << m->done << ", виручка " << m->revenue << " грн.\n";
}

// 5. Видалити замовлення
void cmdDelete(State &st) {
    OrderNode *n;
    if (!readOrderNode(st, n)) return;
    if (n->data.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return;
    }
    int id = n->data.id;
    pushAction(st.undo, ActionKind::REMOVE, n->data);
    removeFromQueue(st.queue, &n->data);
    removeNode(st.list, n);
    cout << "Замовлення №" << id << " видалено. У журналі: " << st.list.size
         << ", у черзі: " << st.queue.size << ".\n";
}

// 6. Скасувати останню дію
void cmdUndo(State &st) {
    Action *a = popAction(st.undo);
    if (!a) {
        cout << "Немає дій для скасування.\n";
        return;
    }
    int id = a->order.id;
    if (a->kind == ActionKind::ADD) {
        OrderNode *n = findById(st.list, id);
        if (!n) {
            cout << "Замовлення №" << id << " не знайдено в журналі.\n";
        } else if (n->data.status == Status::WAITING) {
            removeFromQueue(st.queue, &n->data);
            removeNode(st.list, n);
            cout << "Додавання замовлення №" << id << " скасовано: замовлення вилучено.\n";
        } else {
            cout << "Додавання замовлення №" << id
                 << " скасувати неможливо: його вже передано майстру.\n";
        }
    } else {
        OrderNode *n = appendNode(st.list, a->order);
        enqueue(st.queue, &n->data);
        cout << "Скасовано видалення замовлення №" << id
             << ": його повернуто в кінець журналу і в чергу.\n";
    }
    delete a;
}

// Порядок у звіті: спадання вартості, за рівної вартості — зростання номера
static bool goesBefore(const Order *a, const Order *b) {
    if (b->price < a->price) return true;
    if (a->price < b->price) return false;
    return a->id < b->id;
}

// Сортування вставками масиву вказівників
static void sortOrders(Order **arr, int n) {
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

// 7. Звіт
void cmdReport(State &st) {
    if (!st.list.head) {
        cout << "Журнал порожній.\n";
        return;
    }
    int n = st.list.size;
    Order **arr = new Order *[n];
    int i = 0;
    for (OrderNode *p = st.list.head; p; p = p->next) arr[i++] = &p->data;
    sortOrders(arr, n);

    cout << "Замовлення за вартістю:\n";
    for (i = 0; i < n; i++) {
        char price[48], row[160];
        sprintf(price, "%d.%02d", arr[i]->price.hrn, arr[i]->price.kop);
        sprintf(row, "  №%d %10s грн  %s", arr[i]->id, price, statusName(arr[i]->status));
        cout << row << "\n";
    }
    cout << "Різниця між найдорожчим і найдешевшим: "
         << (arr[0]->price - arr[n - 1]->price) << " грн\n";
    delete[] arr;

    cout << "Виручка за завершеними ремонтами: " << revenue(st.list.head) << " грн\n";

    cout << "Майстри, починаючи з наступного в черзі:\n";
    Master *m = st.turn;
    do {
        char row[200];
        sprintf(row, "  %-12s виконано: %d, виручка: ", m->name, m->done);
        cout << row << m->revenue << " грн\n";
        m = m->next;
    } while (m != st.turn);
}

// 8. Розвернути журнал
void cmdReverse(State &st) {
    if (!st.list.head) {
        cout << "Журнал порожній.\n";
        return;
    }
    reverseList(st.list);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << st.list.head->data.id
         << ", останнім №" << st.list.tail->data.id << ".\n";
}

static void printMenu() {
    cout << "\n Сервісний центр \n"
         << "1. Додати замовлення\n"
         << "2. Журнал замовлень\n"
         << "3. Видати замовлення майстру\n"
         << "4. Завершити ремонт\n"
         << "5. Видалити замовлення\n"
         << "6. Скасувати останню дію\n"
         << "7. Звіт\n"
         << "8. Розвернути журнал\n"
         << "0. Вийти\n";
}

// Звільнення всієї пам'яті
void freeAll(State &st) {
    freeList(st.list);
    freeQueue(st.queue);
    freeActions(st.undo);
    freeRing(st.turn);
}

int main() {
    State st;
    initList(st.list);
    st.queue.head = nullptr;
    st.queue.size = 0;
    st.turn = nullptr;
    st.undo = nullptr;
    st.nextId = 101;

    if (!setupMasters(st)) {
        freeAll(st);
        return 1;
    }

    char line[LINE_SIZE];
    for (;;) {
        printMenu();
        if (!ask("Ваш вибір: ", line)) {
            cout << "\n";
            break;
        }
        int choice = 0;
        int r = parseInteger(line, choice);
        if (r == 0) {
            cout << "Помилка: введіть номер пункту меню.\n";
            continue;
        }
        if (r == 2 || choice < 0 || choice > 8) {
            cout << "Помилка: пункту " << line << " немає в меню.\n";
            continue;
        }
        if (choice == 0) break;
        switch (choice) {
            case 1: cmdAdd(st); break;
            case 2: cmdJournal(st); break;
            case 3: cmdAssign(st); break;
            case 4: cmdFinish(st); break;
            case 5: cmdDelete(st); break;
            case 6: cmdUndo(st); break;
            case 7: cmdReport(st); break;
            case 8: cmdReverse(st); break;
        }
        if (g_eof) {
            cout << "\n";
            break;
        }
    }

    freeAll(st);
    return 0;
}