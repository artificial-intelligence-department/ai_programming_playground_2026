
#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;

enum class DeviceType {
    PHONE = 1,
    LAPTOP,
    TV
};

enum class Status {
    WAITING,
    REPAIR,
    DONE
};

enum class ActionKind {
    ADD,
    REMOVE
};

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
    Money value;
    NumNode *next;
};
struct NumStack {
    NumNode *top;
    int size;
};

struct App {
    OrderList journal;
    PQueue queue;
    Master *nextMaster;
    Action *history;
    int nextId;
    bool inputEnded;
};

const long long MAX_KOP = 10000000;  // 100000.00 грн у копійках

static long long toKop(const Money &m) { return (long long)m.hrn * 100 + m.kop; }
static Money fromKop(long long k) {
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
    char buf[32];
    snprintf(buf, sizeof buf, "%d.%02d", m.hrn, m.kop);
    return os << buf;
}

static const char *statusName(Status s) {
    switch (s) {
        case Status::WAITING:
            return "WAITING";
        case Status::REPAIR:
            return "REPAIR";
        default:
            return "DONE";
    }
}

ostream &operator<<(ostream &os, const Order &o) {
    char details[40], price[32], row[256];
    const char *type;
    switch (o.type) {
        case DeviceType::PHONE:
            type = "PHONE";
            snprintf(details, sizeof details, "IMEI %06d", o.info.imei);
            break;
        case DeviceType::LAPTOP:
            type = "LAPTOP";
            snprintf(details, sizeof details, "SN %s", o.info.serial);
            break;
        default:
            type = "TV";
            snprintf(details, sizeof details, "%d inch", o.info.inches);
            break;
    }
    snprintf(price, sizeof price, "%d.%02d", o.price.hrn, o.price.kop);
    snprintf(row, sizeof row, "| %3d | %-15s | %-10s | %02d.%02d.%04d | %-6s | %-14s | %2d | %-7s | %9s |",
             o.id, o.client.name, o.client.phone, o.date.day, o.date.month, o.date.year,
             type, details, o.priority, statusName(o.status), price);
    return os << row;
}

enum class ReadResult {
    OK,
    END,
    TOO_LONG
};
const int LINE_LEN = 1024;

static void trimLine(char *s) {
    int len = (int)strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) s[--len] = '\0';
    int start = 0;
    while (s[start] && isspace((unsigned char)s[start])) start++;
    if (start > 0) memmove(s, s + start, strlen(s + start) + 1);
}

static ReadResult readLine(char *buf) {
    cin.getline(buf, LINE_LEN);
    if (cin.fail()) {
        if (cin.gcount() == 0) {  // кінець вводу
            buf[0] = '\0';
            return ReadResult::END;
        }
        cin.clear();  // рядок задовгий: пропускаємо його залишок
        cin.ignore(2147483647, '\n');
        buf[0] = '\0';
        return ReadResult::TOO_LONG;
    }
    trimLine(buf);
    return ReadResult::OK;
}

static int ask(App &app, const char *prompt, char *buf) {
    cout << prompt;
    ReadResult r = readLine(buf);
    if (r == ReadResult::END) {
        cout << endl;
        app.inputEnded = true;
        return -1;
    }
    if (r == ReadResult::TOO_LONG) {
        cout << "Помилка: рядок занадто довгий." << endl;
        return 0;
    }
    return 1;
}

static bool allDigits(const char *s) {
    if (!*s) return false;
    for (; *s; s++)
        if (!isdigit((unsigned char)*s)) return false;
    return true;
}

static bool parseInt(const char *s, int &value) {
    const char *p = s;
    bool neg = false;
    if (*p == '-' || *p == '+') {
        neg = (*p == '-');
        p++;
    }
    if (!allDigits(p) || strlen(p) > 9) return false;
    long long v = 0;
    for (; *p; p++) v = v * 10 + (*p - '0');
    value = (int)(neg ? -v : v);
    return true;
}

static bool validWord(const char *s, size_t maxLen) {
    size_t len = strlen(s);
    if (len < 1 || len > maxLen) return false;
    for (size_t i = 0; i < len; i++)
        if (!isalpha((unsigned char)s[i])) return false;
    return true;
}

