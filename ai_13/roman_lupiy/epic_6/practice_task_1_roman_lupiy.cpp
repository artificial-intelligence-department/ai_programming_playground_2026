// Сервісний центр: черга ремонтів
#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

// ======================================================================
// 1. Переліки, структури, об'єднання
// ======================================================================

enum class DeviceType { PHONE = 1, LAPTOP, TV };    // значення збігаються з вводом
enum class Status { WAITING, REPAIR, DONE };        // очікує, у ремонті, завершено
enum class ActionKind { ADD, REMOVE };              // вид дії для стеку скасування

// Вартість у гривнях і копійках
struct Money {
    int hrn;
    int kop;
};

struct Date {
    int day, month, year;
};

struct Client {
    char name[16];    // до 15 символів + '\0'
    char phone[11];   // 10 цифр + '\0'
};

// Дані пристрою: яке поле заповнене, визначає поле type замовлення
union DeviceInfo {
    int imei;          // телефон: 6 цифр
    char serial[12];   // ноутбук: серійний номер до 11 символів
    int inches;        // телевізор: діагональ
};

// Вкладені структури Client, Date, Money, а також union DeviceInfo
struct Order {
    int id;
    Client client;
    Date date;
    DeviceType type;
    DeviceInfo info;
    char problem[81];  // до 80 байтів + '\0'
    int priority;      // 1 звичайний, 2 підвищений, 3 терміновий
    Money price;
    Status status;
    char master[24];   // ім'я майстра (порожнє, поки не видано)
};

// Вузол двозв'язного списку (журнал)
struct OrderNode {
    Order data;
    OrderNode *prev;
    OrderNode *next;
};

// Журнал замовлень
struct OrderList {
    OrderNode *head;
    OrderNode *tail;
    int size;
};

// Вузол пріоритетної черги: вказівник на замовлення з журналу
struct QNode {
    Order *order;
    QNode *next;
};

// Майстер; майстри утворюють кільцевий список
struct Master {
    char name[24];
    int done;
    Money revenue;
    Master *next;
};

// Запис стеку дій
struct Action {
    ActionKind kind;
    Order order;       // копія замовлення
    Action *next;
};

// Вузол стеку чисел для оберненого польського запису
struct NumNode {
    Money val;
    NumNode *next;
};

// Увесь поточний стан програми
struct App {
    OrderList list;       // журнал
    QNode *queue;         // голова пріоритетної черги
    Action *undo;         // вершина стеку дій
    Master *nextMaster;   // майстер, який отримає наступне замовлення
    int nextId;           // наступний номер замовлення
};

// ======================================================================
// 2. Money: перевантажені оператори (параметри за const &)
// ======================================================================

static int toKop(const Money &m) { return m.hrn * 100 + m.kop; }

static Money fromKop(int k) {
    Money m;
    m.hrn = k / 100;
    m.kop = k % 100;
    return m;
}

Money operator+(const Money &a, const Money &b) { return fromKop(toKop(a) + toKop(b)); }
Money operator-(const Money &a, const Money &b) { return fromKop(toKop(a) - toKop(b)); }
Money operator*(const Money &a, int n) { return fromKop(toKop(a) * n); }
bool operator<(const Money &a, const Money &b) { return toKop(a) < toKop(b); }

// Друк у вигляді "820.00" (завжди два знаки копійок)
ostream &operator<<(ostream &os, const Money &m) {
    char b[32];
    sprintf(b, "%d.%02d", m.hrn, m.kop);
    return os << b;
}

// ======================================================================
// 3. Допоміжні функції: текстові назви, ввід, перевірка значень
// ======================================================================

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

// Зчитує рядок через cin.getline. false - кінець вводу.
// Занадто довгий рядок обрізається, решта відкидається (буфер лишається
// довшим за будь-яке допустиме значення, тому валідація його відхилить).
bool readLine(char *buf, int size) {
    cin.getline(buf, size);
    if (cin.fail()) {
        if (cin.eof()) {
            buf[0] = '\0';
            return false;
        }
        cin.clear();
        cin.ignore(1 << 30, '\n');
    }
    int len = (int)strlen(buf);
    if (len > 0 && buf[len - 1] == '\r') buf[len - 1] = '\0';
    return true;
}

