#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionType { ADD, DEL };

struct Money {
    int hrn;
    int kop;
};

struct Date {
    int d, m, y;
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

struct Master {
    char name[24];
    int done;
    Money revenue;
    Master *next;
};

struct Action {
    ActionType kind;
    Order copy;
    Action *next;
};

struct NumNode {
    Money value;
    bool whole;
    NumNode *next;
};

Money operator+(const Money &a, const Money &b) {
    Money r;
    int kop = a.kop + b.kop;
    r.hrn = a.hrn + b.hrn + kop / 100;
    r.kop = kop % 100;
    return r;
}

Money operator-(const Money &a, const Money &b) {
    int d = (a.hrn * 100 + a.kop) - (b.hrn * 100 + b.kop);
    Money r;
    r.hrn = d / 100;
    r.kop = d % 100;
    return r;
}

Money operator*(const Money &a, int n) {
    int k = (a.hrn * 100 + a.kop) * n;
    Money r;
    r.hrn = k / 100;
    r.kop = k % 100;
    return r;
}

bool operator<(const Money &a, const Money &b) {
    if (a.hrn != b.hrn) return a.hrn < b.hrn;
    return a.kop < b.kop;
}

ostream &operator<<(ostream &os, const Money &m) {
    os << m.hrn << '.' << setfill('0') << setw(2) << m.kop << setfill(' ');
    return os;
}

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

ostream &operator<<(ostream &os, const Order &o) {
    char id[16], date[16], det[32], pr[8], price[16];
    sprintf(id, "%d", o.id);
    sprintf(date, "%02d.%02d.%04d", o.date.d, o.date.m, o.date.y);
    if (o.type == DeviceType::PHONE) sprintf(det, "IMEI %06d", o.info.imei);
    else if (o.type == DeviceType::LAPTOP) sprintf(det, "SN %s", o.info.serial);
    else sprintf(det, "%d inch", o.info.inches);
    sprintf(pr, "%d", o.priority);
    sprintf(price, "%d.%02d", o.price.hrn, o.price.kop);
    os << "| " << right << setw(3) << id
       << " | " << left << setw(15) << o.client.name
       << " | " << left << setw(10) << o.client.phone
       << " | " << left << setw(10) << date
       << " | " << left << setw(6) << typeName(o.type)
       << " | " << left << setw(14) << det
       << " | " << right << setw(2) << pr
       << " | " << left << setw(7) << statusName(o.status)
       << " | " << right << setw(9) << price << " |";
    return os;
}

bool readLine(char *s, int n) {
    if (cin.getline(s, n)) return true;
    return false;
}

void trim(char *s) {
    int i = 0;
    while (s[i] == ' ' || s[i] == '\t') i++;
    int j = 0;
    while (s[i]) s[j++] = s[i++];
    s[j] = 0;
    while (j > 0 && (s[j - 1] == ' ' || s[j - 1] == '\t')) s[--j] = 0;
}

bool parseInt(const char *s, int &out) {
    while (*s == ' ' || *s == '\t') s++;
    if (*s < '0' || *s > '9') return false;
    long v = 0;
    while (*s >= '0' && *s <= '9') {
        v = v * 10 + (*s - '0');
        if (v > 2000000000L) return false;
        s++;
    }
    while (*s == ' ' || *s == '\t') s++;
    if (*s) return false;
    out = (int)v;
    return true;
}

bool ask(const char *prompt, char *buf, int n) {
    cout << prompt << flush;
    return readLine(buf, n);
}

bool latinWord(const char *s, int lo, int hi) {
    int n = (int)strlen(s);
    if (n < lo || n > hi) return false;
    for (int i = 0; i < n; i++) {
        char c = s[i];
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))) return false;
    }
    return true;
}

bool allDigits(const char *s, int n) {
    if ((int)strlen(s) != n) return false;
    for (int i = 0; i < n; i++)
        if (s[i] < '0' || s[i] > '9') return false;
    return true;
}

bool leap(int y) {
    return y % 400 == 0 || (y % 4 == 0 && y % 100 != 0);
}

