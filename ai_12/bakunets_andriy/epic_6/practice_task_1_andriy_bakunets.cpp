#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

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
    Order *ord;
    QNode *next;
};

struct Master {
    char name[24];
    int done;
    Money revenue;
    Master *next;
};

struct Action {
    ActionType type;
    Order data;
    Action *next;
};

struct NumNode {
    Money val;
    NumNode *next;
};

OrderList journal = {nullptr, nullptr, 0};
QNode *qFront = nullptr;
int qCount = 0;
Master *ring = nullptr;
Master *turn = nullptr;
int masterCount = 0;
char masterNames[5][24];
Action *actions = nullptr;
int nextId = 101;

long long vkopiyki(const Money &m) {  // перетворюємо на копійки
    return (long long)m.hrn * 100 + m.kop;
}

Money zkopiyki(long long c) { // перетворюємо на гривні та копійки
    Money m;
    m.hrn = (int)(c / 100);
    m.kop = (int)(c % 100);
    return m;
}

Money operator+(const Money &a, const Money &b) {
    return zkopiyki(vkopiyki(a) + vkopiyki(b));
}

Money operator-(const Money &a, const Money &b) {
    return zkopiyki(vkopiyki(a) - vkopiyki(b));
}

Money operator*(const Money &a, int k) {
    return zkopiyki(vkopiyki(a) * k);
}

bool operator<(const Money &a, const Money &b) {
    return vkopiyki(a) < vkopiyki(b);
}

void mtext(const Money &m, char *buf) { 
    sprintf(buf, "%d.%02d", m.hrn, m.kop);
}

ostream &operator<<(ostream &os, const Money &m) { // виводимо у форматі , де os - це потипу cout 
    char buf[32];
    mtext(m, buf);
    os << buf;
    return os;
}

bool tooBig(const Money &m) {
    return vkopiyki(m) > 10000000LL;     // 100000.00 грн , LL - лонг лонг, дозволяє не створювати додаткову змінну для перевірки
}

int read (char *buf, int size) { // валідація вводу рядка, перевірка на кінець файлу та помилки
    cin.getline(buf, size);
    if (cin.eof()) {
        return -1;
    }
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        return 0;
    }
    return 1;
}

bool valid(const char *s, int maxLen, int &out) { // валідація вводу числа, перевірка на довжину та наявність лише цифр
    int len = strlen(s);
    if (len == 0 || len > maxLen) {
        return false;
    }
    out = 0;
    for (int i = 0; i < len; i++) {
        if (!isdigit((unsigned char)s[i])) {
            return false;
        }
        out = out * 10 + (s[i] - '0'); 
    }
    return true;
}

bool LatinWord(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool Latin(const char *s) {
    int len = strlen(s);
    if (len == 0) {
        return false;
    }
    for (int i = 0; i < len; i++) {
        if (!LatinWord(s[i])) {
            return false;
        }
    }
    return true;
}

bool checkName(const char *s) {
    int len = strlen(s);
    return len >= 1 && len <= 15 && Latin(s);
}

bool checkPhone(const char *s) {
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

bool checkSerial(const char *s) {
    int len = strlen(s);
    if (len < 1 || len > 11) {
        return false;
    }
    for (int i = 0; i < len; i++) {
        bool upper = (s[i] >= 'A' && s[i] <= 'Z');
        bool digit = isdigit((unsigned char)s[i]); 
        if (!upper && !digit) {
            return false;
        }
    }
    return true;
}

bool visokos(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int daysInMonth(const Date &d) {
    int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (d.month == 2 && visokos(d.year)) {
        return 29;
    }
    return days[d.month - 1];
}

bool validDate(const char *s, Date &d) {
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.') {
        printf("Помилка: дата має формат ДД.ММ.РРРР.\n");
        return false;
    }
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) {
            continue;
        }
        if (!isdigit((unsigned char)s[i])) {
            printf("Помилка: дата має формат ДД.ММ.РРРР.\n");
            return false;
        }
    }
    d.day = (s[0] - '0') * 10 + (s[1] - '0');
    d.month = (s[3] - '0') * 10 + (s[4] - '0');
    d.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
    if (d.year < 2000 || d.year > 2099 || d.month < 1 || d.month > 12 || d.day < 1 || d.day > daysInMonth(d)) {
        printf("Помилка: некоректна дата.\n");
        return false;
    }
    return true;
}

void pushNum(NumNode *&top, Money v) { // додаємо число у стек
    top = new NumNode{v, top};
}