// Виводить запрошення і зчитує рядок
static bool ask(const char *prompt, char *buf, int size = 256) {
    cout << prompt << flush;
    return readLine(buf, size);
}

// Невід'ємне ціле (лише цифри, не більше 9 цифр)
static bool parseUInt(const char *s, int &v) {
    if (*s == '\0') return false;
    int len = 0;
    v = 0;
    for (; *s; ++s) {
        if (!isdigit((unsigned char)*s)) return false;
        if (++len > 9) return false;
        v = v * 10 + (*s - '0');
    }
    return true;
}

// Слово з латинських літер довжиною від lo до hi
static bool isLatinWord(const char *s, int lo, int hi) {
    int len = (int)strlen(s);
    if (len < lo || len > hi) return false;
    for (int i = 0; i < len; i++)
        if (!isalpha((unsigned char)s[i]) || (unsigned char)s[i] > 127) return false;
    return true;
}

// Телефон: 10 цифр, перша 0
static bool isPhone(const char *s) {
    if (strlen(s) != 10 || s[0] != '0') return false;
    for (int i = 0; i < 10; i++)
        if (!isdigit((unsigned char)s[i])) return false;
    return true;
}

static bool isLeap(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

// Дата ДД.ММ.РРРР: 0 - коректна, 1 - помилка формату, 2 - неіснуюча дата
static int parseDate(const char *s, Date &d) {
    if (strlen(s) != 10) return 1;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) { if (s[i] != '.') return 1; }
        else if (!isdigit((unsigned char)s[i])) return 1;
    }
    d.day = (s[0] - '0') * 10 + (s[1] - '0');
    d.month = (s[3] - '0') * 10 + (s[4] - '0');
    d.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
    if (d.year < 2000 || d.year > 2099 || d.month < 1 || d.month > 12) return 2;
    static const int dm[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = dm[d.month - 1];
    if (d.month == 2 && isLeap(d.year)) maxDay = 29;
    if (d.day < 1 || d.day > maxDay) return 2;
    return 0;
}

// ======================================================================
// 4. Обернений польський запис (стек чисел - однозв'язний список)
// ======================================================================

static void numPush(NumNode *&top, const Money &v) {
    NumNode *n = new NumNode;
    n->val = v;
    n->next = top;
    top = n;
}

static Money numPop(NumNode *&top) {   // викликати лише для непорожнього стеку
    NumNode *n = top;
    Money v = n->val;
    top = n->next;
    delete n;
    return v;
}

static void numFree(NumNode *&top) {
    while (top) numPop(top);
}

// Помилка виразу: повідомлення, звільнення стеку, false
static bool rpnFail(NumNode *&top, const char *msg) {
    cout << "Помилка у виразі: " << msg << endl;
    numFree(top);
    return false;
}

// Розбір числа: 0 - не число, 1 - число, 2 - число понад 100000.00
// Формат: до 6 цифр цілої частини, необов'язково крапка і 1-2 цифри.
static int parseNumber(const char *t, Money &m) {
    int i = 0, intDigits = 0;
    while (isdigit((unsigned char)t[i])) { i++; intDigits++; }
    if (intDigits == 0) return 0;
    int fracDigits = 0;
    int fracStart = i;
    if (t[i] == '.') {
        i++;
        fracStart = i;
        while (isdigit((unsigned char)t[i])) { i++; fracDigits++; }
        if (fracDigits < 1 || fracDigits > 2) return 0;
    }
    if (t[i] != '\0') return 0;
    if (intDigits > 6) return 2;                 // не обчислюємо, щоб не було переповнення
    m.hrn = 0;
    for (int k = 0; k < intDigits; k++) m.hrn = m.hrn * 10 + (t[k] - '0');
    m.kop = 0;
    if (fracDigits >= 1) m.kop = (t[fracStart] - '0') * 10;
    if (fracDigits == 2) m.kop += t[fracStart + 1] - '0';
    const Money LIMIT = {100000, 0};
    if (LIMIT < m) return 2;
    return 1;
}