bool parseDate(const char *s, Date &d) {
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (s[i] < '0' || s[i] > '9') return false;
    }
    d.d = (s[0] - '0') * 10 + (s[1] - '0');
    d.m = (s[3] - '0') * 10 + (s[4] - '0');
    d.y = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
    if (d.y < 2000 || d.y > 2099 || d.m < 1 || d.m > 12 || d.d < 1) return false;
    int md[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (d.m == 2 && leap(d.y)) md[2] = 29;
    return d.d <= md[d.m];
}

bool dateFormat(const char *s) {
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (s[i] < '0' || s[i] > '9') return false;
    }
    return true;
}

void initList(OrderList &list) {
    list.head = list.tail = nullptr;
    list.size = 0;
}

OrderNode *addTail(OrderList &list, const Order &o) {
    OrderNode *node = new OrderNode;
    node->data = o;
    node->next = nullptr;
    node->prev = list.tail;
    if (list.tail) list.tail->next = node;
    else list.head = node;
    list.tail = node;
    list.size++;
    return node;
}

void removeNode(OrderList &list, OrderNode *node) {
    if (node->prev) node->prev->next = node->next;
    else list.head = node->next;
    if (node->next) node->next->prev = node->prev;
    else list.tail = node->prev;
    delete node;
    list.size--;
}

OrderNode *findById(const OrderList &list, int id) {
    for (OrderNode *p = list.head; p; p = p->next)
        if (p->data.id == id) return p;
    return nullptr;
}

void reverseList(OrderList &list) {
    OrderNode *p = list.head;
    while (p) {
        OrderNode *n = p->next;
        p->next = p->prev;
        p->prev = n;
        p = n;
    }
    OrderNode *tmp = list.head;
    list.head = list.tail;
    list.tail = tmp;
}

void freeList(OrderList &list) {
    while (list.head) {
        OrderNode *n = list.head->next;
        delete list.head;
        list.head = n;
    }
    list.tail = nullptr;
    list.size = 0;
}

int qSize(const QNode *h) {
    int n = 0;
    while (h) {
        n++;
        h = h->next;
    }
    return n;
}

void enqueue(QNode *&head, Order *o) {
    QNode *node = new QNode;
    node->order = o;
    node->next = nullptr;
    QNode *prev = nullptr;
    QNode *cur = head;
    while (cur && cur->order->priority >= o->priority) {
        prev = cur;
        cur = cur->next;
    }
    node->next = cur;
    if (!prev) head = node;
    else prev->next = node;
}

void removeQ(QNode *&head, Order *o) {
    QNode *prev = nullptr;
    QNode *cur = head;
    while (cur && cur->order != o) {
        prev = cur;
        cur = cur->next;
    }
    if (!cur) return;
    if (!prev) head = cur->next;
    else prev->next = cur->next;
    delete cur;
}

void freeQ(QNode *&head) {
    while (head) {
        QNode *n = head->next;
        delete head;
        head = n;
    }
}

void pushAct(Action *&top, ActionType kind, const Order &o) {
    Action *a = new Action;
    a->kind = kind;
    a->copy = o;
    a->next = top;
    top = a;
}

void freeAct(Action *&top) {
    while (top) {
        Action *n = top->next;
        delete top;
        top = n;
    }
}

void freeMasters(Master *first) {
    if (!first) return;
    Master *p = first->next;
    while (p != first) {
        Master *n = p->next;
        delete p;
        p = n;
    }
    delete first;
}

void freeNums(NumNode *&top) {
    while (top) {
        NumNode *n = top->next;
        delete top;
        top = n;
    }
}

void pushNum(NumNode *&top, const Money &v, bool whole) {
    NumNode *n = new NumNode;
    n->value = v;
    n->whole = whole;
    n->next = top;
    top = n;
}

bool popNum(NumNode *&top, Money &v, bool &whole) {
    if (!top) return false;
    v = top->value;
    whole = top->whole;
    NumNode *n = top->next;
    delete top;
    top = n;
    return true;
}

