
// Епік 6. Практичне завдання: Сервісний центр - черга ремонтів
// Onyshko Daniel
// ШІ-14
#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;

const long long MAX_KOP = 10000000; // 100000.00 грн у копійках

// ---------- переліки, об'єднання і прості структури ----------
enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionKind { ADD, REMOVE };

struct Money { int hrn; int kop; };
struct Date { int day; int month; int year; };
struct Client { char name[16]; char phone[11]; };

// яке поле заповнене, визначає тип пристрою в замовленні
union DeviceInfo { int imei; char serial[12]; int inches; };

struct Order
{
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

struct OrderNode { Order data; OrderNode *prev; OrderNode *next; };      // журнал
struct OrderList { OrderNode *head; OrderNode *tail; int size; };
struct QNode { Order *order; QNode *next; };                             // пріоритетна черга
struct PQueue { QNode *head; int size; };
struct Master { char name[24]; int repairs; Money revenue; Master *next; }; // кільце майстрів
struct Action { ActionKind kind; Order order; Action *next; };           // стек дій
struct NumNode { Money value; NumNode *next; };                          // стек чисел для RPN

struct App
{
    OrderList journal;
    PQueue queue;
    Action *undo;
    Master *ring;
    Master *nextMaster;
    int nextId;
};

bool g_eof = false; // кінець вводу

long long toKop(const Money &m) { return (long long)m.hrn * 100 + m.kop; }

Money fromKop(long long k)
{
    Money m;
    m.hrn = (int)(k / 100);
    m.kop = (int)(k % 100);
    return m;
}

Money operator+(const Money &a, const Money &b) { return fromKop(toKop(a) + toKop(b)); }
Money operator-(const Money &a, const Money &b) { return fromKop(toKop(a) - toKop(b)); }
Money operator*(const Money &a, int k) { return fromKop(toKop(a) * k); }
bool operator<(const Money &a, const Money &b) { return toKop(a) < toKop(b); }

ostream &operator<<(ostream &os, const Money &m)
{
    char buf[32];
    snprintf(buf, sizeof(buf), "%d.%02d", m.hrn, m.kop);
    return os << buf;
}

const char *typeName(DeviceType t)
{
    if (t == DeviceType::PHONE) return "PHONE";
    if (t == DeviceType::LAPTOP) return "LAPTOP";
    return "TV";
}

const char *statusName(Status s)
{
    if (s == Status::WAITING) return "WAITING";
    if (s == Status::REPAIR) return "REPAIR";
    return "DONE";
}

ostream &operator<<(ostream &os, const Order &o)
{
    char details[32];
    if (o.type == DeviceType::PHONE)
        snprintf(details, sizeof(details), "IMEI %06d", o.info.imei);
    else if (o.type == DeviceType::LAPTOP)
        snprintf(details, sizeof(details), "SN %s", o.info.serial);
    else
        snprintf(details, sizeof(details), "%d inch", o.info.inches);

    char price[32];
    snprintf(price, sizeof(price), "%d.%02d", o.price.hrn, o.price.kop);

    char row[256];
    snprintf(row, sizeof(row), "| %-4d | %-15s | %-10s | %02d.%02d.%04d | %-6s | %-13s | %-2d | %-7s | %9s |",
             o.id, o.client.name, o.client.phone, o.date.day, o.date.month, o.date.year,
             typeName(o.type), details, o.priority, statusName(o.status), price);
    return os << row;
}

bool lastTooLong = false;

// читає рядок через cin.getline; false, якщо кінець вводу
bool readLine(const char *prompt, char *buf, int size)
{
    cout << prompt;
    lastTooLong = false;
    cin.getline(buf, size);
    if (cin.eof() && cin.gcount() == 0)
    {
        g_eof = true;
        cout << endl;
        return false;
    }
    if (cin.fail())
    {
        // рядок довший за буфер
        cin.clear();
        cin.ignore(100000, '\n');
        lastTooLong = true;
        buf[0] = '\0';
    }
    int len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\r')
        buf[len - 1] = '\0';
    return true;
}

bool allDigits(const char *s)
{
    if (s[0] == '\0') return false;
    for (int i = 0; s[i] != '\0'; i++)
        if (!isdigit((unsigned char)s[i])) return false;
    return true;
}

bool allLatin(const char *s)
{
    if (s[0] == '\0') return false;
    for (int i = 0; s[i] != '\0'; i++)
        if (!isalpha((unsigned char)s[i])) return false;
    return true;
}

// перетворення рядка з цифр у число
int toInt(const char *s)
{
    int v = 0;
    for (int i = 0; s[i] != '\0'; i++) v = v * 10 + (s[i] - '0');
    return v;
}

bool isLeap(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

int daysInMonth(int m, int y)
{
    int d[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m == 2 && isLeap(y)) return 29;
    return d[m - 1];
}

// 0 - все добре, 1 - помилка формату, 2 - неіснуюча дата
int parseDate(const char *s, Date &d)
{
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.') return 1;
    for (int i = 0; i < 10; i++)
        if (i != 2 && i != 5 && !isdigit((unsigned char)s[i])) return 1;
    d.day = (s[0] - '0') * 10 + (s[1] - '0');
    d.month = (s[3] - '0') * 10 + (s[4] - '0');
    d.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
    if (d.year < 2000 || d.year > 2099) return 2;
    if (d.month < 1 || d.month > 12) return 2;
    if (d.day < 1 || d.day > daysInMonth(d.month, d.year)) return 2;
    return 0;
}

void numPush(NumNode *&top, const Money &v)
{
    NumNode *n = new NumNode;
    n->value = v;
    n->next = top;
    top = n;
}

Money numPop(NumNode *&top)
{
    NumNode *n = top;
    Money v = n->value;
    top = n->next;
    delete n;
    return v;
}

int numCount(const NumNode *top)
{
    int c = 0;
    while (top != NULL) { c++; top = top->next; }
    return c;
}

void numClear(NumNode *&top)
{
    while (top != NULL) numPop(top);
}

// 0 - число, 1 - не число, 2 - більше за межу
int parseMoney(const char *tok, Money &m)
{
    int i = 0, intDigits = 0, fracDigits = 0;
    long long hrn = 0, frac = 0;
    while (isdigit((unsigned char)tok[i])) { hrn = hrn * 10 + (tok[i] - '0'); i++; intDigits++; }
    if (intDigits == 0 || intDigits > 6) return 1;
    if (tok[i] == '.')
    {
        i++;
        while (isdigit((unsigned char)tok[i])) { frac = frac * 10 + (tok[i] - '0'); i++; fracDigits++; }
        if (fracDigits == 0 || fracDigits > 2) return 1;
        if (fracDigits == 1) frac *= 10;
    }
    if (tok[i] != '\0') return 1;
    long long kop = hrn * 100 + frac;
    if (kop > MAX_KOP) return 2;
    m = fromKop(kop);
    return 0;
}

void exprError(const char *msg)
{
    cout << "Помилка у виразі: " << msg << endl;
}

// обчислення виразу в оберненому польському записі
bool evalRPN(const char *expr, Money &res)
{
    NumNode *top = NULL;
    int i = 0, tokens = 0;
    char msg[160];

    while (true)
    {
        while (expr[i] != '\0' && isspace((unsigned char)expr[i])) i++;
        if (expr[i] == '\0') break;

        char tok[64];
        int len = 0;
        while (expr[i] != '\0' && !isspace((unsigned char)expr[i]))
        {
            if (len < 63) tok[len] = expr[i];
            len++;
            i++;
        }
        bool tooLong = len > 63;
        tok[tooLong ? 63 : len] = '\0';
        tokens++;

        if (!tooLong && len == 1 && (tok[0] == '+' || tok[0] == '-' || tok[0] == '*'))
        {
            if (numCount(top) < 2)
            {
                snprintf(msg, sizeof(msg), "для операції «%c» бракує чисел.", tok[0]);
                exprError(msg);
                numClear(top);
                return false;
            }
            Money b = numPop(top);
            Money a = numPop(top);
            Money r;
            if (tok[0] == '+')
            {
                r = a + b;
            }
            else if (tok[0] == '-')
            {
                if (a < b)
                {
                    exprError("проміжний результат від'ємний.");
                    numClear(top);
                    return false;
                }
                r = a - b;
            }
            else
            {
                if (b.kop != 0 || b.hrn < 1 || b.hrn > 100)
                {
                    exprError("множник має бути цілим числом від 1 до 100.");
                    numClear(top);
                    return false;
                }
                if (toKop(a) * b.hrn > MAX_KOP) // перевіряємо до множення, щоб не було переповнення
                {
                    exprError("сума перевищує 100000.00 грн.");
                    numClear(top);
                    return false;
                }
                r = a * b.hrn;
            }
            if (toKop(r) > MAX_KOP)
            {
                exprError("сума перевищує 100000.00 грн.");
                numClear(top);
                return false;
            }
            numPush(top, r);
        }
        else
        {
            Money m;
            int code = tooLong ? 1 : parseMoney(tok, m);
            if (code == 1)
            {
                snprintf(msg, sizeof(msg), "«%s» не є числом або операцією.", tok);
                exprError(msg);
                numClear(top);
                return false;
            }
            if (code == 2)
            {
                exprError("сума перевищує 100000.00 грн.");
                numClear(top);
                return false;
            }
            numPush(top, m);
        }
    }

    if (tokens == 0)
    {
        exprError("порожній вираз.");
        return false;
    }
    int left = numCount(top);
    if (left != 1)
    {
        snprintf(msg, sizeof(msg), "у стеку залишилось чисел: %d, а має бути одне.", left);
        exprError(msg);
        numClear(top);
        return false;
    }
    res = numPop(top);
    if (toKop(res) == 0)
    {
        exprError("кінцевий результат не може дорівнювати 0.00 грн.");
        return false;
    }
    return true;
}

OrderNode *addToJournal(OrderList &list, const Order &o)
{
    OrderNode *n = new OrderNode;
    n->data = o;
    n->next = NULL;
    n->prev = list.tail;
    if (list.tail != NULL) list.tail->next = n;
    else list.head = n;
    list.tail = n;
    list.size++;
    return n;
}

OrderNode *findById(const OrderList &list, int id)
{
    OrderNode *p = list.head;
    while (p != NULL && p->data.id != id) p = p->next;
    return p;
}

// видалення вузла з будь-якого місця (вузол звільняється)
void removeNode(OrderList &list, OrderNode *p)
{
    if (p->prev != NULL) p->prev->next = p->next;
    else list.head = p->next;
    if (p->next != NULL) p->next->prev = p->prev;
    else list.tail = p->prev;
    delete p;
    list.size--;
}

void reverseList(OrderList &list)
{
    OrderNode *p = list.head;
    while (p != NULL)
    {
        OrderNode *tmp = p->next;
        p->next = p->prev;
        p->prev = tmp;
        p = tmp; // тепер "наступний" за старим порядком - це p->prev
    }
    OrderNode *t = list.head;
    list.head = list.tail;
    list.tail = t;
}

// виручка за завершеними ремонтами - рекурсивно
Money revenue(const OrderNode *p)
{
    if (p == NULL)
    {
        Money zero = {0, 0};
        return zero;
    }
    Money rest = revenue(p->next);
    if (p->data.status == Status::DONE) rest = rest + p->data.price;
    return rest;
}

void clearList(OrderList &list)
{
    while (list.head != NULL) removeNode(list, list.head);
}

void pqPush(PQueue &q, Order *o)
{
    QNode *n = new QNode;
    n->order = o;
    n->next = NULL;
    if (q.head == NULL || o->priority > q.head->order->priority)
    {
        n->next = q.head;
        q.head = n;
    }
    else
    {
        QNode *p = q.head;
        while (p->next != NULL && p->next->order->priority >= o->priority) p = p->next;
        n->next = p->next;
        p->next = n;
    }
    q.size++;
}

Order *pqPop(PQueue &q)
{
    QNode *n = q.head;
    Order *o = n->order;
    q.head = n->next;
    delete n;
    q.size--;
    return o;
}

void pqRemove(PQueue &q, Order *o)
{
    QNode *prev = NULL;
    QNode *p = q.head;
    while (p != NULL && p->order != o)
    {
        prev = p;
        p = p->next;
    }
    if (p == NULL) return;
    if (prev != NULL) prev->next = p->next;
    else q.head = p->next;
    delete p;
    q.size--;
}

void clearQueue(PQueue &q)
{
    while (q.head != NULL) pqPop(q);
}

void pushAction(Action *&top, ActionKind kind, const Order &o)
{
    Action *a = new Action;
    a->kind = kind;
    a->order = o;
    a->next = top;
    top = a;
}

Action *popAction(Action *&top)
{
    Action *a = top;
    top = a->next;
    return a;
}

void clearActions(Action *&top)
{
    while (top != NULL) delete popAction(top);
}

void clearMasters(Master *&ring)
{
    if (ring == NULL) return;
    Master *p = ring->next;
    while (p != ring)
    {
        Master *next = p->next;
        delete p;
        p = next;
    }
    delete ring;
    ring = NULL;
}

void menuAdd(App &app)
{
    Order o;
    char buf[512];
    memset(&o, 0, sizeof(o));

    if (!readLine("Ім'я клієнта: ", buf, 512)) return;
    if (strlen(buf) < 1 || strlen(buf) > 15 || !allLatin(buf))
    {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
        return;
    }
    strcpy(o.client.name, buf);

    if (!readLine("Телефон (10 цифр): ", buf, 512)) return;
    if (strlen(buf) != 10 || !allDigits(buf) || buf[0] != '0')
    {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
        return;
    }
    strcpy(o.client.phone, buf);

    if (!readLine("Дата прийому (ДД.ММ.РРРР): ", buf, 512)) return;
    int dc = parseDate(buf, o.date);
    if (dc == 1)
    {
        cout << "Помилка: дата має бути у форматі ДД.ММ.РРРР." << endl;
        return;
    }
    if (dc == 2)
    {
        cout << "Помилка: некоректна дата." << endl;
        return;
    }

    if (!readLine("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ", buf, 512)) return;
    if (strlen(buf) != 1 || buf[0] < '1' || buf[0] > '3')
    {
        cout << "Помилка: тип має бути 1, 2 або 3." << endl;
        return;
    }
    o.type = (DeviceType)(buf[0] - '0');

    if (o.type == DeviceType::PHONE)
    {
        if (!readLine("Останні 6 цифр IMEI: ", buf, 512)) return;
        if (strlen(buf) != 6 || !allDigits(buf))
        {
            cout << "Помилка: потрібно рівно 6 цифр." << endl;
            return;
        }
        o.info.imei = toInt(buf);
    }
    else if (o.type == DeviceType::LAPTOP)
    {
        if (!readLine("Серійний номер (до 11 великих латинських літер і цифр): ", buf, 512)) return;
        bool ok = strlen(buf) >= 1 && strlen(buf) <= 11;
        for (int i = 0; ok && buf[i] != '\0'; i++)
            if (!isdigit((unsigned char)buf[i]) && !(buf[i] >= 'A' && buf[i] <= 'Z')) ok = false;
        if (!ok)
        {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр." << endl;
            return;
        }
        strcpy(o.info.serial, buf);
    }
    else
    {
        if (!readLine("Діагональ (дюймів, від 19 до 100): ", buf, 512)) return;
        int inch = 0;
        if (strlen(buf) <= 3 && allDigits(buf)) inch = toInt(buf);
        if (inch < 19 || inch > 100)
        {
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100." << endl;
            return;
        }
        o.info.inches = inch;
    }

    if (!readLine("Опис несправності: ", buf, 512)) return;
    if (strlen(buf) < 1 || strlen(buf) > 80 || lastTooLong)
    {
        cout << "Помилка: опис має містити від 1 до 80 байтів." << endl;
        return;
    }
    strcpy(o.problem, buf);

    if (!readLine("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ", buf, 512)) return;
    if (strlen(buf) != 1 || buf[0] < '1' || buf[0] > '3')
    {
        cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl;
        return;
    }
    o.priority = buf[0] - '0';

    if (!readLine("Вартість (обернений польський запис): ", buf, 512)) return;
    if (lastTooLong)
    {
        exprError("вираз задовгий.");
        return;
    }
    if (!evalRPN(buf, o.price)) return;

    // усе коректно - додаємо
    o.id = app.nextId++;
    o.status = Status::WAITING;
    o.master[0] = '\0';
    OrderNode *node = addToJournal(app.journal, o);
    pqPush(app.queue, &node->data);
    pushAction(app.undo, ActionKind::ADD, o);
    cout << "Замовлення №" << o.id << " додано: вартість " << o.price << " грн, у черзі на ремонт: "
         << app.queue.size << "." << endl;
}

void printSeparator()
{
    cout << "+------+-----------------+------------+------------+--------+---------------+----+---------+-----------+" << endl;
}

void menuShow(const App &app)
{
    if (app.journal.head == NULL)
    {
        cout << "Журнал порожній." << endl;
        return;
    }
    printSeparator();
    cout << "| №    | Клієнт          | Телефон    | Дата       | Тип    | Деталі        | Пр | Статус  |  Вартість |" << endl;
    printSeparator();
    for (const OrderNode *p = app.journal.head; p != NULL; p = p->next)
        cout << p->data << endl;
    printSeparator();
    cout << "Усього замовлень: " << app.journal.size << ", у черзі на ремонт: " << app.queue.size << endl;
}

void menuAssign(App &app)
{
    if (app.queue.head == NULL)
    {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }
    Order *o = pqPop(app.queue);
    Master *m = app.nextMaster;
    app.nextMaster = m->next;
    o->status = Status::REPAIR;
    strcpy(o->master, m->name);
    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority << ") передано майстру " << m->name << "." << endl;
    cout << "Несправність: " << o->problem << endl;
    cout << "У черзі залишилось: " << app.queue.size << endl;
}

// читає номер замовлення; false, якщо ввід некоректний
bool readId(int &id, bool &eof)
{
    char buf[512];
    eof = false;
    if (!readLine("Номер замовлення: ", buf, 512))
    {
        eof = true;
        return false;
    }
    if (strlen(buf) > 9 || !allDigits(buf))
    {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return false;
    }
    id = toInt(buf);
    return true;
}

Master *findMaster(const App &app, const char *name)
{
    Master *p = app.ring;
    do
    {
        if (strcmp(p->name, name) == 0) return p;
        p = p->next;
    } while (p != app.ring);
    return NULL;
}

void menuFinish(App &app)
{
    int id;
    bool eof;
    if (!readId(id, eof)) return;
    OrderNode *node = findById(app.journal, id);
    if (node == NULL)
    {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (node->data.status == Status::WAITING)
    {
        cout << "Замовлення №" << id << " ще не передано майстру." << endl;
        return;
    }
    if (node->data.status == Status::DONE)
    {
        cout << "Замовлення №" << id << " уже завершено." << endl;
        return;
    }
    node->data.status = Status::DONE;
    Master *m = findMaster(app, node->data.master);
    m->repairs++;
    m->revenue = m->revenue + node->data.price;
    cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name << ": виконано "
         << m->repairs << ", виручка " << m->revenue << " грн." << endl;
}

void menuRemove(App &app)
{
    int id;
    bool eof;
    if (!readId(id, eof)) return;
    OrderNode *node = findById(app.journal, id);
    if (node == NULL)
    {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (node->data.status != Status::WAITING)
    {
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }
    pushAction(app.undo, ActionKind::REMOVE, node->data);
    pqRemove(app.queue, &node->data);
    removeNode(app.journal, node);
    cout << "Замовлення №" << id << " видалено. У журналі: " << app.journal.size
         << ", у черзі: " << app.queue.size << "." << endl;
}

void menuUndo(App &app)
{
    if (app.undo == NULL)
    {
        cout << "Немає дій для скасування." << endl;
        return;
    }
    Action *a = popAction(app.undo);
    int id = a->order.id;
    if (a->kind == ActionKind::ADD)
    {
        OrderNode *node = findById(app.journal, id);
        if (node != NULL && node->data.status == Status::WAITING)
        {
            pqRemove(app.queue, &node->data);
            removeNode(app.journal, node);
            cout << "Скасовано додавання замовлення №" << id << ": його вилучено з журналу і черги." << endl;
        }
        else
        {
            cout << "Додавання замовлення №" << id << " скасувати неможливо: його вже передано майстру." << endl;
        }
    }
    else
    {
        OrderNode *node = addToJournal(app.journal, a->order);
        pqPush(app.queue, &node->data);
        cout << "Скасовано видалення замовлення №" << id << ": його повернуто в кінець журналу і в чергу." << endl;
    }
    delete a;
}

// чи має a йти раніше за b у звіті: дорожче першим, при рівній ціні менший номер
bool goesBefore(const Order *a, const Order *b)
{
    if (b->price < a->price) return true;
    if (a->price < b->price) return false;
    return a->id < b->id;
}

void menuReport(App &app)
{
    int n = app.journal.size;
    if (n == 0)
    {
        cout << "Журнал порожній." << endl;
        return;
    }
    Order **arr = new Order *[n];
    int k = 0;
    for (OrderNode *p = app.journal.head; p != NULL; p = p->next) arr[k++] = &p->data;

    // сортування вставками
    for (int i = 1; i < n; i++)
    {
        Order *cur = arr[i];
        int j = i - 1;
        while (j >= 0 && goesBefore(cur, arr[j]))
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = cur;
    }

    cout << "Замовлення за вартістю:" << endl;
    for (int i = 0; i < n; i++)
        cout << "№" << arr[i]->id << " " << arr[i]->price << " грн " << statusName(arr[i]->status) << endl;
    cout << "Різниця між найдорожчим і найдешевшим: " << (arr[0]->price - arr[n - 1]->price) << " грн" << endl;
    cout << "Виручка за завершеними ремонтами: " << revenue(app.journal.head) << " грн" << endl;
    delete[] arr;

    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    Master *m = app.nextMaster;
    do
    {
        cout << m->name << " виконано: " << m->repairs << ", виручка: " << m->revenue << " грн" << endl;
        m = m->next;
    } while (m != app.nextMaster);
}

void menuReverse(App &app)
{
    if (app.journal.head == NULL)
    {
        cout << "Журнал порожній." << endl;
        return;
    }
    reverseList(app.journal);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << app.journal.head->data.id
         << ", останнім №" << app.journal.tail->data.id << "." << endl;
}

void printMenu()
{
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

// зчитує майстрів і будує кільцевий список; false, якщо дані некоректні
bool readMasters(App &app)
{
    char buf[512];
    if (!readLine("Кількість майстрів (від 1 до 5): ", buf, 512)) return false;
    if (strlen(buf) != 1 || buf[0] < '1' || buf[0] > '5')
    {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5." << endl;
        return false;
    }
    int n = buf[0] - '0';

    if (!readLine("Імена майстрів через пробіл: ", buf, 512)) return false;

    char names[5][24];
    int count = 0;
    bool ok = true;
    int i = 0;
    while (buf[i] != '\0')
    {
        while (buf[i] == ' ') i++;
        if (buf[i] == '\0') break;
        char tok[64];
        int len = 0;
        while (buf[i] != '\0' && buf[i] != ' ')
        {
            if (len < 63) tok[len] = buf[i];
            len++;
            i++;
        }
        tok[len < 63 ? len : 63] = '\0';
        if (len > 23 || !allLatin(tok) || count >= 5)
        {
            ok = false;
            break;
        }
        strcpy(names[count++], tok);
    }
    if (!ok || count != n)
    {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів." << endl;
        return false;
    }
    for (int a = 0; a < count; a++)
        for (int b = a + 1; b < count; b++)
            if (strcmp(names[a], names[b]) == 0)
            {
                cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
                return false;
            }

    // будуємо кільце
    Master *last = NULL;
    for (int a = 0; a < count; a++)
    {
        Master *m = new Master;
        strcpy(m->name, names[a]);
        m->repairs = 0;
        m->revenue.hrn = 0;
        m->revenue.kop = 0;
        m->next = NULL;
        if (last == NULL) app.ring = m;
        else last->next = m;
        last = m;
    }
    last->next = app.ring;
    app.nextMaster = app.ring;
    return true;
}

int main()
{
    App app;
    app.journal.head = NULL;
    app.journal.tail = NULL;
    app.journal.size = 0;
    app.queue.head = NULL;
    app.queue.size = 0;
    app.undo = NULL;
    app.ring = NULL;
    app.nextMaster = NULL;
    app.nextId = 101;

    if (!readMasters(app))
    {
        clearMasters(app.ring);
        return 1;
    }

    char buf[512];
    while (!g_eof)
    {
        printMenu();
        if (!readLine("Ваш вибір: ", buf, 512)) break;
        if (strlen(buf) == 0 || strlen(buf) > 9 || !allDigits(buf))
        {
            cout << "Помилка: введіть номер пункту меню." << endl;
            continue;
        }
        int choice = toInt(buf);
        if (choice == 0) break;

        switch (choice)
        {
        case 1: menuAdd(app); break;
        case 2: menuShow(app); break;
        case 3: menuAssign(app); break;
        case 4: menuFinish(app); break;
        case 5: menuRemove(app); break;
        case 6: menuUndo(app); break;
        case 7: menuReport(app); break;
        case 8: menuReverse(app); break;
        default: cout << "Помилка: пункту " << choice << " немає в меню." << endl;
        }
    }

    // звільнення пам'яті
    clearList(app.journal);
    clearQueue(app.queue);
    clearActions(app.undo);
    clearMasters(app.ring);
    return 0;
}