static bool validPhone(const char *s) {
    return strlen(s) == 10 && allDigits(s) && s[0] == '0';
}

static bool leapYear(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

static int parseDate(const char *s, Date &d) {
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.') return 1;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit((unsigned char)s[i])) return 1;
    }
    d.day = (s[0] - '0') * 10 + (s[1] - '0');
    d.month = (s[3] - '0') * 10 + (s[4] - '0');
    d.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
    if (d.year < 2000 || d.year > 2099 || d.month < 1 || d.month > 12 || d.day < 1) return 2;
    static const int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = days[d.month - 1];
    if (d.month == 2 && leapYear(d.year)) maxDay = 29;
    return d.day > maxDay ? 2 : 0;
}

static bool validSerial(const char *s) {
    size_t len = strlen(s);
    if (len < 1 || len > 11) return false;
    for (size_t i = 0; i < len; i++) {
        unsigned char c = (unsigned char)s[i];
        bool upper = (c >= 'A' && c <= 'Z');
        if (!upper && !isdigit(c)) return false;
    }
    return true;
}


static void numPush(NumStack &st, const Money &m) {
    NumNode *n = new NumNode;
    n->value = m;
    n->next = st.top;
    st.top = n;
    st.size++;
}

static Money numPop(NumStack &st) {
    NumNode *n = st.top;
    Money m = n->value;
    st.top = n->next;
    st.size--;
    delete n;
    return m;
}

static void numClear(NumStack &st) {
    while (st.top) numPop(st);
}

static int parseNumber(const char *tok, Money &m) {
    int len = (int)strlen(tok);
    int dot = -1;
    for (int i = 0; i < len; i++) {
        if (tok[i] == '.') {
            if (dot != -1) return 1;
            dot = i;
        } else if (!isdigit((unsigned char)tok[i])) {
            return 1;
        }
    }
    int intDigits = (dot == -1) ? len : dot;
    int fracDigits = (dot == -1) ? 0 : len - dot - 1;
    if (intDigits < 1 || (dot != -1 && (fracDigits < 1 || fracDigits > 2))) return 1;
    if (intDigits > 6) return 2;
    long long hrn = 0;
    for (int i = 0; i < intDigits; i++) hrn = hrn * 10 + (tok[i] - '0');
    int kop = 0;
    if (fracDigits >= 1) kop = (tok[dot + 1] - '0') * 10;
    if (fracDigits == 2) kop += tok[dot + 2] - '0';
    m.hrn = (int)hrn;
    m.kop = kop;
    return toKop(m) > MAX_KOP ? 2 : 0;
}

static bool rpnError(NumStack &st, const char *text) {
    cout << "Помилка у виразі: " << text << endl;
    numClear(st);
    return false;
}

bool evalRPN(const char *expr, Money &res) {
    NumStack st;
    st.top = NULL;
    st.size = 0;
    int tokens = 0;
    const char *p = expr;
    while (*p) {
        while (*p && isspace((unsigned char)*p)) p++;
        if (!*p) break;
        const char *start = p;
        while (*p && !isspace((unsigned char)*p)) p++;
        int len = (int)(p - start);
        char tok[64];
        int copyLen = len < 63 ? len : 63;
        memcpy(tok, start, copyLen);
        tok[copyLen] = '\0';
        tokens++;

        bool isOp = (len == 1 && (tok[0] == '+' || tok[0] == '-' || tok[0] == '*'));
        if (isOp) {
            if (st.size < 2) {
                char msg[96];
                snprintf(msg, sizeof msg, "для операції «%c» бракує чисел.", tok[0]);
                return rpnError(st, msg);
            }
            Money b = numPop(st);
            Money a = numPop(st);
            Money r;
            if (tok[0] == '+') {
                r = a + b;
            } else if (tok[0] == '-') {
                if (a < b) return rpnError(st, "проміжний результат від'ємний.");
                r = a - b;
            } else {
                if (b.kop != 0 || b.hrn < 1 || b.hrn > 100)
                    return rpnError(st, "множник має бути цілим числом від 1 до 100.");
                r = a * b.hrn;
            }
            if (toKop(r) > MAX_KOP) return rpnError(st, "сума перевищує 100000.00 грн.");
            numPush(st, r);
        } else {
            Money m;
            int code = (len > 63) ? 1 : parseNumber(tok, m);
            if (code == 1) {
                char msg[160];
                snprintf(msg, sizeof msg, "«%s» не є числом або операцією.", tok);
                return rpnError(st, msg);
            }
            if (code == 2) return rpnError(st, "сума перевищує 100000.00 грн.");
            numPush(st, m);
        }
    }
    if (tokens == 0) return rpnError(st, "порожній вираз.");
    if (st.size != 1) {
        char msg[96];
        snprintf(msg, sizeof msg, "у стеку залишилось чисел: %d, а має бути одне.", st.size);
        return rpnError(st, msg);
    }
    Money result = numPop(st);
    if (toKop(result) == 0) return rpnError(st, "кінцева вартість має бути більшою за 0.00 грн.");
    res = result;
    return true;
}