Money popNum(NumNode *&top) { // видаляємо число зі стеку та повертаємо його
    Money v = top->val;
    NumNode *nxt = top->next;
    delete top;
    top = nxt;
    return v;
}

void freeNums(NumNode *&top) { // звільняємо пам'ять, яку займає стек
    while (top != nullptr) {
        NumNode *nxt = top->next;
        delete top;
        top = nxt;
    }
}

int validMoney(const char *s, Money &m) { 
    const char *dot = strchr(s, '.');

    int intLen;
    if (dot != nullptr) {
        intLen = (int)(dot - s);
    }
    else {
        intLen = (int)strlen(s);
    }

    if (intLen == 0) {
        return 1;
    }
    if (intLen > 6) {
        return 2;
    }

    int hrn = 0;
    for (int i = 0; i < intLen; i++) {
        if (!isdigit((unsigned char)s[i])) {
            return 1;
        }
        hrn = hrn * 10 + (s[i] - '0');
    }

    int kop = 0;
    if (dot != nullptr) {
        int fracLen = strlen(dot + 1);
        if (fracLen == 0) {
            return 1;
        }
        if (fracLen > 2) {
            return 3;
        }
        for (int i = 1; i <= fracLen; i++) {
            if (!isdigit((unsigned char)dot[i])) {
                return 1;
            }
            kop = kop * 10 + (dot[i] - '0');
        }
        if (fracLen == 1) {
            kop = kop * 10;
        }
    }

    m.hrn = hrn;
    m.kop = kop;
    return 0;
}

bool evalRPN(const char *expr, Money &res) { // чи можливо зробити обернений польський запис, якщо так - то результат повертається через &res
    NumNode *numTop = nullptr;
    int count = 0;
    char tok[64];
    int used = 0;
    const char *p = expr;
    bool ok = true;
    bool any = false;

    while (ok && sscanf(p, "%63s%n", tok, &used) == 1) { // sscanf зчитує токен з рядка, а не з вводу
        any = true;
        p += used;
        if (strcmp(tok, "+") == 0 || strcmp(tok, "-") == 0 || strcmp(tok, "*") == 0) {
            if (count < 2) {
                printf("Помилка у виразі: для операції «%s» бракує чисел.\n", tok);
                ok = false;
                break;
            }
            Money b = popNum(numTop);
            Money a = popNum(numTop);
            count -= 2;
            Money r;

            if (tok[0] == '*') {
                if (b.kop != 0 || b.hrn < 1 || b.hrn > 100) {
                    printf("Помилка у виразі: множник має бути цілим числом від 1 до 100.\n");
                    ok = false;
                    break;
                }
                r = a * b.hrn;
            }
            else if (tok[0] == '+') {
                r = a + b;
            }
            else {
                if (a < b) {
                    printf("Помилка у виразі: проміжний результат від'ємний.\n");
                    ok = false;
                    break;
                }
                r = a - b;
            }

            if (tooBig(r)) {
                printf("Помилка у виразі: сума перевищує 100000.00 грн.\n");
                ok = false;
                break;
            }
            pushNum(numTop, r);
            count++;
        }
        else {
            Money v;
            int code = validMoney(tok, v);
            if (code == 1) {
                printf("Помилка у виразі: «%s» не є числом або операцією.\n", tok);
                ok = false;
                break;
            }
            if (code == 2) {
                printf("Помилка у виразі: число «%s» має до 6 цифр цілої частини.\n", tok);
                ok = false;
                break;
            }
            if (code == 3) {
                printf("Помилка у виразі: число «%s» має до 2 цифр після крапки.\n", tok);
                ok = false;
                break;
            }
            if (tooBig(v)) {
                printf("Помилка у виразі: сума перевищує 100000.00 грн.\n");
                ok = false;
                break;
            }
            pushNum(numTop, v);
            count++;
        }
    }

    if (ok && !any) {
        printf("Помилка у виразі: порожній вираз.\n");
        ok = false;
    }
    if (ok && count != 1) {
        printf("Помилка у виразі: у стеку залишилось чисел: %d, а має бути одне.\n", count);
        ok = false;
    }
    if (ok && vkopiyki(numTop->val) == 0) {
        printf("Помилка у виразі: кінцевий результат 0.00 грн.\n");
        ok = false;
    }
    if (ok) {
        res = numTop->val;
    }

    freeNums(numTop);
    return ok;
}