// Обчислює вираз; при помилці виводить повідомлення і повертає false
bool evalRPN(const char *expr, Money &res) {
    const Money LIMIT = {100000, 0};
    NumNode *top = nullptr;
    int cnt = 0, tokens = 0, i = 0;
    char msg[160];

    while (true) {
        while (expr[i] == ' ' || expr[i] == '\t') i++;
        if (expr[i] == '\0') break;
        char tok[64];
        int len = 0;
        while (expr[i] && expr[i] != ' ' && expr[i] != '\t') {
            if (len < 63) tok[len++] = expr[i];
            i++;
        }
        tok[len] = '\0';
        tokens++;

        bool isOp = (len == 1 && (tok[0] == '+' || tok[0] == '-' || tok[0] == '*'));
        if (isOp) {
            if (cnt < 2) {
                sprintf(msg, "для операції «%c» бракує чисел.", tok[0]);
                return rpnFail(top, msg);
            }
            Money b = numPop(top);
            Money a = numPop(top);
            cnt -= 2;
            Money r;
            if (tok[0] == '+') {
                r = a + b;
            } else if (tok[0] == '-') {
                if (a < b) return rpnFail(top, "проміжний результат від'ємний.");
                r = a - b;
            } else {
                // правий операнд - ціле число від 1 до 100
                if (b.kop != 0 || b.hrn < 1 || b.hrn > 100)
                    return rpnFail(top, "множник має бути цілим числом від 1 до 100.");
                r = a * b.hrn;   // a <= 100000.00, множник <= 100: int не переповниться
            }
            if (LIMIT < r) return rpnFail(top, "сума перевищує 100000.00 грн.");
            numPush(top, r);
            cnt++;
        } else {
            Money v;
            int kind = parseNumber(tok, v);
            if (kind == 0) {
                sprintf(msg, "«%s» не є числом або операцією.", tok);
                return rpnFail(top, msg);
            }
            if (kind == 2) return rpnFail(top, "сума перевищує 100000.00 грн.");
            numPush(top, v);
            cnt++;
        }
    }

    if (tokens == 0) return rpnFail(top, "порожній вираз.");
    if (cnt != 1) {
        sprintf(msg, "у стеку залишилось чисел: %d, а має бути одне.", cnt);
        return rpnFail(top, msg);
    }
    res = numPop(top);
    if (toKop(res) == 0) return rpnFail(top, "вартість має бути більшою за 0.00.");
    return true;
}

// ======================================================================
// 5. Оператор << для Order (рядок таблиці журналу)
// ======================================================================

ostream &operator<<(ostream &os, const Order &o) {
    char details[48], price[32], line[256];
    switch (o.type) {
        case DeviceType::PHONE:  sprintf(details, "IMEI %06d", o.info.imei); break;
        case DeviceType::LAPTOP: sprintf(details, "SN %s", o.info.serial); break;
        default:                 sprintf(details, "%d inch", o.info.inches); break;
    }
    sprintf(price, "%d.%02d", o.price.hrn, o.price.kop);
    sprintf(line, "| %3d | %-15s | %-10s | %02d.%02d.%04d | %-6s | %-14s | %2d | %-7s | %9s |",
            o.id, o.client.name, o.client.phone, o.date.day, o.date.month, o.date.year,
            typeName(o.type), details, o.priority, statusName(o.status), price);
    return os << line;
}

// ======================================================================
// 6. Журнал: двозв'язний список
// ======================================================================

static void listInit(OrderList &l) { l.head = l.tail = nullptr; l.size = 0; }

// Додавання в кінець
static OrderNode *listAppend(OrderList &l, const Order &o) {
    OrderNode *n = new OrderNode;
    n->data = o;
    n->next = nullptr;
    n->prev = l.tail;
    if (l.tail) l.tail->next = n; else l.head = n;
    l.tail = n;
    l.size++;
    return n;
}