static void journalInit(OrderList &l) {
    l.head = NULL;
    l.tail = NULL;
    l.size = 0;
}

static OrderNode *journalAppend(OrderList &l, const Order &o) {
    OrderNode *n = new OrderNode;
    n->order = o;
    n->prev = l.tail;
    n->next = NULL;
    if (l.tail) l.tail->next = n;
    else l.head = n;
    l.tail = n;
    l.size++;
    return n;
}

OrderNode *findById(const OrderList &list, int id) {
    for (OrderNode *p = list.head; p; p = p->next)
        if (p->order.id == id) return p;
    return NULL;
}

static void journalRemove(OrderList &l, OrderNode *n) {
    if (n->prev) n->prev->next = n->next;
    else l.head = n->next;
    if (n->next) n->next->prev = n->prev;
    else l.tail = n->prev;
    delete n;
    l.size--;
}

static void journalReverse(OrderList &l) {
    OrderNode *p = l.head;
    while (p) {
        OrderNode *nxt = p->next;
        p->next = p->prev;
        p->prev = nxt;
        p = nxt;
    }
    OrderNode *t = l.head;
    l.head = l.tail;
    l.tail = t;
}

static void journalFree(OrderList &l) {
    OrderNode *p = l.head;
    while (p) {
        OrderNode *nxt = p->next;
        delete p;
        p = nxt;
    }
    journalInit(l);
}

Money revenue(const OrderNode *p) {
    if (!p) {
        Money zero = {0, 0};
        return zero;
    }
    Money rest = revenue(p->next);
    if (p->order.status == Status::DONE) return p->order.price + rest;
    return rest;
}

static void queueInit(PQueue &q) {
    q.head = NULL;
    q.size = 0;
}

static void queuePush(PQueue &q, Order *o) {
    QNode *n = new QNode;
    n->order = o;
    n->next = NULL;
    if (!q.head || q.head->order->priority < o->priority) {
        n->next = q.head;
        q.head = n;
    } else {
        QNode *p = q.head;
        while (p->next && p->next->order->priority >= o->priority) p = p->next;
        n->next = p->next;
        p->next = n;
    }
    q.size++;
}

static Order *queuePop(PQueue &q) {
    if (!q.head) return NULL;
    QNode *n = q.head;
    Order *o = n->order;
    q.head = n->next;
    delete n;
    q.size--;
    return o;
}

static void queueRemove(PQueue &q, const Order *o) {
    QNode *prev = NULL;
    for (QNode *p = q.head; p; prev = p, p = p->next) {
        if (p->order == o) {
            if (prev) prev->next = p->next;
            else q.head = p->next;
            delete p;
            q.size--;
            return;
        }
    }
}

static void queueFree(PQueue &q) {
    while (q.head) queuePop(q);
}

static void historyPush(App &app, ActionKind kind, const Order &o) {
    Action *a = new Action;
    a->kind = kind;
    a->order = o;
    a->next = app.history;
    app.history = a;
}

static bool historyPop(App &app, Action &out) {
    if (!app.history) return false;
    Action *a = app.history;
    out.kind = a->kind;
    out.order = a->order;
    out.next = NULL;
    app.history = a->next;
    delete a;
    return true;
}

