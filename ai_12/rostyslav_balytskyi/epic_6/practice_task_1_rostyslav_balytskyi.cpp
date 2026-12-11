// Class Practice Task: «Сервісний центр: черга ремонтів»
#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;

const int LIMIT_KOP = 10000000;

//типи даних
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

struct OrderNode { Order data; OrderNode *prev; OrderNode *next; };
struct OrderList { OrderNode *head; OrderNode *tail; int size; };
struct QNode { Order *order; QNode *next; };
struct PQueue { QNode *head; int size; };
struct Master { char name[24]; int done; Money revenue; Master *next; };
struct Action { ActionKind kind; Order order; Action *next; };
struct NumNode { Money value; NumNode *next; };

//оператори Money
int toKop(const Money &m) { return m.hrn * 100 + m.kop; }

Money fromKop(int k) {
    Money m;
    m.hrn = k / 100;
    m.kop = k % 100;
    return m;
}

Money operator+(const Money &a, const Money &b) { return fromKop(toKop(a) + toKop(b)); }
Money operator-(const Money &a, const Money &b) { return fromKop(toKop(a) - toKop(b)); }
Money operator*(const Money &a, int n) { return fromKop(toKop(a) * n); }
bool operator<(const Money &a, const Money &b) { return toKop(a) < toKop(b); }

ostream &operator<<(ostream &os, const Money &m) {
    os << m.hrn << '.' << (m.kop < 10 ? "0" : "") << m.kop;
    return os;
}

//допоміжні функції типів
const char *typeName(DeviceType t) {
    switch (t) {
        case DeviceType::PHONE: return "PHONE";
        case DeviceType::LAPTOP: return "LAPTOP";
        default: return "TV";
    }
}

const char *statusName(Status s) {
    switch (s) {
        case Status::WAITING: return "WAITING";
        case Status::REPAIR: return "REPAIR";
        default: return "DONE";
    }
}

// Рядок журналу: перевантажений оператор << для Order (без переходу на новий рядок)
ostream &operator<<(ostream &os, const Order &o) {
    char details[32];
    if (o.type == DeviceType::PHONE) {
        snprintf(details, sizeof(details), "IMEI %06d", o.info.imei);
    } else if (o.type == DeviceType::LAPTOP) {
        snprintf(details, sizeof(details), "SN %s", o.info.serial);
    } else {
        snprintf(details, sizeof(details), "%d inch", o.info.inches);
    }
    char price[24];
    snprintf(price, sizeof(price), "%d.%02d", o.price.hrn, o.price.kop);
    char line[200];
    snprintf(line, sizeof(line), "| %3d | %-15s | %-10s | %02d.%02d.%04d | %-6s | %-14s | %2d | %-7s | %9s |",
             o.id, o.client.name, o.client.phone, o.date.day, o.date.month, o.date.year,
             typeName(o.type), details, o.priority, statusName(o.status), price);
    os << line;
    return os;
}

//ввід
bool g_eof = false;   // кінець вводу

// Читає рядок через cin.getline; прибирає '\r'; Занадто довгий рядок обрізається
bool readLine(char *buf, int size) {
    cin.getline(buf, size);
    if (cin.eof() && cin.gcount() == 0) {
        g_eof = true;
        buf[0] = '\0';
        return false;
    }
    if (cin.fail() && !cin.eof()) {
        cin.clear();
        cin.ignore(100000, '\n');
    }
    int n = (int)strlen(buf);
    if (n > 0 && buf[n - 1] == '\r') {
        buf[n - 1] = '\0';
    }
    return true;
}

bool isLatin(char c) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'); }
bool isDig(char c) { return c >= '0' && c <= '9'; }

bool onlyDigits(const char *s) {
    if (s[0] == '\0') return false;
    for (int i = 0; s[i] != '\0'; i++) {
        if (!isDig(s[i])) return false;
    }
    return true;
}

// Ціле число з необов'язковим мінусом, до 9 цифр
bool parseInt(const char *s, int &value) {
    int i = 0;
    bool neg = false;
    if (s[0] == '-') {
        neg = true;
        i = 1;
    }
    int digits = (int)strlen(s + i);
    if (digits == 0 || digits > 9 || !onlyDigits(s + i)) return false;
    int v = 0;
    for (; s[i] != '\0'; i++) v = v * 10 + (s[i] - '0');
    value = neg ? -v : v;
    return true;
}