int countNums(const NumNode *top) {
    int n = 0;
    while (top) {
        n++;
        top = top->next;
    }
    return n;
}

bool overLimit(const Money &m) {
    return m.hrn > 100000 || (m.hrn == 100000 && m.kop > 0);
}

bool isZero(const Money &m) {
    return m.hrn == 0 && m.kop == 0;
}

bool parseMoney(const char *t, Money &m, bool &whole) {
    int i = 0;
    int digs = 0;
    int hrn = 0;
    if (t[0] < '0' || t[0] > '9') return false;
    while (t[i] >= '0' && t[i] <= '9') {
        digs++;
        if (digs > 6) return false;
        hrn = hrn * 10 + (t[i] - '0');
        i++;
    }
    int kop = 0;
    whole = true;
    if (t[i] == '.') {
        whole = false;
        i++;
        int kd = 0;
        if (t[i] < '0' || t[i] > '9') return false;
        while (t[i] >= '0' && t[i] <= '9') {
            kd++;
            if (kd > 2) return false;
            kop = kop * 10 + (t[i] - '0');
            i++;
        }
        if (kd == 1) kop *= 10;
    }
    if (t[i] != '\0') return false;
    m.hrn = hrn;
    m.kop = kop;
    return true;
}

bool evalRPN(const char *expr, Money &res) {
    NumNode *st = nullptr;
    int i = 0;
    bool any = false;
    while (expr[i]) {
        while (expr[i] == ' ' || expr[i] == '\t') i++;
        if (!expr[i]) break;
        any = true;
        char tok[64];
        int k = 0;
        while (expr[i] && expr[i] != ' ' && expr[i] != '\t') {
            if (k < 63) tok[k++] = expr[i];
            i++;
        }
        tok[k] = 0;
        if (strcmp(tok, "+") == 0 || strcmp(tok, "-") == 0 || strcmp(tok, "*") == 0) {
            Money b, a;
            bool wb, wa;
            if (!popNum(st, b, wb) || !popNum(st, a, wa)) {
                cout << "Помилка у виразі: для операції «" << tok << "» бракує чисел.\n";
                freeNums(st);
                return false;
            }
            if (tok[0] == '*') {
                if (!wb || b.kop != 0 || b.hrn < 1 || b.hrn > 100) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                    freeNums(st);
                    return false;
                }
                Money r = a * b.hrn;
                if (overLimit(r)) {
                    cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                    freeNums(st);
                    return false;
                }
                pushNum(st, r, false);
            } else if (tok[0] == '+') {
                Money r = a + b;
                if (overLimit(r)) {
                    cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                    freeNums(st);
                    return false;
                }
                pushNum(st, r, false);
            } else {
                int d = (a.hrn * 100 + a.kop) - (b.hrn * 100 + b.kop);
                if (d < 0) {
                    cout << "Помилка у виразі: проміжний результат від'ємний.\n";
                    freeNums(st);
                    return false;
                }
                Money r;
                r.hrn = d / 100;
                r.kop = d % 100;
                if (overLimit(r)) {
                    cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                    freeNums(st);
                    return false;
                }
                pushNum(st, r, false);
            }
        } else {
            Money m;
            bool whole = false;
            if (!parseMoney(tok, m, whole)) {
                cout << "Помилка у виразі: «" << tok << "» не є числом або операцією.\n";
                freeNums(st);
                return false;
            }
            if (overLimit(m)) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                freeNums(st);
                return false;
            }
            pushNum(st, m, whole);
        }
    }
    if (!any) {
        cout << "Помилка у виразі: порожній вираз.\n";
        return false;
    }
    int left = countNums(st);
    if (left != 1) {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << left << ", а має бути одне.\n";
        freeNums(st);
        return false;
    }
    bool w;
    popNum(st, res, w);
    if (isZero(res)) {
        cout << "Помилка у виразі: кінцевий результат 0.00.\n";
        return false;
    }
    return true;
}

const char *SEP =
    "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
const char *HDR =
    "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |";