static void historyFree(App &app) {
    Action dummy;
    while (historyPop(app, dummy)) {}
}

static Master *mastersCreate(char names[][24], int n) {
    Master *first = NULL, *last = NULL;
    for (int i = 0; i < n; i++) {
        Master *m = new Master;
        strcpy(m->name, names[i]);
        m->done = 0;
        m->revenue.hrn = 0;
        m->revenue.kop = 0;
        m->next = NULL;
        if (last) last->next = m;
        else first = m;
        last = m;
    }
    last->next = first;
    return first;
}

static Master *findMaster(Master *start, const char *name) {
    Master *p = start;
    do {
        if (strcmp(p->name, name) == 0) return p;
        p = p->next;
    } while (p != start);
    return NULL;
}

static void mastersFree(Master *start) {
    if (!start) return;
    Master *p = start->next;
    while (p != start) {
        Master *nxt = p->next;
        delete p;
        p = nxt;
    }
    delete start;
}

static void menuAdd(App &app) {
    Order o;
    memset(&o, 0, sizeof o);
    char buf[LINE_LEN];
    int r;

    r = ask(app, "Ім'я клієнта: ", buf);
    if (r != 1) return;
    if (!validWord(buf, 15)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
        return;
    }
    strcpy(o.client.name, buf);

    r = ask(app, "Телефон (10 цифр): ", buf);
    if (r != 1) return;
    if (!validPhone(buf)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
        return;
    }
    strcpy(o.client.phone, buf);

    r = ask(app, "Дата прийому (ДД.ММ.РРРР): ", buf);
    if (r != 1) return;
    int dc = parseDate(buf, o.date);
    if (dc == 1) {
        cout << "Помилка: формат дати має бути ДД.ММ.РРРР." << endl;
        return;
    }
    if (dc == 2) {
        cout << "Помилка: некоректна дата." << endl;
        return;
    }

    r = ask(app, "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ", buf);
    if (r != 1) return;
    int t;
    if (!parseInt(buf, t) || t < 1 || t > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3." << endl;
        return;
    }
    o.type = (DeviceType)t;

    if (o.type == DeviceType::PHONE) {
        r = ask(app, "Останні 6 цифр IMEI: ", buf);
        if (r != 1) return;
        if (strlen(buf) != 6 || !allDigits(buf)) {
            cout << "Помилка: потрібно рівно 6 цифр." << endl;
            return;
        }
        int imei = 0;
        for (int i = 0; i < 6; i++) imei = imei * 10 + (buf[i] - '0');
        o.info.imei = imei;
    } else if (o.type == DeviceType::LAPTOP) {
        r = ask(app, "Серійний номер (до 11 великих латинських літер і цифр): ", buf);
        if (r != 1) return;
        if (!validSerial(buf)) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр." << endl;
            return;
        }
        strcpy(o.info.serial, buf);
    } else {
        r = ask(app, "Діагональ у дюймах (від 19 до 100): ", buf);
        if (r != 1) return;
        int inches;
        if (!parseInt(buf, inches) || inches < 19 || inches > 100) {
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100." << endl;
            return;
        }
        o.info.inches = inches;
    }

    r = ask(app, "Опис несправності: ", buf);
    if (r != 1) return;
    if (strlen(buf) < 1 || strlen(buf) > 80) {
        cout << "Помилка: опис має містити від 1 до 80 байтів." << endl;
        return;
    }
    strcpy(o.problem, buf);

    r = ask(app, "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ", buf);
    if (r != 1) return;
    int pr;
    if (!parseInt(buf, pr) || pr < 1 || pr > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl;
        return;
    }
    o.priority = pr;

    r = ask(app, "Вартість (обернений польський запис): ", buf);
    if (r != 1) return;
    if (!evalRPN(buf, o.price)) return;  // повідомлення виводить evalRPN

    o.id = app.nextId++;
    o.status = Status::WAITING;
    o.master[0] = '\0';
    OrderNode *n = journalAppend(app.journal, o);
    queuePush(app.queue, &n->order);
    historyPush(app, ActionKind::ADD, n->order);
    cout << "Замовлення №" << o.id << " додано: вартість " << o.price
         << " грн, у черзі на ремонт: " << app.queue.size << "." << endl;
}