//стек чисел і евалюатор RPN
void pushNum(NumNode *&top, const Money &m) {
    NumNode *n = new NumNode;
    n->value = m;
    n->next = top;
    top = n;
}

Money popNum(NumNode *&top) {
    NumNode *n = top;
    Money m = n->value;
    top = n->next;
    delete n;
    return m;
}

void freeNumStack(NumNode *&top) {
    while (top != NULL) popNum(top);
}

// 0 - не число, 1 - число, 2 - число понад 100000.00
int parseNumber(const char *t, Money &m) {
    int i = 0, intDigits = 0, kop = 0, frac = 0;
    long long hrn = 0;
    while (isDig(t[i])) {
        if (intDigits < 8) hrn = hrn * 10 + (t[i] - '0');
        intDigits++;
        i++;
    }
    if (intDigits == 0) return 0;
    if (t[i] == '.') {
        i++;
        while (isDig(t[i])) {
            if (frac < 2) kop = kop * 10 + (t[i] - '0');
            frac++;
            i++;
        }
        if (frac == 0 || frac > 2) return 0;
        if (frac == 1) kop *= 10;
    }
    if (t[i] != '\0') return 0;
    if (intDigits > 6 || hrn * 100 + kop > LIMIT_KOP) return 2;
    m.hrn = (int)hrn;
    m.kop = kop;
    return 1;
}

// Обчислення виразу в оберненому польському записі; повідомлення про помилки друкує сама
bool evalRPN(const char *expr, Money &res) {
    NumNode *top = NULL;
    int count = 0, tokens = 0;
    const char *p = expr;
    while (true) {
        while (*p != '\0' && isspace((unsigned char)*p)) p++;
        if (*p == '\0') break;
        char tok[64];
        int len = 0;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            if (len < 63) tok[len++] = *p;
            p++;
        }
        tok[len] = '\0';
        tokens++;
        if (len == 1 && (tok[0] == '+' || tok[0] == '-' || tok[0] == '*')) {
            if (count < 2) {
                cout << "Помилка у виразі: для операції «" << tok << "» бракує чисел." << endl;
                freeNumStack(top);
                return false;
            }
            Money b = popNum(top);
            Money a = popNum(top);
            count -= 2;
            Money r;
            if (tok[0] == '+') {
                r = a + b;
            } else if (tok[0] == '-') {
                if (a < b) {
                    cout << "Помилка у виразі: проміжний результат від'ємний." << endl;
                    freeNumStack(top);
                    return false;
                }
                r = a - b;
            } else {
                if (b.kop != 0 || b.hrn < 1 || b.hrn > 100) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100." << endl;
                    freeNumStack(top);
                    return false;
                }
                if ((long long)toKop(a) * b.hrn > LIMIT_KOP) {   // перевірка до множення
                    cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                    freeNumStack(top);
                    return false;
                }
                r = a * b.hrn;
            }
            if (toKop(r) > LIMIT_KOP) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                freeNumStack(top);
                return false;
            }
            pushNum(top, r);
            count++;
        } else {
            Money m;
            int code = parseNumber(tok, m);
            if (code == 0) {
                cout << "Помилка у виразі: «" << tok << "» не є числом або операцією." << endl;
                freeNumStack(top);
                return false;
            }
            if (code == 2) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                freeNumStack(top);
                return false;
            }
            pushNum(top, m);
            count++;
        }
    }
    if (tokens == 0) {
        cout << "Помилка у виразі: порожній вираз." << endl;
        return false;
    }
    if (count != 1) {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << count << ", а має бути одне." << endl;
        freeNumStack(top);
        return false;
    }
    res = popNum(top);
    if (toKop(res) == 0) {
        cout << "Помилка у виразі: кінцевий результат не може дорівнювати 0.00 грн." << endl;
        return false;
    }
    return true;
}

//двозв'язний список
void initList(OrderList &list) {
    list.head = NULL;
    list.tail = NULL;
    list.size = 0;
}