OrderNode *findById(const OrderList &list, int id) { // шукаємо замовлення за id, повертаємо вказівник на вузол або nullptr
    OrderNode *p = list.head;
    while (p != nullptr && p->data.id != id) p = p->next;
    return p;
}

OrderNode *appendOrder(const Order &o) { // додаємо замовлення в кінець списку, повертаємо вказівник на новий вузол
    OrderNode *n = new OrderNode{o, journal.tail, nullptr};
    if (journal.tail != nullptr) {
        journal.tail->next = n;
    }
    else {
        journal.head = n;
    }
    journal.tail = n;
    journal.size++;
    return n;
}

void unlinkOrder(OrderNode *n) { // видаляємо вузол зі списку 
    if (n->prev != nullptr) {
        n->prev->next = n->next;
    }
    else {
        journal.head = n->next;
    }

    if (n->next != nullptr) {
        n->next->prev = n->prev;
    }
    else {
        journal.tail = n->prev;
    }

    journal.size--;
    delete n;
}

void enqueueOrder(Order *o) { // додаємо замовлення в чергу за пріоритетом
    QNode *node = new QNode{o, nullptr};
    QNode *prev = nullptr;
    QNode *cur = qFront;
    while (cur != nullptr && cur->ord->priority >= o->priority) {
        prev = cur;
        cur = cur->next;
    }
    node->next = cur;
    if (prev != nullptr) {
        prev->next = node;
    }
    else {
        qFront = node;
    }
    qCount++;
}

Order *dequeueOrder() { // видаляємо перше замовлення з черги та повертаємо його
    QNode *p = qFront;
    Order *o = p->ord;
    qFront = p->next;
    delete p;
    qCount--;
    return o;
}

void removeFromQueue(const Order *o) {  // видаляємо певне замовлення з черги
    QNode *prev = nullptr;
    QNode *cur = qFront;
    while (cur != nullptr && cur->ord != o) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr) {
        return;
    }
    if (prev != nullptr) {
        prev->next = cur->next;
    }
    else {
        qFront = cur->next;
    }
    delete cur;
    qCount--;
}

void buildRing(int n) { // кільце майстрів
    Master *last = nullptr;
    for (int i = 0; i < n; i++) {
        Master *m = new Master;
        strcpy(m->name, masterNames[i]);
        m->done = 0;
        m->revenue = zkopiyki(0);
        if (ring == nullptr) {
            ring = m;
        }
        else {
            last->next = m;
        }
        last = m;
        m->next = ring;
    }
    turn = ring;
    masterCount = n;
}

Master *findMaster(const char *name) {
    if (ring == nullptr) {
        return nullptr;
    }
    Master *m = ring;
    do {
        if (strcmp(m->name, name) == 0) {
            return m;
        }
        m = m->next;
    } while (m != ring); // поки не повернемось до початку кільця
    return nullptr;
}

Master *nextMaster() {
    Master *m = turn;
    turn = turn->next;
    return m;
}

void freeMasters() { // звільняємо пам'ять, яку займає кільце майстрів
    if (ring == nullptr) {
        return;
    }
    Master *m = ring;
    for (int i = 0; i < masterCount; i++) {
        Master *nxt = m->next;
        delete m;
        m = nxt;
    }
    ring = nullptr;
    turn = nullptr;
    masterCount = 0;
}

void pushAction(ActionType t, const Order &o) { // додаємо дію у стек дій
    actions = new Action{t, o, actions};
}

const char *typeName(DeviceType t) { // повертаємо назву типу пристрою
    if (t == DeviceType::PHONE) {
        return "PHONE";
    }
    if (t == DeviceType::LAPTOP) {
        return "LAPTOP";
    }
    return "TV";
}

const char *statusName(Status s) { // повертаємо назву статусу замовлення
    if (s == Status::WAITING) {
        return "WAITING";
    }
    if (s == Status::REPAIR) {
        return "REPAIR";
    }
    return "DONE";
}

void dtext(const Order &o, char *buf) { // повертаємо текстову інформацію про пристрій
    if (o.type == DeviceType::PHONE) {
        sprintf(buf, "IMEI %06d", o.info.imei);
    }
    else if (o.type == DeviceType::LAPTOP) {
        sprintf(buf, "SN %s", o.info.serial);
    }
    else {
        sprintf(buf, "%d inch", o.info.inches);
    }
}