static void menuJournal(App &app) {
    if (!app.journal.head) {
        cout << "Журнал порожній." << endl;
        return;
    }
    const char *border = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << border << endl;
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |" << endl;
    cout << border << endl;
    for (const OrderNode *p = app.journal.head; p; p = p->next) cout << p->order << endl;
    cout << border << endl;
    cout << "Усього замовлень: " << app.journal.size << ", у черзі на ремонт: " << app.queue.size << endl;
}

static void menuAssign(App &app) {
    Order *o = queuePop(app.queue);
    if (!o) {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }
    Master *m = app.nextMaster;
    app.nextMaster = m->next;
    o->status = Status::REPAIR;
    strcpy(o->master, m->name);
    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority << ") передано майстру "
         << m->name << "." << endl;
    cout << "Несправність: " << o->problem << endl;
    cout << "У черзі залишилось: " << app.queue.size << endl;
}

static void menuFinish(App &app) {
    char buf[LINE_LEN];
    if (ask(app, "Номер замовлення: ", buf) != 1) return;
    int id;
    if (!parseInt(buf, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }
    OrderNode *n = findById(app.journal, id);
    if (!n) {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (n->order.status == Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру." << endl;
        return;
    }
    if (n->order.status == Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено." << endl;
        return;
    }
    n->order.status = Status::DONE;
    Master *m = findMaster(app.nextMaster, n->order.master);
    m->done++;
    m->revenue = m->revenue + n->order.price;
    cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name
         << ": виконано " << m->done << ", виручка " << m->revenue << " грн." << endl;
}

static void menuRemove(App &app) {
    char buf[LINE_LEN];
    if (ask(app, "Номер замовлення: ", buf) != 1) return;
    int id;
    if (!parseInt(buf, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }
    OrderNode *n = findById(app.journal, id);
    if (!n) {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (n->order.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }
    Order copy = n->order;
    queueRemove(app.queue, &n->order);
    journalRemove(app.journal, n);
    historyPush(app, ActionKind::REMOVE, copy);
    cout << "Замовлення №" << id << " видалено. У журналі: " << app.journal.size
         << ", у черзі: " << app.queue.size << "." << endl;
}

static void menuUndo(App &app) {
    Action a;
    if (!historyPop(app, a)) {
        cout << "Немає дій для скасування." << endl;
        return;
    }
    int id = a.order.id;
    if (a.kind == ActionKind::ADD) {
        OrderNode *n = findById(app.journal, id);
        if (n && n->order.status == Status::WAITING) {
            queueRemove(app.queue, &n->order);
            journalRemove(app.journal, n);
            cout << "Скасовано додавання замовлення №" << id
                 << ": його вилучено з журналу і черги." << endl;
        } else {
            cout << "Додавання замовлення №" << id
                 << " скасувати неможливо: його вже передано майстру." << endl;
        }
    } else {
        OrderNode *n = journalAppend(app.journal, a.order);
        queuePush(app.queue, &n->order);
        cout << "Скасовано видалення замовлення №" << id
             << ": його повернуто в кінець журналу і в чергу." << endl;
    }
}

static bool reportBefore(const Order *a, const Order *b) {
    if (b->price < a->price) return true;
    if (a->price < b->price) return false;
    return a->id < b->id;
}

static void menuReport(App &app) {
    int n = app.journal.size;
    if (n == 0) {
        cout << "Журнал порожній." << endl;
        return;
    }
    Order **arr = new Order *[n];
    int i = 0;
    for (OrderNode *p = app.journal.head; p; p = p->next) arr[i++] = &p->order;

    for (int k = 1; k < n; k++) {
        Order *cur = arr[k];
        int j = k - 1;
        while (j >= 0 && reportBefore(cur, arr[j])) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = cur;
    }

    cout << "Замовлення за вартістю:" << endl;
    for (int k = 0; k < n; k++) {
        char price[32], line[128];
        snprintf(price, sizeof price, "%d.%02d", arr[k]->price.hrn, arr[k]->price.kop);
        snprintf(line, sizeof line, "  №%-3d%11s грн  %s", arr[k]->id, price, statusName(arr[k]->status));
        cout << line << endl;
    }
    cout << "Різниця між найдорожчим і найдешевшим: " << (arr[0]->price - arr[n - 1]->price) << " грн" << endl;
    cout << "Виручка за завершеними ремонтами: " << revenue(app.journal.head) << " грн" << endl;
    delete[] arr;

    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    Master *m = app.nextMaster;
    do {
        char line[160];
        snprintf(line, sizeof line, "  %-12s виконано: %d, виручка: %d.%02d грн", m->name, m->done,
                 m->revenue.hrn, m->revenue.kop);
        cout << line << endl;
        m = m->next;
    } while (m != app.nextMaster);
}

static void menuReverse(App &app) {
    if (!app.journal.head) {
        cout << "Журнал порожній." << endl;
        return;
    }
    journalReverse(app.journal);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << app.journal.head->order.id
         << ", останнім №" << app.journal.tail->order.id << "." << endl;
}

static void printMenu() {
    cout << endl
         << "=== Сервісний центр ===" << endl
         << "1. Додати замовлення" << endl
         << "2. Журнал замовлень" << endl
         << "3. Видати замовлення майстру" << endl
         << "4. Завершити ремонт" << endl
         << "5. Видалити замовлення" << endl
         << "6. Скасувати останню дію" << endl
         << "7. Звіт" << endl
         << "8. Розвернути журнал" << endl
         << "0. Вийти" << endl;
}
static Master *readMasters() {
    char buf[LINE_LEN];
    cout << "Кількість майстрів (від 1 до 5): ";
    ReadResult r = readLine(buf);
    int n;
    if (r != ReadResult::OK || !parseInt(buf, n) || n < 1 || n > 5) {
        if (r == ReadResult::END) cout << endl;
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5." << endl;
        return NULL;
    }

    cout << "Імена майстрів через пробіл: ";
    r = readLine(buf);
    if (r == ReadResult::END) cout << endl;

    char names[5][24];
    int count = 0;
    bool ok = (r == ReadResult::OK);
    const char *p = buf;
    while (ok && *p) {
        while (*p && isspace((unsigned char)*p)) p++;
        if (!*p) break;
        const char *start = p;
        while (*p && !isspace((unsigned char)*p)) p++;
        size_t len = (size_t)(p - start);
        if (count >= n || len > 23) {
            ok = false;
            break;
        }
        char word[24];
        memcpy(word, start, len);
        word[len] = '\0';
        if (!validWord(word, 23)) {
            ok = false;
            break;
        }
        strcpy(names[count++], word);
    }
    if (!ok || count != n) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів." << endl;
        return NULL;
    }
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (strcmp(names[i], names[j]) == 0) {
                cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
                return NULL;
            }
    return mastersCreate(names, n);
}

int main() {
    App app;
    journalInit(app.journal);
    queueInit(app.queue);
    app.history = NULL;
    app.nextId = 101;
    app.inputEnded = false;
    app.nextMaster = readMasters();
    if (!app.nextMaster) return 1;

    char buf[LINE_LEN];
    while (!app.inputEnded) {
        printMenu();
        cout << "Ваш вибір: ";
        ReadResult r = readLine(buf);
        if (r == ReadResult::END) {
            cout << endl;
            break;
        }
        int choice;
        if (r == ReadResult::TOO_LONG || !parseInt(buf, choice)) {
            cout << "Помилка: введіть номер пункту меню." << endl;
            continue;
        }
        if (choice == 0) {
            cout << "До побачення." << endl;
            break;
        }
        switch (choice) {
            case 1:
                menuAdd(app);
                break;
            case 2:
                menuJournal(app);
                break;
            case 3:
                menuAssign(app);
                break;
            case 4:
                menuFinish(app);
                break;
            case 5:
                menuRemove(app);
                break;
            case 6:
                menuUndo(app);
                break;
            case 7:
                menuReport(app);
                break;
            case 8:
                menuReverse(app);
                break;
            default:
                cout << "Помилка: пункту " << buf << " немає в меню." << endl;
                break;
        }
    }
    queueFree(app.queue);
    journalFree(app.journal);
    historyFree(app);
    mastersFree(app.nextMaster);
    return 0;
}