OrderNode *appendOrder(OrderList &list, const Order &o) {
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

OrderNode *findById(const OrderList &list, int id) {
    for (OrderNode *p = list.head; p != NULL; p = p->next) {
        if (p->data.id == id) return p;
    }
    return NULL;
}

// Вилучення вузла з будь-якого місця журналу
void removeNode(OrderList &list, OrderNode *n) {
    if (n->prev != NULL) n->prev->next = n->next;
    else list.head = n->next;
    if (n->next != NULL) n->next->prev = n->prev;
    else list.tail = n->prev;
    delete n;
    list.size--;
}

void freeList(OrderList &list) {
    while (list.head != NULL) removeNode(list, list.head);
}

void reverseList(OrderList &list) {
    OrderNode *p = list.head;
    while (p != NULL) {
        OrderNode *tmp = p->next;
        p->next = p->prev;
        p->prev = tmp;
        p = tmp;
    }
    OrderNode *t = list.head;
    list.head = list.tail;
    list.tail = t;
}

Money revenue(const OrderNode *p) {
    Money zero = {0, 0};
    if (p == NULL) return zero;
    Money own = (p->data.status == Status::DONE) ? p->data.price : zero;
    return own + revenue(p->next);
}

//пріоритетна черга
void enqueue(PQueue &q, Order *o) {
    QNode *n = new QNode;
    n->order = o;
    n->next = NULL;
    if (q.head == NULL || q.head->order->priority < o->priority) {
        n->next = q.head;
        q.head = n;
    } else {
        QNode *p = q.head;
        while (p->next != NULL && p->next->order->priority >= o->priority) p = p->next;
        n->next = p->next;
        p->next = n;
    }
    q.size++;
}

Order *dequeue(PQueue &q) {
    QNode *n = q.head;
    Order *o = n->order;
    q.head = n->next;
    delete n;
    q.size--;
    return o;
}

void removeFromQueue(PQueue &q, const Order *o) {
    QNode *prev = NULL;
    for (QNode *p = q.head; p != NULL; prev = p, p = p->next) {
        if (p->order == o) {
            if (prev != NULL) prev->next = p->next;
            else q.head = p->next;
            delete p;
            q.size--;
            return;
        }
    }
}

void freeQueue(PQueue &q) {
    while (q.head != NULL) dequeue(q);
}

//стек дій
void pushAction(Action *&top, ActionKind kind, const Order &o) {
    Action *a = new Action;
    a->kind = kind;
    a->order = o;
    a->next = top;
    top = a;
}

void freeActions(Action *&top) {
    while (top != NULL) {
        Action *a = top;
        top = a->next;
        delete a;
    }
}

// кільце майстрів
Master *buildRing(char names[][24], int n) {
    Master *first = NULL, *last = NULL;
    for (int i = 0; i < n; i++) {
        Master *m = new Master;
        strcpy(m->name, names[i]);
        m->done = 0;
        m->revenue.hrn = 0;
        m->revenue.kop = 0;
        m->next = NULL;
        if (first == NULL) first = m;
        else last->next = m;
        last = m;
    }
    last->next = first;
    return first;
}

Master *findMaster(Master *ring, const char *name) {
    Master *m = ring;
    do {
        if (strcmp(m->name, name) == 0) return m;
        m = m->next;
    } while (m != ring);
    return NULL;
}

void freeRing(Master *ring) {
    if (ring == NULL) return;
    Master *m = ring->next;
    while (m != ring) {
        Master *next = m->next;
        delete m;
        m = next;
    }
    delete ring;
}

//стан програми
struct Shop {
    OrderList journal;
    PQueue queue;
    Action *actions;
    Master *ring;       // перший введений майстер
    Master *nextMaster; // той, хто отримає наступне замовлення
    int nextId;
};

//валідація полів замовлення
bool validName(const char *s) {
    int n = (int)strlen(s);
    if (n < 1 || n > 15) return false;
    for (int i = 0; i < n; i++) if (!isLatin(s[i])) return false;
    return true;
}

bool validPhone(const char *s) {
    return strlen(s) == 10 && onlyDigits(s) && s[0] == '0';
}

bool isLeap(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; } // перевірка на високосний рік

bool parseDate(const char *s, Date &d) {
    if (strlen(s) != 10) return false;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) { if (s[i] != '.') return false; }
        else if (!isDig(s[i])) return false;
    }
    d.day = (s[0] - '0') * 10 + (s[1] - '0');
    d.month = (s[3] - '0') * 10 + (s[4] - '0');
    d.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
    if (d.year < 2000 || d.year > 2099 || d.month < 1 || d.month > 12) return false;
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = days[d.month - 1] + ((d.month == 2 && isLeap(d.year)) ? 1 : 0);
    return d.day >= 1 && d.day <= maxDay;
}