ostream &operator<<(ostream &os, const Order &o) { // виводимо замовлення у вигляді таблиці
    char det[32];
    char price[32];
    char line[256];
    dtext(o, det);
    mtext(o.price, price);
    sprintf(line, "| %3d | %-15s | %-10s | %02d.%02d.%04d | %-6s | %-14s | %2d | %-7s | %9s |", o.id, o.client.name, o.client.phone, o.date.day, o.date.month, o.date.year, typeName(o.type), det, o.priority, statusName(o.status), price);
    os << line; // sprintf формує рядок в масиві line, а потім виводимо його в потік os
    return os;
}

const char *SEP = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
const char *HEAD = "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |";

bool addOrder() { // додаємо замовлення, повертаємо true якщо успішно, false якщо помилка
    Order o;
    char line[256];
    int t;

    printf("Ім'я клієнта: ");
    if (read(line, 64) != 1 || !checkName(line)) { 
        printf("Помилка: ім'я має містити від 1 до 15 латинських літер.\n");
        return false;
    }
    strcpy(o.client.name, line);

    printf("Телефон (10 цифр): ");
    if (read(line, 32) != 1 || !checkPhone(line)) {
        printf("Помилка: телефон має складатися з 10 цифр і починатися з 0.\n");
        return false;
    }
    strcpy(o.client.phone, line);

    printf("Дата прийому (ДД.ММ.РРРР): ");
    if (read(line, 32) != 1) {
        printf("Помилка: дата має формат ДД.ММ.РРРР.\n");
        return false;
    }
    if (!validDate(line, o.date)) {
        return false;
    }

    printf("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ");
    if (read(line, 32) != 1 || !valid(line, 1, t) || t < 1 || t > 3) {
        printf("Помилка: тип має бути 1, 2 або 3.\n");
        return false;
    }
    o.type = (DeviceType)t;

    if (o.type == DeviceType::PHONE) {
        printf("Останні 6 цифр IMEI: ");
        if (read(line, 32) != 1 || strlen(line) != 6 || !valid(line, 6, o.info.imei)) {
            printf("Помилка: потрібно рівно 6 цифр.\n");
            return false;
        }
    }
    else if (o.type == DeviceType::LAPTOP) {
        printf("Серійний номер: ");
        if (read(line, 32) != 1 || !checkSerial(line)) {
            printf("Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр.\n");
            return false;
        }
        strcpy(o.info.serial, line);
    }
    else {
        printf("Діагональ, дюймів (від 19 до 100): ");
        int inch;
        if (read(line, 32) != 1 || !valid(line, 3, inch) || inch < 19 || inch > 100) {
            printf("Помилка: діагональ має бути від 19 до 100 дюймів.\n");
            return false;
        }
        o.info.inches = inch;
    }

    printf("Опис несправності: ");
    if (read(o.problem, 81) != 1 || strlen(o.problem) == 0) {
        printf("Помилка: опис має містити від 1 до 80 байтів.\n");
        return false;
    }

    printf("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ");
    if (read(line, 32) != 1 || !valid(line, 1, o.priority) || o.priority < 1 || o.priority > 3) {
        printf("Помилка: пріоритет має бути 1, 2 або 3.\n");
        return false;
    }

    printf("Вартість (обернений польський запис): ");
    if (read(line, 256) != 1) {
        printf("Помилка у виразі: вираз задовгий.\n");
        return false;
    }
    if (!evalRPN(line, o.price)) {
        return false;
    }

    o.id = nextId;
    nextId++;
    o.status = Status::WAITING;
    o.master[0] = '\0';

    OrderNode *node = appendOrder(o);
    enqueueOrder(&node->data);
    pushAction(ActionType::ADD, node->data);

    char buf[32];
    mtext(o.price, buf);
    printf("Замовлення №%d додано: вартість %s грн, у черзі на ремонт: %d.\n", o.id, buf, qCount);
    return true;
}

void printJournal() { // виводимо журнал замовлень
    if (journal.size == 0) {
        printf("Журнал порожній.\n");
        return;
    }
    printf("%s\n", SEP);
    printf("%s\n", HEAD);
    printf("%s\n", SEP);
    for (OrderNode *p = journal.head; p != nullptr; p = p->next)
        cout << p->data << "\n";
    printf("%s\n", SEP);
    printf("Усього замовлень: %d, у черзі на ремонт: %d\n", journal.size, qCount);
}