// Пошук за номером (ітеративний)
OrderNode *findById(const OrderList &list, int id) {
    for (OrderNode *p = list.head; p; p = p->next)
        if (p->data.id == id) return p;
    return nullptr;
}

// Видалення вузла з будь-якого місця: голова, середина, хвіст
static void listRemove(OrderList &l, OrderNode *n) {
    if (n->prev) n->prev->next = n->next; else l.head = n->next;
    if (n->next) n->next->prev = n->prev; else l.tail = n->prev;
    delete n;
    l.size--;
}

// Розворот на місці: міняємо prev/next у кожному вузлі, потім head і tail
static void listReverse(OrderList &l) {
    OrderNode *p = l.head;
    while (p) {
        OrderNode *oldNext = p->next;
        p->next = p->prev;
        p->prev = oldNext;
        p = oldNext;
    }
    OrderNode *t = l.head;
    l.head = l.tail;
    l.tail = t;
}

static void listClear(OrderList &l) {
    while (l.head) listRemove(l, l.head);
}

// Рекурсивна виручка за завершеними ремонтами
Money revenue(const OrderNode *p) {
    if (!p) return Money{0, 0};
    Money rest = revenue(p->next);
    if (p->data.status == Status::DONE) rest = rest + p->data.price;
    return rest;
}

// ======================================================================
// 7. Пріоритетна черга: впорядкований однозв'язний список
// ======================================================================

// Вставка: після всіх елементів з пріоритетом >= нового (порядок надходження)
static void queuePush(QNode *&head, Order *o) {
    QNode *n = new QNode;
    n->order = o;
    if (!head || head->order->priority < o->priority) {
        n->next = head;
        head = n;
        return;
    }
    QNode *cur = head;
    while (cur->next && cur->next->order->priority >= o->priority) cur = cur->next;
    n->next = cur->next;
    cur->next = n;
}

static Order *queuePop(QNode *&head) {
    QNode *n = head;
    Order *o = n->order;
    head = n->next;
    delete n;
    return o;
}

// Вилучення конкретного замовлення з черги
static void queueRemove(QNode *&head, const Order *o) {
    QNode *prev = nullptr;
    for (QNode *cur = head; cur; prev = cur, cur = cur->next) {
        if (cur->order == o) {
            if (prev) prev->next = cur->next; else head = cur->next;
            delete cur;
            return;
        }
    }
}

static int queueSize(const QNode *head) {
    int c = 0;
    for (; head; head = head->next) c++;
    return c;
}

static void queueClear(QNode *&head) {
    while (head) queuePop(head);
}

// ======================================================================
// 8. Стек дій
// ======================================================================

static void actionPush(Action *&top, ActionKind k, const Order &o) {
    Action *a = new Action;
    a->kind = k;
    a->order = o;
    a->next = top;
    top = a;
}

static void actionPop(Action *&top) {
    Action *a = top;
    top = a->next;
    delete a;
}

static void actionClear(Action *&top) {
    while (top) actionPop(top);
}

// ======================================================================
// 9. Кільцевий список майстрів
// ======================================================================

// Створює кільце з n імен; повертає перший вузол
static Master *ringCreate(char names[][24], int n) {
    Master *first = nullptr, *last = nullptr;
    for (int i = 0; i < n; i++) {
        Master *m = new Master;
        strcpy(m->name, names[i]);
        m->done = 0;
        m->revenue = Money{0, 0};
        m->next = nullptr;
        if (!first) first = m; else last->next = m;
        last = m;
    }
    last->next = first;   // замикаємо кільце
    return first;
}

// Пошук майстра за іменем (обхід do while)
static Master *ringFind(Master *start, const char *name) {
    Master *p = start;
    do {
        if (strcmp(p->name, name) == 0) return p;
        p = p->next;
    } while (p != start);
    return nullptr;
}

static void ringFree(Master *start) {
    if (!start) return;
    Master *p = start->next;
    while (p != start) {
        Master *nx = p->next;
        delete p;
        p = nx;
    }
    delete start;
}

// ======================================================================
// 10. Початкове введення майстрів
// ======================================================================