bool validSerial(const char *s) {
    int n = (int)strlen(s);
    if (n < 1 || n > 11) return false;
    for (int i = 0; i < n; i++) {
        if (!((s[i] >= 'A' && s[i] <= 'Z') || isDig(s[i]))) return false;
    }
    return true;
}

// Читання значення з вибором 1..3; повертає 0 при помилці
int parseChoice(const char *s, int maxValue) {
    if (strlen(s) == 1 && s[0] >= '1' && s[0] <= '0' + maxValue) return s[0] - '0';
    return 0;
}

//пункти меню
void addOrder(Shop &shop) {
    char line[1024];
    Order o;
    memset(&o, 0, sizeof(o));

    cout << "Ім'я клієнта: ";
    if (!readLine(line, sizeof(line))) return;
    if (!validName(line)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
        return;
    }
    strcpy(o.client.name, line);

    cout << "Телефон (10 цифр): ";
    if (!readLine(line, sizeof(line))) return;
    if (!validPhone(line)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
        return;
    }
    strcpy(o.client.phone, line);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if (!readLine(line, sizeof(line))) return;
    if (!parseDate(line, o.date)) {
        cout << "Помилка: некоректна дата." << endl;
        return;
    }

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    if (!readLine(line, sizeof(line))) return;
    int t = parseChoice(line, 3);
    if (t == 0) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3." << endl;
        return;
    }
    o.type = (DeviceType)t;

    if (o.type == DeviceType::PHONE) {
        cout << "Останні 6 цифр IMEI: ";
        if (!readLine(line, sizeof(line))) return;
        if (strlen(line) != 6 || !onlyDigits(line)) {
            cout << "Помилка: потрібно рівно 6 цифр." << endl;
            return;
        }
        int v = 0;
        for (int i = 0; i < 6; i++) v = v * 10 + (line[i] - '0');
        o.info.imei = v;
    } else if (o.type == DeviceType::LAPTOP) {
        cout << "Серійний номер (1-11 великих латинських літер і цифр): ";
        if (!readLine(line, sizeof(line))) return;
        if (!validSerial(line)) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр." << endl;
            return;
        }
        strcpy(o.info.serial, line);
    } else {
        cout << "Діагональ (19-100 дюймів): ";
        if (!readLine(line, sizeof(line))) return;
        int v = 0;
        if (strlen(line) > 3 || !onlyDigits(line)) v = 0;
        else parseInt(line, v);
        if (v < 19 || v > 100) {
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100." << endl;
            return;
        }
        o.info.inches = v;
    }

    cout << "Опис несправності: ";
    if (!readLine(line, sizeof(line))) return;
    if (strlen(line) < 1 || strlen(line) > 80) {
        cout << "Помилка: опис має містити від 1 до 80 байтів." << endl;
        return;
    }
    strcpy(o.problem, line);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if (!readLine(line, sizeof(line))) return;
    o.priority = parseChoice(line, 3);
    if (o.priority == 0) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl;
        return;
    }

    cout << "Вартість (обернений польський запис): ";
    if (!readLine(line, sizeof(line))) return;
    if (!evalRPN(line, o.price)) return;   // повідомлення вже виведено

    o.id = shop.nextId++;
    o.status = Status::WAITING;
    o.master[0] = '\0';
    OrderNode *node = appendOrder(shop.journal, o);
    enqueue(shop.queue, &node->data);
    pushAction(shop.actions, ActionKind::ADD, node->data);
    cout << "Замовлення №" << o.id << " додано: вартість " << o.price << " грн, у черзі на ремонт: "
         << shop.queue.size << "." << endl;
}