void showJournal(const OrderList &list, const QNode *q) {
    if (!list.head) {
        cout << "Журнал порожній.\n";
        return;
    }
    cout << SEP << "\n" << HDR << "\n" << SEP << "\n";
    for (const OrderNode *p = list.head; p; p = p->next) cout << p->data << "\n";
    cout << SEP << "\n";
    cout << "Усього замовлень: " << list.size << ", у черзі на ремонт: " << qSize(q) << "\n";
}

bool readId(int &id) {
    char line[4096];
    if (!ask("Номер замовлення: ", line, 4096)) return false;
    if (!parseInt(line, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        id = -1;
    }
    return true;
}

int addOrder(OrderList &list, QNode *&q, Action *&acts, int &nextId) {
    char line[4096];
    Order o;
    memset(&o, 0, sizeof(o));
    if (!ask("Ім'я клієнта: ", line, 4096)) return -1;
    trim(line);
    if (!latinWord(line, 1, 15)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return 0;
    }
    strcpy(o.client.name, line);
    if (!ask("Телефон (10 цифр): ", line, 4096)) return -1;
    trim(line);
    if (!(allDigits(line, 10) && line[0] == '0')) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return 0;
    }
    strcpy(o.client.phone, line);
    if (!ask("Дата прийому (ДД.ММ.РРРР): ", line, 4096)) return -1;
    trim(line);
    if (!dateFormat(line)) {
        cout << "Помилка: дата має бути у форматі ДД.ММ.РРРР.\n";
        return 0;
    }
    if (!parseDate(line, o.date)) {
        cout << "Помилка: некоректна дата.\n";
        return 0;
    }
    if (!ask("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ", line, 4096)) return -1;
    int type = 0;
    if (!parseInt(line, type) || type < 1 || type > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";
        return 0;
    }
    o.type = (DeviceType)type;
    if (o.type == DeviceType::PHONE) {
        if (!ask("Останні 6 цифр IMEI: ", line, 4096)) return -1;
        trim(line);
        if (!allDigits(line, 6)) {
            cout << "Помилка: потрібно рівно 6 цифр.\n";
            return 0;
        }
        o.info.imei = 0;
        for (int i = 0; i < 6; i++) o.info.imei = o.info.imei * 10 + (line[i] - '0');
    } else if (o.type == DeviceType::LAPTOP) {
        if (!ask("Серійний номер: ", line, 4096)) return -1;
        trim(line);
        int n = (int)strlen(line);
        bool ok = n >= 1 && n <= 11;
        for (int i = 0; ok && i < n; i++) {
            char c = line[i];
            if (!((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))) ok = false;
        }
        if (!ok) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр.\n";
            return 0;
        }
        strcpy(o.info.serial, line);
    } else {
        if (!ask("Діагональ (від 19 до 100): ", line, 4096)) return -1;
        int inches = 0;
        if (!parseInt(line, inches) || inches < 19 || inches > 100) {
            cout << "Помилка: діагональ має бути від 19 до 100.\n";
            return 0;
        }
        o.info.inches = inches;
    }
    if (!ask("Опис несправності: ", line, 4096)) return -1;
    int bytes = (int)strlen(line);
    if (bytes < 1 || bytes > 80) {
        cout << "Помилка: опис має містити від 1 до 80 байтів.\n";
        return 0;
    }
    strcpy(o.problem, line);
    if (!ask("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ", line, 4096)) return -1;
    if (!parseInt(line, o.priority) || o.priority < 1 || o.priority > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return 0;
    }
    if (!ask("Вартість (обернений польський запис): ", line, 4096)) return -1;
    if (!evalRPN(line, o.price)) return 0;
    o.id = nextId++;
    o.status = Status::WAITING;
    o.master[0] = 0;
    OrderNode *node = addTail(list, o);
    enqueue(q, &node->data);
    pushAct(acts, ActionType::ADD, node->data);
    cout << "Замовлення №" << node->data.id << " додано: вартість " << node->data.price
         << " грн, у черзі на ремонт: " << qSize(q) << ".\n";
    return 1;
}