void assignOrder() { // передаємо замовлення майстру
    if (qFront == nullptr) {
        printf("Черга на ремонт порожня.\n");
        return;
    }
    Order *o = dequeueOrder();
    Master *m = nextMaster();
    o->status = Status::REPAIR;
    strcpy(o->master, m->name);

    printf("Замовлення №%d (пріоритет %d) передано майстру %s.\n", o->id, o->priority, m->name);
    printf("Несправність: %s\n", o->problem);
    printf("У черзі залишилось: %d\n", qCount);
}

bool readId(int &id) { // читаємо номер замовлення
    char line[32];
    printf("Номер замовлення: ");
    if (read(line, 32) != 1 || !valid(line, 6, id)) {
        printf("Помилка: номер замовлення має бути цілим числом.\n");
        return false;
    }
    return true;
}

void finishRepair() { // завершуємо ремонт замовлення
    int id;
    if (!readId(id)) {
        return;
    }

    OrderNode *node = findById(journal, id);
    if (node == nullptr) {
        printf("Замовлення №%d не знайдено.\n", id);
        return;
    }
    Order &o = node->data;
    if (o.status == Status::WAITING) {
        printf("Замовлення №%d ще не передано майстру.\n", id);
        return;
    }
    if (o.status == Status::DONE) {
        printf("Замовлення №%d уже завершено.\n", id);
        return;
    }

    Master *m = findMaster(o.master);
    o.status = Status::DONE;
    m->done++;
    m->revenue = m->revenue + o.price;

    char buf[32];
    mtext(m->revenue, buf);
    printf("Ремонт замовлення №%d завершено. Майстер %s: виконано %d, виручка %s грн.\n",
           id, m->name, m->done, buf);
}

void removeOrder() { // видаляємо замовлення з журналу та черги
    int id;
    if (!readId(id)) {
        return;
    }

    OrderNode *node = findById(journal, id);
    if (node == nullptr) {
        printf("Замовлення №%d не знайдено.\n", id);
        return;
    }
    if (node->data.status != Status::WAITING) {
        printf("Видалити можна лише замовлення, яке очікує в черзі.\n");
        return;
    }

    pushAction(ActionType::REMOVE, node->data);
    removeFromQueue(&node->data);
    unlinkOrder(node);
    printf("Замовлення №%d видалено. У журналі: %d, у черзі: %d.\n", id, journal.size, qCount);
}

void undoAction() { // скасовуємо останню дію
    if (actions == nullptr) {
        printf("Немає дій для скасування.\n");
        return;
    }
    Action *a = actions;
    actions = a->next;

    if (a->type == ActionType::ADD) {
        OrderNode *node = findById(journal, a->data.id);
        if (node == nullptr) {
            printf("Замовлення №%d вже немає в журналі.\n", a->data.id);
        }
        else if (node->data.status != Status::WAITING) {
            printf("Додавання замовлення №%d скасувати неможливо: його вже передано майстру.\n", a->data.id);
        }
        else {
            removeFromQueue(&node->data);
            unlinkOrder(node);
            printf("Скасовано додавання замовлення №%d: його вилучено з журналу і черги.\n", a->data.id);
        }
    }
    else {
        OrderNode *node = appendOrder(a->data);
        enqueueOrder(&node->data);
        printf("Скасовано видалення замовлення №%d: його повернуто в кінець журналу і в чергу.\n", a->data.id);
    }
    delete a;
}

Money revenue(const OrderNode *p) { // рекурсивно обчислюємо суму вартостей завершених замовлень
    if (p == nullptr) {
        return zkopiyki(0);
    }
    Money rest = revenue(p->next);
    if (p->data.status == Status::DONE) {
        return p->data.price + rest;
    }
    return rest;
}

bool before(const Order *a, const Order *b) { // порівнюємо два замовлення за вартістю, якщо рівні - за номером
    if (b->price < a->price) {
        return true;
    }
    if (a->price < b->price) {
        return false;
    }
    return a->id < b->id;
}