void showJournal(Shop &shop) {
    if (shop.journal.head == NULL) {
        cout << "Журнал порожній." << endl;
        return;
    }
    const char *sep = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << sep << endl;
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |" << endl;
    cout << sep << endl;
    for (OrderNode *p = shop.journal.head; p != NULL; p = p->next) {
        cout << p->data << endl;
    }
    cout << sep << endl;
    cout << "Усього замовлень: " << shop.journal.size << ", у черзі на ремонт: " << shop.queue.size << endl;
}

void assignOrder(Shop &shop) {
    if (shop.queue.head == NULL) {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }
    Order *o = dequeue(shop.queue);
    o->status = Status::REPAIR;
    strcpy(o->master, shop.nextMaster->name);
    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority << ") передано майстру "
         << shop.nextMaster->name << "." << endl;
    cout << "Несправність: " << o->problem << endl;
    cout << "У черзі залишилось: " << shop.queue.size << endl;
    shop.nextMaster = shop.nextMaster->next;
}

// Запит номера замовлення; повертає вузол або NULL (повідомлення вже виведено)
OrderNode *askOrder(Shop &shop) {
    char line[256];
    cout << "Номер замовлення: ";
    if (!readLine(line, sizeof(line))) return NULL;
    int id;
    if (!parseInt(line, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return NULL;
    }
    OrderNode *n = findById(shop.journal, id);
    if (n == NULL) {
        cout << "Замовлення №" << line << " не знайдено." << endl;
    }
    return n;
}

void finishRepair(Shop &shop) {
    OrderNode *n = askOrder(shop);
    if (n == NULL) return;
    Order &o = n->data;
    if (o.status == Status::WAITING) {
        cout << "Замовлення №" << o.id << " ще не передано майстру." << endl;
        return;
    }
    if (o.status == Status::DONE) {
        cout << "Замовлення №" << o.id << " уже завершено." << endl;
        return;
    }
    o.status = Status::DONE;
    Master *m = findMaster(shop.ring, o.master);
    m->done++;
    m->revenue = m->revenue + o.price;
    cout << "Ремонт замовлення №" << o.id << " завершено. Майстер " << m->name << ": виконано "
         << m->done << ", виручка " << m->revenue << " грн." << endl;
}

void deleteOrder(Shop &shop) {
    OrderNode *n = askOrder(shop);
    if (n == NULL) return;
    if (n->data.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }
    int id = n->data.id;
    pushAction(shop.actions, ActionKind::REMOVE, n->data);
    removeFromQueue(shop.queue, &n->data);
    removeNode(shop.journal, n);
    cout << "Замовлення №" << id << " видалено. У журналі: " << shop.journal.size
         << ", у черзі: " << shop.queue.size << "." << endl;
}

void undoAction(Shop &shop) {
    if (shop.actions == NULL) {
        cout << "Немає дій для скасування." << endl;
        return;
    }
    Action *a = shop.actions;
    shop.actions = a->next;
    int id = a->order.id;
    if (a->kind == ActionKind::ADD) {
        OrderNode *n = findById(shop.journal, id);
        if (n != NULL && n->data.status == Status::WAITING) {
            removeFromQueue(shop.queue, &n->data);
            removeNode(shop.journal, n);
            cout << "Скасовано додавання замовлення №" << id << ": його вилучено з журналу і з черги." << endl;
        } else {
            cout << "Додавання замовлення №" << id << " скасувати неможливо: його вже передано майстру." << endl;
        }
    } else {
        OrderNode *n = appendOrder(shop.journal, a->order);
        enqueue(shop.queue, &n->data);
        cout << "Скасовано видалення замовлення №" << id << ": його повернуто в кінець журналу і в чергу." << endl;
    }
    delete a;
}

// Порядок для звіту: за спаданням вартості, за рівної вартості - за зростанням номера
bool comesBefore(const Order *a, const Order *b) {
    if (b->price < a->price) return true;
    if (a->price < b->price) return false;
    return a->id < b->id;
}

// Сортування вставками масиву вказівників
void sortOrders(Order **arr, int n) {
    for (int i = 1; i < n; i++) {
        Order *key = arr[i];
        int j = i - 1;
        while (j >= 0 && comesBefore(key, arr[j])) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void showReport(Shop &shop) {
    if (shop.journal.head == NULL) {
        cout << "Журнал порожній." << endl;
        return;
    }
    int n = shop.journal.size;
    Order **arr = new Order *[n];
    int i = 0;
    for (OrderNode *p = shop.journal.head; p != NULL; p = p->next) arr[i++] = &p->data;
    sortOrders(arr, n);
    cout << "Замовлення за вартістю:" << endl;
    for (i = 0; i < n; i++) {
        char price[24];
        snprintf(price, sizeof(price), "%d.%02d", arr[i]->price.hrn, arr[i]->price.kop);
        char line[100];
        snprintf(line, sizeof(line), "  №%d %10s грн  %s", arr[i]->id, price, statusName(arr[i]->status));
        cout << line << endl;
    }
    cout << "Різниця між найдорожчим і найдешевшим: " << (arr[0]->price - arr[n - 1]->price) << " грн" << endl;
    delete[] arr;
    cout << "Виручка за завершеними ремонтами: " << revenue(shop.journal.head) << " грн" << endl;
    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    Master *m = shop.nextMaster;
    do {
        char name[40];
        snprintf(name, sizeof(name), "%-12s", m->name);
        cout << "  " << name << " виконано: " << m->done << ", виручка: " << m->revenue << " грн" << endl;
        m = m->next;
    } while (m != shop.nextMaster);
}

void reverseJournal(Shop &shop) {
    if (shop.journal.head == NULL) {
        cout << "Журнал порожній." << endl;
        return;
    }
    reverseList(shop.journal);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << shop.journal.head->data.id
         << ", останнім №" << shop.journal.tail->data.id << "." << endl;
}

void printMenu() {
    cout << "\n=== Сервісний центр ===" << endl;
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

//ввід списку майстрів
//Повертає кільце майстрів або NULL (помилку вже виведено)
Master *readMasters() {
    char line[1024];
    cout << "Кількість майстрів (від 1 до 5): ";
    if (!readLine(line, sizeof(line))) return NULL;
    int n = parseChoice(line, 5);
    if (n == 0) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5." << endl;
        return NULL;
    }
    cout << "Імена майстрів через пробіл: ";
    if (!readLine(line, sizeof(line))) return NULL;
    char names[5][24];
    int count = 0;
    bool ok = true;
    const char *p = line;
    while (true) {
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '\0') break;
        char word[64];
        int len = 0;
        while (*p != '\0' && *p != ' ' && *p != '\t') {
            if (len < 63) word[len++] = *p;
            p++;
        }
        word[len] = '\0';
        bool good = len >= 1 && len <= 23;
        for (int i = 0; i < len && good; i++) if (!isLatin(word[i])) good = false;
        if (!good || count >= n) {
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
    return buildRing(names, n);
}

int main() {
    Shop shop;
    initList(shop.journal);
    shop.queue.head = NULL;
    shop.queue.size = 0;
    shop.actions = NULL;
    shop.nextId = 101;
    shop.ring = readMasters();
    if (shop.ring == NULL) return 0;
    shop.nextMaster = shop.ring;

    char line[256];
    while (true) {
        printMenu();
        cout << "Ваш вибір: ";
        if (!readLine(line, sizeof(line))) break;
        if (!onlyDigits(line)) {
            cout << "Помилка: введіть номер пункту меню." << endl;
            continue;
        }
        if (strcmp(line, "0") == 0) break;
        if (strlen(line) != 1 || line[0] > '8') {
            cout << "Помилка: пункту " << line << " немає в меню." << endl;
            continue;
        }
        switch (line[0]) {
            case '1': addOrder(shop); break;
            case '2': showJournal(shop); break;
            case '3': assignOrder(shop); break;
            case '4': finishRepair(shop); break;
            case '5': deleteOrder(shop); break;
            case '6': undoAction(shop); break;
            case '7': showReport(shop); break;
            case '8': reverseJournal(shop); break;
        }
        if (g_eof) break;
    }

    // Звільнення пам'яті
    freeQueue(shop.queue);
    freeList(shop.journal);
    freeActions(shop.actions);
    freeRing(shop.ring);
    return 0;
}