void giveToMaster(QNode *&q, Master *&cur) {
    if (!q) {
        cout << "Черга на ремонт порожня.\n";
        return;
    }
    QNode *node = q;
    q = q->next;
    Order *o = node->order;
    delete node;
    o->status = Status::REPAIR;
    strcpy(o->master, cur->name);
    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority
         << ") передано майстру " << cur->name << ".\n";
    cout << "Несправність: " << o->problem << "\n";
    cout << "У черзі залишилось: " << qSize(q) << "\n";
    cur = cur->next;
}

Master *findMaster(Master *first, const char *name) {
    Master *p = first;
    do {
        if (strcmp(p->name, name) == 0) return p;
        p = p->next;
    } while (p != first);
    return nullptr;
}

int finishRepair(OrderList &list, Master *first) {
    int id;
    if (!readId(id)) return -1;
    if (id < 0) return 0;
    OrderNode *node = findById(list, id);
    if (!node) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return 0;
    }
    if (node->data.status == Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру.\n";
        return 0;
    }
    if (node->data.status == Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено.\n";
        return 0;
    }
    node->data.status = Status::DONE;
    Master *m = findMaster(first, node->data.master);
    m->done++;
    m->revenue = m->revenue + node->data.price;
    cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name
         << ": виконано " << m->done << ", виручка " << m->revenue << " грн.\n";
    return 1;
}

int deleteOrder(OrderList &list, QNode *&q, Action *&acts) {
    int id;
    if (!readId(id)) return -1;
    if (id < 0) return 0;
    OrderNode *node = findById(list, id);
    if (!node) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return 0;
    }
    if (node->data.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return 0;
    }
    Order copy = node->data;
    removeQ(q, &node->data);
    removeNode(list, node);
    pushAct(acts, ActionType::DEL, copy);
    cout << "Замовлення №" << id << " видалено. У журналі: " << list.size
         << ", у черзі: " << qSize(q) << ".\n";
    return 1;
}

void undo(OrderList &list, QNode *&q, Action *&acts) {
    if (!acts) {
        cout << "Немає дій для скасування.\n";
        return;
    }
    Action *a = acts;
    acts = acts->next;
    if (a->kind == ActionType::ADD) {
        OrderNode *node = findById(list, a->copy.id);
        if (!node || node->data.status != Status::WAITING) {
            cout << "Додавання замовлення №" << a->copy.id
                 << " скасувати неможливо: його вже передано майстру.\n";
        } else {
            int id = node->data.id;
            removeQ(q, &node->data);
            removeNode(list, node);
            cout << "Скасовано додавання замовлення №" << id << ".\n";
        }
    } else {
        OrderNode *node = addTail(list, a->copy);
        enqueue(q, &node->data);
        cout << "Скасовано видалення замовлення №" << a->copy.id
             << ": його повернуто в кінець журналу і в чергу.\n";
    }
    delete a;
}

bool worse(const Order *x, const Order *y) {
    if (x->price < y->price) return true;
    if (y->price < x->price) return false;
    return x->id > y->id;
}

void sortByPrice(Order **a, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (worse(a[j], a[j + 1])) {
                Order *t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
            }
        }
    }
}

Money revenue(const OrderNode *p) {
    if (!p) {
        Money z;
        z.hrn = 0;
        z.kop = 0;
        return z;
    }
    Money rest = revenue(p->next);
    if (p->data.status == Status::DONE) return p->data.price + rest;
    return rest;
}

void report(const OrderList &list, Master *cur) {
    if (list.size == 0) {
        cout << "Журнал порожній.\n";
    } else {
        Order **a = new Order *[list.size];
        int n = 0;
        for (OrderNode *p = list.head; p; p = p->next) a[n++] = &p->data;
        sortByPrice(a, n);
        cout << "Замовлення за вартістю:\n";
        for (int i = 0; i < n; i++) {
            char price[16];
            sprintf(price, "%d.%02d", a[i]->price.hrn, a[i]->price.kop);
            cout << "  №" << a[i]->id << right << setw(11) << price << " грн  "
                 << statusName(a[i]->status) << "\n";
        }
        Money diff = a[0]->price - a[n - 1]->price;
        cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн\n";
        delete[] a;
    }
    cout << "Виручка за завершеними ремонтами: " << revenue(list.head) << " грн\n";
    cout << "Майстри, починаючи з наступного в черзі:\n";
    Master *p = cur;
    do {
        cout << "  " << left << setw(13) << p->name << "виконано: " << p->done
             << ", виручка: " << p->revenue << " грн\n";
        p = p->next;
    } while (p != cur);
}