// Повертає false, якщо дані некоректні (програма має завершитись)
static bool readMasters(App &app) {
    char buf[256];
    int n;
    if (!ask("Кількість майстрів (від 1 до 5): ", buf) || !parseUInt(buf, n) || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5." << endl;
        return false;
    }
    if (!ask("Імена майстрів через пробіл: ", buf)) {
        cout << "Помилка: не введено імена майстрів." << endl;
        return false;
    }
    char names[5][24];
    int count = 0;
    bool ok = true;
    int i = 0;
    while (true) {
        while (buf[i] == ' ' || buf[i] == '\t') i++;
        if (!buf[i]) break;
        char tok[256];
        int len = 0;
        while (buf[i] && buf[i] != ' ' && buf[i] != '\t') tok[len++] = buf[i++];
        tok[len] = '\0';
        if (!isLatinWord(tok, 1, 23) || count >= 5) ok = false;
        if (count < 5 && ok) strcpy(names[count], tok);
        count++;
    }
    if (!ok || count != n) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів." << endl;
        return false;
    }
    for (int a = 0; a < n; a++)
        for (int b = a + 1; b < n; b++)
            if (strcmp(names[a], names[b]) == 0) {
                cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
                return false;
            }
    app.nextMaster = ringCreate(names, n);
    return true;
}

// ======================================================================
// 11. Пункти меню
// ======================================================================

// Пункт 1: додати замовлення. Будь-яка помилка скасовує додавання.
static void menuAdd(App &app) {
    char buf[256];
    Order o;
    memset(&o, 0, sizeof(o));
    int v;

    if (!ask("Ім'я клієнта: ", buf)) return;
    if (!isLatinWord(buf, 1, 15)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
        return;
    }
    strcpy(o.client.name, buf);

    if (!ask("Телефон (10 цифр): ", buf)) return;
    if (!isPhone(buf)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
        return;
    }
    strcpy(o.client.phone, buf);

    if (!ask("Дата прийому (ДД.ММ.РРРР): ", buf)) return;
    int dr = parseDate(buf, o.date);
    if (dr == 1) { cout << "Помилка: некоректна дата." << endl; return; }
    if (dr == 2) { cout << "Помилка: некоректна дата." << endl; return; }

    if (!ask("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ", buf)) return;
    if (!parseUInt(buf, v) || v < 1 || v > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3." << endl;
        return;
    }
    o.type = (DeviceType)v;

    // Дані пристрою записуються у відповідне поле union
    if (o.type == DeviceType::PHONE) {
        if (!ask("Останні 6 цифр IMEI: ", buf)) return;
        if (strlen(buf) != 6 || !parseUInt(buf, v)) {
            cout << "Помилка: потрібно рівно 6 цифр." << endl;
            return;
        }
        o.info.imei = v;
    } else if (o.type == DeviceType::LAPTOP) {
        if (!ask("Серійний номер: ", buf)) return;
        int len = (int)strlen(buf);
        bool good = len >= 1 && len <= 11;
        for (int k = 0; good && k < len; k++)
            if (!((buf[k] >= 'A' && buf[k] <= 'Z') || (buf[k] >= '0' && buf[k] <= '9'))) good = false;
        if (!good) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр." << endl;
            return;
        }
        strcpy(o.info.serial, buf);
    } else {
        if (!ask("Діагональ (від 19 до 100 дюймів): ", buf)) return;
        if (!parseUInt(buf, v) || v < 19 || v > 100) {
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100." << endl;
            return;
        }
        o.info.inches = v;
    }

    if (!ask("Опис несправності: ", buf)) return;
    if (strlen(buf) < 1 || strlen(buf) > 80) {
        cout << "Помилка: опис має містити від 1 до 80 байтів." << endl;
        return;
    }
    strcpy(o.problem, buf);

    if (!ask("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ", buf)) return;
    if (!parseUInt(buf, v) || v < 1 || v > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl;
        return;
    }
    o.priority = v;

    if (!ask("Вартість (обернений польський запис): ", buf)) return;
    if (!evalRPN(buf, o.price)) return;   // повідомлення вже виведено

    // Усе коректно: номер видається лише тепер
    o.id = app.nextId++;
    o.status = Status::WAITING;
    o.master[0] = '\0';
    OrderNode *n = listAppend(app.list, o);
    queuePush(app.queue, &n->data);
    actionPush(app.undo, ActionKind::ADD, n->data);
    cout << "Замовлення №" << o.id << " додано: вартість " << o.price
         << " грн, у черзі на ремонт: " << queueSize(app.queue) << "." << endl;
}