void report() { // виводимо звіт про замовлення, майстрів та виручку
    if (journal.size == 0) {
        printf("Журнал порожній.\n");
        return;
    }

    int n = journal.size;
    Order **arr = new Order *[n];
    int k = 0;
    for (OrderNode *p = journal.head; p != nullptr; p = p->next)
        arr[k++] = &p->data;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (before(arr[j + 1], arr[j])) {
                Order *t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
            }
        }
    }

    printf("Замовлення за вартістю:\n"); // сортуємо за спаданням вартості
    for (int i = 0; i < n; i++) {
        char buf[32];
        mtext(arr[i]->price, buf);
        printf("  №%-4d%10s грн  %s\n", arr[i]->id, buf, statusName(arr[i]->status));
    }

    char buf[32];
    Money diff = arr[0]->price - arr[n - 1]->price;
    mtext(diff, buf);
    printf("Різниця між найдорожчим і найдешевшим: %s грн\n", buf);

    Money rev = revenue(journal.head);
    mtext(rev, buf);
    printf("Виручка за завершеними ремонтами: %s грн\n", buf);

    printf("Майстри, починаючи з наступного в черзі:\n");
    Master *m = turn;
    do {
        char mb[32];
        mtext(m->revenue, mb);
        printf("  %-12s виконано: %d, виручка: %s грн\n", m->name, m->done, mb);
        m = m->next;
    } while (m != turn);

    delete[] arr;
}

void reverseJournal() { // розвертаємо журнал замовлень
    if (journal.size == 0) {
        printf("Журнал порожній.\n");
        return;
    }
    OrderNode *cur = journal.head;
    while (cur != nullptr) {
        OrderNode *nxt = cur->next;
        cur->next = cur->prev;
        cur->prev = nxt;
        cur = nxt;
    }
    OrderNode *tmp = journal.head;
    journal.head = journal.tail;
    journal.tail = tmp;

    printf("Журнал розвернуто: тепер першим іде замовлення №%d, останнім №%d.\n",
           journal.head->data.id, journal.tail->data.id);
}

bool readMasterNames(const char *line, int n) { // імена майстрів
    char tok[64];
    int used = 0;
    const char *p = line;
    int count = 0;
    bool ok = true;

    while (sscanf(p, "%63s%n", tok, &used) == 1) { // sscanf зчитує токен з рядка, а не з вводу
        p += used;
        if (count == n || strlen(tok) > 23 || !Latin(tok)) {
            ok = false;
            break;
        }
        strcpy(masterNames[count], tok);
        count++;
    }

    if (!ok || count != n) {
        printf("Помилка: кількість імен має дорівнювати %d, кожне ім'я з латинських літер, до 23 символів.\n", n);
        return false;
    }
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(masterNames[i], masterNames[j]) == 0) {
                printf("Помилка: імена майстрів не повинні повторюватися.\n");
                return false;
            }
        }
    }
    return true;
}

void freeAll() { // звільняємо всю пам'ять, яку займає програма
    while (journal.head != nullptr) unlinkOrder(journal.head);

    while (qFront != nullptr) {
        QNode *nxt = qFront->next;
        delete qFront;
        qFront = nxt;
    }
    qCount = 0;

    while (actions != nullptr) {
        Action *nxt = actions->next;
        delete actions;
        actions = nxt;
    }

    freeMasters();
}

int main() {
    char line[256];
    int n;

    printf("Кількість майстрів (від 1 до 5): ");
    if (read(line, 32) != 1 || !valid(line, 1, n) || n < 1 || n > 5) {
        printf("Помилка: кількість майстрів має бути від 1 до 5.\n");
        return 0;
    }

    printf("Імена майстрів через пробіл: ");
    if (read(line, 256) != 1 || !readMasterNames(line, n)) {
        return 0;
    }
    buildRing(n);

    while (true) {
        printf("\n1 Додати замовлення\n");
        printf("2 Журнал замовлень\n");
        printf("3 Видати замовлення майстру\n");
        printf("4 Завершити ремонт\n");
        printf("5 Видалити замовлення\n");
        printf("6 Скасувати останню дію\n");
        printf("7 Звіт\n");
        printf("8 Розвернути журнал\n");
        printf("0 Вийти\n");
        printf("Ваш вибір: ");

        int r = read(line, 32);
        if (r < 0) {
            break;
        }

        int choice;
        if (r == 0 || !valid(line, 6, choice)) {
            printf("Помилка: введіть номер пункту меню.\n");
            continue;
        }
        if (choice > 8) {
            printf("Помилка: пункту %d немає в меню.\n", choice);
            continue;
        }
        if (choice == 0) {
            break;
        }

        if (choice == 1) {
            addOrder();
        }
        else if (choice == 2) {
            printJournal();
        }
        else if (choice == 3) {
            assignOrder();
        }
        else if (choice == 4) {
            finishRepair();
        }
        else if (choice == 5) {
            removeOrder();
        }
        else if (choice == 6) {
            undoAction();
        }
        else if (choice == 7) {
            report();
        }
        else if (choice == 8) {
            reverseJournal();
        }
    }

    freeAll();
    return 0;
}