void doReverse(OrderList &list) {
    if (!list.head) {
        cout << "Журнал порожній.\n";
        return;
    }
    reverseList(list);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head->data.id
         << ", останнім №" << list.tail->data.id << ".\n";
}

void menu() {
    cout << "1. Додати замовлення\n"
         << "2. Журнал замовлень\n"
         << "3. Видати замовлення майстру\n"
         << "4. Завершити ремонт\n"
         << "5. Видалити замовлення\n"
         << "6. Скасувати останню дію\n"
         << "7. Звіт\n"
         << "8. Розвернути журнал\n"
         << "0. Вийти\n";
}

bool loadMasters(Master *&first) {
    char line[4096];
    if (!ask("Кількість майстрів (від 1 до 5): ", line, 4096)) return false;
    int n = 0;
    if (!parseInt(line, n) || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5.\n";
        return false;
    }
    if (!ask("Імена майстрів через пробіл: ", line, 4096)) return false;
    char names[5][24];
    int count = 0;
    bool format = true;
    int i = 0;
    while (line[i]) {
        while (line[i] == ' ' || line[i] == '\t') i++;
        if (!line[i]) break;
        char word[64];
        int k = 0;
        bool cut = false;
        while (line[i] && line[i] != ' ' && line[i] != '\t') {
            if (k < 63) word[k++] = line[i];
            else cut = true;
            i++;
        }
        word[k] = 0;
        if (cut || !latinWord(word, 1, 23) || count >= n) format = false;
        if (count < 5 && k < 24) strcpy(names[count], word);
        count++;
    }
    if (!format || count != n) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів.\n";
        return false;
    }
    for (int a = 0; a < n; a++) {
        for (int b = a + 1; b < n; b++) {
            if (strcmp(names[a], names[b]) == 0) {
                cout << "Помилка: імена майстрів не повинні повторюватися.\n";
                return false;
            }
        }
    }
    Master *prev = nullptr;
    for (int t = 0; t < n; t++) {
        Master *m = new Master;
        strcpy(m->name, names[t]);
        m->done = 0;
        m->revenue.hrn = 0;
        m->revenue.kop = 0;
        m->next = nullptr;
        if (!first) first = m;
        else prev->next = m;
        prev = m;
    }
    prev->next = first;
    return true;
}

int main() {
    Master *first = nullptr;
    if (!loadMasters(first)) return 0;
    OrderList list;
    initList(list);
    QNode *q = nullptr;
    Action *acts = nullptr;
    Master *cur = first;
    int nextId = 101;
    char line[4096];
    while (true) {
        menu();
        if (!ask("Ваш вибір: ", line, 4096)) break;
        int cmd = 0;
        if (!parseInt(line, cmd)) {
            cout << "Помилка: введіть номер пункту меню.\n";
            continue;
        }
        if (cmd == 0) break;
        int rc = 0;
        if (cmd == 1) rc = addOrder(list, q, acts, nextId);
        else if (cmd == 2) showJournal(list, q);
        else if (cmd == 3) giveToMaster(q, cur);
        else if (cmd == 4) rc = finishRepair(list, first);
        else if (cmd == 5) rc = deleteOrder(list, q, acts);
        else if (cmd == 6) undo(list, q, acts);
        else if (cmd == 7) report(list, cur);
        else if (cmd == 8) doReverse(list);
        else cout << "Помилка: пункту " << cmd << " немає в меню.\n";
        if (rc < 0) break;
    }
    freeQ(q);
    freeAct(acts);
    freeList(list);
    freeMasters(first);
    return 0;
}