// Пункт 2: журнал таблицею
static void menuJournal(App &app) {
    if (!app.list.head) {
        cout << "Журнал порожній." << endl;
        return;
    }
    const char *border = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << border << endl;
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |" << endl;
    cout << border << endl;
    for (const OrderNode *p = app.list.head; p; p = p->next)
        cout << p->data << endl;                 // оператор << для Order
    cout << border << endl;
    cout << "Усього замовлень: " << app.list.size << ", у черзі на ремонт: "
         << queueSize(app.queue) << endl;
}

// Пункт 3: видати замовлення наступному майстру з кільця
static void menuAssign(App &app) {
    if (!app.queue) {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }
    Order *o = queuePop(app.queue);
    Master *m = app.nextMaster;
    app.nextMaster = m->next;               // далі по колу
    o->status = Status::REPAIR;
    strcpy(o->master, m->name);
    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority
         << ") передано майстру " << m->name << "." << endl;
    cout << "Несправність: " << o->problem << endl;
    cout << "У черзі залишилось: " << queueSize(app.queue) << endl;
}

// Читає номер замовлення; false - помилка (повідомлення виведено) або кінець вводу
static bool readId(int &id) {
    char buf[256];
    if (!ask("Номер замовлення: ", buf)) return false;
    if (!parseUInt(buf, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return false;
    }
    return true;
}

// Пункт 4: завершити ремонт
static void menuFinish(App &app) {
    int id;
    if (!readId(id)) return;
    OrderNode *n = findById(app.list, id);
    if (!n) { cout << "Замовлення №" << id << " не знайдено." << endl; return; }
    if (n->data.status == Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру." << endl;
        return;
    }
    if (n->data.status == Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено." << endl;
        return;
    }
    n->data.status = Status::DONE;
    Master *m = ringFind(app.nextMaster, n->data.master);
    if (m) {
        m->done++;
        m->revenue = m->revenue + n->data.price;
        cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name
             << ": виконано " << m->done << ", виручка " << m->revenue << " грн." << endl;
    }
}

// Пункт 5: видалити замовлення (лише WAITING)
static void menuRemove(App &app) {
    int id;
    if (!readId(id)) return;
    OrderNode *n = findById(app.list, id);
    if (!n) { cout << "Замовлення №" << id << " не знайдено." << endl; return; }
    if (n->data.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }
    actionPush(app.undo, ActionKind::REMOVE, n->data);   // копія для скасування
    queueRemove(app.queue, &n->data);                    // спершу з черги, потім звільняємо вузол
    listRemove(app.list, n);
    cout << "Замовлення №" << id << " видалено. У журналі: " << app.list.size
         << ", у черзі: " << queueSize(app.queue) << "." << endl;
}

// Пункт 6: скасувати останню дію
static void menuUndo(App &app) {
    if (!app.undo) {
        cout << "Немає дій для скасування." << endl;
        return;
    }
    Action *a = app.undo;
    int id = a->order.id;
    if (a->kind == ActionKind::ADD) {
        OrderNode *n = findById(app.list, id);
        if (n && n->data.status == Status::WAITING) {
            queueRemove(app.queue, &n->data);
            listRemove(app.list, n);
            cout << "Скасовано додавання замовлення №" << id << "." << endl;
        } else {
            cout << "Додавання замовлення №" << id
                 << " скасувати неможливо: його вже передано майстру." << endl;
        }
    } else {
        // Скасування видалення: повертаємо в кінець журналу і в чергу
        OrderNode *n = listAppend(app.list, a->order);
        queuePush(app.queue, &n->data);
        cout << "Скасовано видалення замовлення №" << id
             << ": його повернуто в кінець журналу і в чергу." << endl;
    }
    actionPop(app.undo);
}

// Порівняння для сортування звіту: дорожче - раніше, при рівній вартості менший номер - раніше
static bool before(const Order *a, const Order *b) {
    if (b->price < a->price) return true;
    if (a->price < b->price) return false;
    return a->id < b->id;
}

// Сортування вставками масиву вказівників
static void sortOrders(Order **arr, int n) {
    for (int i = 1; i < n; i++) {
        Order *key = arr[i];
        int j = i - 1;
        while (j >= 0 && before(key, arr[j])) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Пункт 7: звіт
static void menuReport(App &app) {
    if (!app.list.head) {
        cout << "Журнал порожній." << endl;
    } else {
        int n = app.list.size;
        Order **arr = new Order *[n];            // динамічний масив вказівників
        int k = 0;
        for (OrderNode *p = app.list.head; p; p = p->next) arr[k++] = &p->data;
        sortOrders(arr, n);
        cout << "Замовлення за вартістю:" << endl;
        for (int i = 0; i < n; i++) {
            char price[32], line[96];
            sprintf(price, "%d.%02d", arr[i]->price.hrn, arr[i]->price.kop);
            sprintf(line, " №%d%10s грн %s", arr[i]->id, price, statusName(arr[i]->status));
            cout << line << endl;
        }
        // arr[0] - найдорожче, arr[n-1] - найдешевше
        cout << "Різниця між найдорожчим і найдешевшим: " << (arr[0]->price - arr[n - 1]->price)
             << " грн" << endl;
        delete[] arr;                            // журнал не змінювався
    }
    cout << "Виручка за завершеними ремонтами: " << revenue(app.list.head) << " грн" << endl;

    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    Master *p = app.nextMaster;
    do {                                         // обхід кільця циклом do while
        char line[160], rev[32];
        sprintf(rev, "%d.%02d", p->revenue.hrn, p->revenue.kop);
        sprintf(line, " %-12s виконано: %d, виручка: %s грн", p->name, p->done, rev);
        cout << line << endl;
        p = p->next;
    } while (p != app.nextMaster);
}

// Пункт 8: розвернути журнал
static void menuReverse(App &app) {
    if (!app.list.head) {
        cout << "Журнал порожній." << endl;
        return;
    }
    listReverse(app.list);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << app.list.head->data.id
         << ", останнім №" << app.list.tail->data.id << "." << endl;
}

static void printMenu() {
    cout << endl
         << "Оберіть пункт:" << endl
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

// ======================================================================
// 12. main
// ======================================================================

int main() {
    App app;
    listInit(app.list);
    app.queue = nullptr;
    app.undo = nullptr;
    app.nextMaster = nullptr;
    app.nextId = 101;

    if (!readMasters(app)) return 0;   // помилка: пам'ять ще не виділено (кільце не створене)

    char buf[256];
    while (true) {
        printMenu();
        if (!ask("Ваш вибір: ", buf)) break;       // кінець вводу
        int choice;
        if (!parseUInt(buf, choice)) {
            cout << "Помилка: введіть номер пункту меню." << endl;
            continue;
        }
        if (choice == 0) break;
        switch (choice) {
            case 1: menuAdd(app);     break;
            case 2: menuJournal(app); break;
            case 3: menuAssign(app);  break;
            case 4: menuFinish(app);  break;
            case 5: menuRemove(app);  break;
            case 6: menuUndo(app);    break;
            case 7: menuReport(app);  break;
            case 8: menuReverse(app); break;
            default:
                cout << "Помилка: пункту " << choice << " немає в меню." << endl;
        }
    }

    // Звільнення всієї пам'яті
    queueClear(app.queue);      // спершу черга (вона вказує на вузли журналу)
    listClear(app.list);
    actionClear(app.undo);
    ringFree(app.nextMaster);
    return 0;
}