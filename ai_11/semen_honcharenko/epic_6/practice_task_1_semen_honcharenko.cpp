/*
    Лабораторна робота. Сервісний центр.
    Гончаренко Семен
    ШІ-11
*/
#include <iostream>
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
    struct Client client;
    struct Date date;
    DeviceType type;
    union DeviceInfo info;
    char problem[81];
    int priority;
    struct Money price;
    Status status;
    char master[24];
};

struct OrderNode {
    struct Order data;
    struct OrderNode *prev;
    struct OrderNode *next;
};

struct OrderList {
    struct OrderNode *head;
    struct OrderNode *tail;
    int size;
};

struct QNode {
    struct Order *order;
    struct QNode *next;
};

struct RepairQueue {
    struct QNode *head;
    int size;
};

struct Master {
    char name[24];
    int completed;
    struct Money revenue;
    struct Master *next;
};

struct MasterRing {
    struct Master *first;
    struct Master *current;
    int count;
};

struct Action {
    ActionType type;
    struct Order order;
    struct Action *next;
};

struct NumNode {
    struct Money value;
    struct NumNode *next;
};

struct NumStack {
    struct NumNode *top;
    int size;
};

const long long MAX_KOP = 10000000;

long long toKop(struct Money &m) {
    return (long long)m.hrn * 100 + m.kop;
}

struct Money fromKop(long long total) {
    struct Money m;
    m.hrn = (int)(total / 100);
    m.kop = (int)(total % 100);
    return m;
}

struct Money operator+(struct Money &a, struct Money &b) {
    return fromKop(toKop(a) + toKop(b));
}

struct Money operator-(struct Money &a, struct Money &b) {
    return fromKop(toKop(a) - toKop(b));
}

struct Money operator*(struct Money &a, int k) {
    return fromKop(toKop(a) * k);
}

bool operator<(struct Money &a, struct Money &b) {
    return toKop(a) < toKop(b);
}

ostream& operator<<(ostream &os, const struct Money &m) {
    char buf[32];
    sprintf(buf, "%d.%02d", m.hrn, m.kop);
    os << buf;
    return os;
}

ostream& operator<<(ostream &os, struct Order &o) {
    char dateBuf[16];
    sprintf(dateBuf, "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);

    const char *typeStr = "TV";
    char details[32];
    if (o.type == DeviceType::PHONE) {
        typeStr = "PHONE";
        sprintf(details, "IMEI %06d", o.info.imei);
    } else if (o.type == DeviceType::LAPTOP) {
        typeStr = "LAPTOP";
        sprintf(details, "SN %s", o.info.serial);
    } else {
        sprintf(details, "%d inch", o.info.inches);
    }

    const char *statusStr = "DONE";
    if (o.status == Status::WAITING) {
        statusStr = "WAITING";
    } else if (o.status == Status::REPAIR) {
        statusStr = "REPAIR";
    }

    char priceBuf[32];
    sprintf(priceBuf, "%d.%02d", o.price.hrn, o.price.kop);

    char row[256];
    sprintf(row, "| %3d | %-15s | %-10s | %s | %-6s | %-14s | %2d | %-7s | %9s |",
            o.id, o.client.name, o.client.phone, dateBuf, typeStr, details,
            o.priority, statusStr, priceBuf);
    os << row;
    return os;
}

int readLine(char *buf, int size) {
    cin.getline(buf, size);
    if (cin.fail()) {
        if (cin.eof()) {
            return -1;
        }
        cin.clear();
        cin.ignore(1000000, '\n');
        return 0;
    }
    return 1;
}

bool parseInt(char *s, int &value) {
    int len = strlen(s);
    if (len < 1 || len > 9) {
        return false;
    }
    value = 0;
    for (int i = 0; i < len; i++) {
        if (!isdigit(s[i])) {
            return false;
        }
        value = value * 10 + (s[i] - '0');
    }
    return true;
}

bool allDigits(char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (!isdigit(s[i])) {
            return false;
        }
    }
    return true;
}

bool isLetters(char *s, int minLen, int maxLen) {
    int len = strlen(s);
    if (len < minLen || len > maxLen) {
        return false;
    }
    for (int i = 0; i < len; i++) {
        if (!isalpha(s[i])) {
            return false;
        }
    }
    return true;
}

bool isValidSerial(char *s) {
    int len = strlen(s);
    if (len < 1 || len > 11) {
        return false;
    }
    for (int i = 0; i < len; i++) {
        if (!isdigit(s[i]) && !isupper(s[i])) {
            return false;
        }
    }
    return true;
}

int parseDate(char *s, struct Date &d) {
    if (strlen(s) != 10) {
        return 1;
    }
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) {
            if (s[i] != '.') {
                return 1;
            }
        } else if (!isdigit(s[i])) {
            return 1;
        }
    }
    d.day = (s[0] - '0') * 10 + (s[1] - '0');
    d.month = (s[3] - '0') * 10 + (s[4] - '0');
    d.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');

    if (d.year < 2000 || d.year > 2099 || d.month < 1 || d.month > 12) {
        return 2;
    }
    int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = days[d.month - 1];
    if (d.month == 2 && d.year % 4 == 0) {
        maxDay = 29;
    }
    if (d.day < 1 || d.day > maxDay) {
        return 2;
    }
    return 0;
}

bool parseMoney(char *s, struct Money &m) {
    char *dot = strchr(s, '.');
    int intLen = strlen(s);
    if (dot != NULL) {
        intLen = (int)(dot - s);
    }
    if (intLen < 1 || intLen > 6) {
        return false;
    }
    int hrn = 0;
    for (int i = 0; i < intLen; i++) {
        if (!isdigit(s[i])) {
            return false;
        }
        hrn = hrn * 10 + (s[i] - '0');
    }
    int kop = 0;
    if (dot != NULL) {
        int fracLen = strlen(dot + 1);
        if (fracLen < 1 || fracLen > 2) {
            return false;
        }
        for (int i = 1; i <= fracLen; i++) {
            if (!isdigit(dot[i])) {
                return false;
            }
            kop = kop * 10 + (dot[i] - '0');
        }
        if (fracLen == 1) {
            kop = kop * 10;
        }
    }
    m.hrn = hrn;
    m.kop = kop;
    return true;
}

int parseNames(char *line, int n, char names[5][24]) {
    int count = 0;
    int i = 0;
    while (line[i] != '\0') {
        while (line[i] == ' ') {
            i++;
        }
        if (line[i] == '\0') {
            break;
        }
        int start = i;
        while (line[i] != '\0' && line[i] != ' ') {
            i++;
        }
        int len = i - start;
        if (count >= n || len > 23) {
            return 1;
        }
        for (int j = 0; j < len; j++) {
            if (!isalpha(line[start + j])) {
                return 1;
            }
            names[count][j] = line[start + j];
        }
        names[count][len] = '\0';
        count++;
    }
    if (count != n) {
        return 1;
    }
    for (int a = 0; a < n; a++) {
        for (int b = a + 1; b < n; b++) {
            if (strcmp(names[a], names[b]) == 0) {
                return 2;
            }
        }
    }
    return 0;
}

void pushNum(struct NumStack &st, struct Money &value) {
    struct NumNode *node = new struct NumNode;
    node->value = value;
    node->next = st.top;
    st.top = node;
    st.size++;
}

struct Money popNum(struct NumStack &st) {
    struct NumNode *node = st.top;
    struct Money value = node->value;
    st.top = node->next;
    st.size--;
    delete node;
    return value;
}

void freeNumStack(struct NumStack &st) {
    while (st.top != NULL) {
        popNum(st);
    }
}

bool evalRPN(char *expr, struct Money &res) {
    struct NumStack st;
    st.top = NULL;
    st.size = 0;

    bool ok = true;
    bool hasTokens = false;
    int i = 0;

    while (ok && expr[i] != '\0') {
        while (expr[i] == ' ') {
            i++;
        }
        if (expr[i] == '\0') {
            break;
        }

        char tok[64];
        int len = 0;
        bool tooLong = false;
        while (expr[i] != '\0' && expr[i] != ' ') {
            if (len < 63) {
                tok[len] = expr[i];
                len++;
            } else {
                tooLong = true;
            }
            i++;
        }
        tok[len] = '\0';
        hasTokens = true;

        bool isOperation = !tooLong && len == 1 && (tok[0] == '+' || tok[0] == '-' || tok[0] == '*');

        if (isOperation) {
            if (st.size < 2) {
                cout << "Помилка у виразі: для операції «" << tok[0] << "» бракує чисел." << endl;
                ok = false;
            } else {
                struct Money b = popNum(st);
                struct Money a = popNum(st);
                struct Money r = {0, 0};

                if (tok[0] == '+') {
                    r = a + b;
                } else if (tok[0] == '-') {
                    if (a < b) {
                        cout << "Помилка у виразі: проміжний результат від'ємний." << endl;
                        ok = false;
                    } else {
                        r = a - b;
                    }
                } else {
                    if (b.kop != 0 || b.hrn < 1 || b.hrn > 100) {
                        cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100." << endl;
                        ok = false;
                    } else {
                        r = a * b.hrn;
                    }
                }

                if (ok && toKop(r) > MAX_KOP) {
                    cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                    ok = false;
                }
                if (ok) {
                    pushNum(st, r);
                }
            }
        } else {
            struct Money value;
            if (tooLong || !parseMoney(tok, value)) {
                cout << "Помилка у виразі: «" << tok << "» не є числом або операцією." << endl;
                ok = false;
            } else if (toKop(value) > MAX_KOP) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                ok = false;
            } else {
                pushNum(st, value);
            }
        }
    }

    if (ok && !hasTokens) {
        cout << "Помилка у виразі: порожній вираз." << endl;
        ok = false;
    }
    if (ok && st.size != 1) {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << st.size << ", а має бути одне." << endl;
        ok = false;
    }
    if (ok) {
        struct Money total = popNum(st);
        if (toKop(total) == 0) {
            cout << "Помилка у виразі: кінцевий результат не може дорівнювати 0.00 грн." << endl;
            ok = false;
        } else {
            res = total;
        }
    }

    freeNumStack(st);
    return ok;
}

struct OrderNode* journalPushBack(struct OrderList &list, struct Order &order) {
    struct OrderNode *node = new struct OrderNode;
    node->data = order;
    node->next = NULL;
    node->prev = list.tail;
    if (list.tail != NULL) {
        list.tail->next = node;
    } else {
        list.head = node;
    }
    list.tail = node;
    list.size++;
    return node;
}

struct OrderNode* findById(struct OrderList &list, int id) {
    struct OrderNode *p = list.head;
    while (p != NULL) {
        if (p->data.id == id) {
            return p;
        }
        p = p->next;
    }
    return NULL;
}

void journalRemove(struct OrderList &list, struct OrderNode *node) {
    if (node->prev != NULL) {
        node->prev->next = node->next;
    } else {
        list.head = node->next;
    }
    if (node->next != NULL) {
        node->next->prev = node->prev;
    } else {
        list.tail = node->prev;
    }
    delete node;
    list.size--;
}

void journalReverse(struct OrderList &list) {
    struct OrderNode *p = list.head;
    while (p != NULL) {
        struct OrderNode *next = p->next;
        p->next = p->prev;
        p->prev = next;
        p = next;
    }
    struct OrderNode *tmp = list.head;
    list.head = list.tail;
    list.tail = tmp;
}

void journalClear(struct OrderList &list) {
    struct OrderNode *p = list.head;
    while (p != NULL) {
        struct OrderNode *next = p->next;
        delete p;
        p = next;
    }
    list.head = NULL;
    list.tail = NULL;
    list.size = 0;
}

struct Money revenue(struct OrderNode *p) {
    if (p == NULL) {
        struct Money zero = {0, 0};
        return zero;
    }
    struct Money rest = revenue(p->next);
    if (p->data.status == Status::DONE) {
        return p->data.price + rest;
    }
    return rest;
}

void queueAdd(struct RepairQueue &q, struct Order *order) {
    struct QNode *node = new struct QNode;
    node->order = order;

    if (q.head == NULL || q.head->order->priority < order->priority) {
        node->next = q.head;
        q.head = node;
    } else {
        struct QNode *p = q.head;
        while (p->next != NULL && p->next->order->priority >= order->priority) {
            p = p->next;
        }
        node->next = p->next;
        p->next = node;
    }
    q.size++;
}

struct Order* queuePop(struct RepairQueue &q) {
    struct QNode *node = q.head;
    struct Order *order = node->order;
    q.head = node->next;
    q.size--;
    delete node;
    return order;
}

void queueRemove(struct RepairQueue &q, struct Order *order) {
    struct QNode *prev = NULL;
    struct QNode *p = q.head;
    while (p != NULL && p->order != order) {
        prev = p;
        p = p->next;
    }
    if (p == NULL) {
        return;
    }
    if (prev == NULL) {
        q.head = p->next;
    } else {
        prev->next = p->next;
    }
    delete p;
    q.size--;
}

void queueClear(struct RepairQueue &q) {
    while (q.head != NULL) {
        queuePop(q);
    }
}

void pushAction(struct Action *&top, ActionType type, struct Order &order) {
    struct Action *node = new struct Action;
    node->type = type;
    node->order = order;
    node->next = top;
    top = node;
}

struct Action popAction(struct Action *&top) {
    struct Action *node = top;
    struct Action result = *node;
    top = node->next;
    delete node;
    return result;
}

void clearActions(struct Action *&top) {
    while (top != NULL) {
        popAction(top);
    }
}

void buildRing(struct MasterRing &ring, char names[5][24], int n) {
    struct Master *last = NULL;
    ring.first = NULL;
    for (int i = 0; i < n; i++) {
        struct Master *m = new struct Master;
        strcpy(m->name, names[i]);
        m->completed = 0;
        m->revenue.hrn = 0;
        m->revenue.kop = 0;
        m->next = NULL;
        if (last == NULL) {
            ring.first = m;
        } else {
            last->next = m;
        }
        last = m;
    }
    last->next = ring.first;
    ring.current = ring.first;
    ring.count = n;
}

void freeRing(struct MasterRing &ring) {
    struct Master *p = ring.first;
    for (int i = 0; i < ring.count; i++) {
        struct Master *next = p->next;
        delete p;
        p = next;
    }
    ring.first = NULL;
    ring.current = NULL;
    ring.count = 0;
}

int askId(int &id) {
    char line[300];
    cout << "Номер замовлення: ";
    int r = readLine(line, 300);
    if (r == -1) {
        return -1;
    }
    if (r == 0 || !parseInt(line, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return 0;
    }
    return 1;
}

void addOrder(struct OrderList &journal, struct RepairQueue &queue, struct Action *&history, int &nextId) {
    char line[300];
    struct Order order;
    memset(&order, 0, sizeof(order));
    order.id = nextId;
    order.status = Status::WAITING;
    int r;

    cout << "Ім'я клієнта: ";
    r = readLine(line, 300);
    if (r == -1) {
        return;
    }
    if (r == 0 || !isLetters(line, 1, 15)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
        return;
    }
    strcpy(order.client.name, line);

    cout << "Телефон (10 цифр): ";
    r = readLine(line, 300);
    if (r == -1) {
        return;
    }
    if (r == 0 || strlen(line) != 10 || line[0] != '0' || !allDigits(line)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
        return;
    }
    strcpy(order.client.phone, line);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    r = readLine(line, 300);
    if (r == -1) {
        return;
    }
    int dateCode = 1;
    if (r == 1) {
        dateCode = parseDate(line, order.date);
    }
    if (dateCode == 1) {
        cout << "Помилка: дата має бути у форматі ДД.ММ.РРРР." << endl;
        return;
    }
    if (dateCode == 2) {
        cout << "Помилка: некоректна дата." << endl;
        return;
    }

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    r = readLine(line, 300);
    if (r == -1) {
        return;
    }
    int type = 0;
    if (r == 0 || !parseInt(line, type) || type < 1 || type > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3." << endl;
        return;
    }
    order.type = (DeviceType)type;

    if (order.type == DeviceType::PHONE) {
        cout << "Останні 6 цифр IMEI: ";
        r = readLine(line, 300);
        if (r == -1) {
            return;
        }
        if (r == 0 || strlen(line) != 6 || !allDigits(line)) {
            cout << "Помилка: потрібно рівно 6 цифр." << endl;
            return;
        }
        parseInt(line, order.info.imei);
    } else if (order.type == DeviceType::LAPTOP) {
        cout << "Серійний номер: ";
        r = readLine(line, 300);
        if (r == -1) {
            return;
        }
        if (r == 0 || !isValidSerial(line)) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр." << endl;
            return;
        }
        strcpy(order.info.serial, line);
    } else {
        cout << "Діагональ (inch): ";
        r = readLine(line, 300);
        if (r == -1) {
            return;
        }
        int inches = 0;
        if (r == 0 || !parseInt(line, inches) || inches < 19 || inches > 100) {
            cout << "Помилка: діагональ має бути числом від 19 до 100 дюймів." << endl;
            return;
        }
        order.info.inches = inches;
    }

    cout << "Опис несправності: ";
    r = readLine(line, 300);
    if (r == -1) {
        return;
    }
    if (r == 0 || strlen(line) < 1 || strlen(line) > 80) {
        cout << "Помилка: опис має містити від 1 до 80 байтів." << endl;
        return;
    }
    strcpy(order.problem, line);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    r = readLine(line, 300);
    if (r == -1) {
        return;
    }
    int priority = 0;
    if (r == 0 || !parseInt(line, priority) || priority < 1 || priority > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl;
        return;
    }
    order.priority = priority;

    cout << "Вартість (обернений польський запис): ";
    r = readLine(line, 300);
    if (r == -1) {
        return;
    }
    if (r == 0) {
        cout << "Помилка у виразі: вираз занадто довгий." << endl;
        return;
    }
    if (!evalRPN(line, order.price)) {
        return;
    }

    struct OrderNode *node = journalPushBack(journal, order);
    queueAdd(queue, &node->data);
    pushAction(history, ActionType::ADD, order);
    nextId++;

    cout << "Замовлення №" << order.id << " додано: вартість " << order.price
         << " грн, у черзі на ремонт: " << queue.size << "." << endl;
}

void printJournal(struct OrderList &journal, struct RepairQueue &queue) {
    if (journal.head == NULL) {
        cout << "Журнал порожній." << endl;
        return;
    }
    const char *border = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << border << endl;
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |" << endl;
    cout << border << endl;

    struct OrderNode *p = journal.head;
    while (p != NULL) {
        cout << p->data << endl;
        p = p->next;
    }
    cout << border << endl;
    cout << "Усього замовлень: " << journal.size << ", у черзі на ремонт: " << queue.size << endl;
}

void assignToMaster(struct RepairQueue &queue, struct MasterRing &ring) {
    if (queue.head == NULL) {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }
    struct Order *order = queuePop(queue);
    struct Master *m = ring.current;
    ring.current = m->next;

    order->status = Status::REPAIR;
    strcpy(order->master, m->name);

    cout << "Замовлення №" << order->id << " (пріоритет " << order->priority
         << ") передано майстру " << m->name << "." << endl;
    cout << "Несправність: " << order->problem << endl;
    cout << "У черзі залишилось: " << queue.size << endl;
}

void finishRepair(struct OrderList &journal, struct MasterRing &ring) {
    int id = 0;
    if (askId(id) != 1) {
        return;
    }
    struct OrderNode *node = findById(journal, id);
    if (node == NULL) {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (node->data.status == Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру." << endl;
        return;
    }
    if (node->data.status == Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено." << endl;
        return;
    }

    node->data.status = Status::DONE;

    struct Master *m = ring.first;
    do {
        if (strcmp(m->name, node->data.master) == 0) {
            m->completed++;
            m->revenue = m->revenue + node->data.price;
            cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name
                 << ": виконано " << m->completed << ", виручка " << m->revenue << " грн." << endl;
            break;
        }
        m = m->next;
    } while (m != ring.first);
}

void deleteOrder(struct OrderList &journal, struct RepairQueue &queue, struct Action *&history) {
    int id = 0;
    if (askId(id) != 1) {
        return;
    }
    struct OrderNode *node = findById(journal, id);
    if (node == NULL) {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (node->data.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }

    struct Order copy = node->data;
    queueRemove(queue, &node->data);
    journalRemove(journal, node);
    pushAction(history, ActionType::REMOVE, copy);

    cout << "Замовлення №" << copy.id << " видалено. У журналі: " << journal.size
         << ", у черзі: " << queue.size << "." << endl;
}

void undoAction(struct OrderList &journal, struct RepairQueue &queue, struct Action *&history) {
    if (history == NULL) {
        cout << "Немає дій для скасування." << endl;
        return;
    }
    struct Action action = popAction(history);
    int id = action.order.id;

    if (action.type == ActionType::ADD) {
        struct OrderNode *node = findById(journal, id);
        if (node == NULL || node->data.status != Status::WAITING) {
            cout << "Додавання замовлення №" << id << " скасувати неможливо: його вже передано майстру." << endl;
            return;
        }
        queueRemove(queue, &node->data);
        journalRemove(journal, node);
        cout << "Скасовано додавання замовлення №" << id << "." << endl;
    } else {
        struct OrderNode *node = journalPushBack(journal, action.order);
        queueAdd(queue, &node->data);
        cout << "Скасовано видалення замовлення №" << id
             << ": його повернуто в кінець журналу і в чергу." << endl;
    }
}

void report(struct OrderList &journal, struct MasterRing &ring) {
    if (journal.head == NULL) {
        cout << "Ще немає замовлень для звіту." << endl;
        return;
    }

    int size = journal.size;
    struct Order **arr = new struct Order*[size];
    struct OrderNode *p = journal.head;
    for (int i = 0; i < size; i++) {
        arr[i] = &p->data;
        p = p->next;
    }

    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            bool swapNeeded = false;
            if (arr[j]->price < arr[j + 1]->price) {
                swapNeeded = true;
            } else if (!(arr[j + 1]->price < arr[j]->price) && arr[j]->id > arr[j + 1]->id) {
                swapNeeded = true;
            }
            if (swapNeeded) {
                struct Order *tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
        }
    }

    cout << "Замовлення за вартістю:" << endl;
    for (int i = 0; i < size; i++) {
        const char *statusStr = "DONE";
        if (arr[i]->status == Status::WAITING) {
            statusStr = "WAITING";
        } else if (arr[i]->status == Status::REPAIR) {
            statusStr = "REPAIR";
        }
        cout << "№" << arr[i]->id << " " << arr[i]->price << " грн " << statusStr << endl;
    }
    cout << "Різниця між найдорожчим і найдешевшим: " << arr[0]->price - arr[size - 1]->price << " грн" << endl;
    cout << "Виручка за завершеними ремонтами: " << revenue(journal.head) << " грн" << endl;

    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    struct Master *m = ring.current;
    do {
        cout << m->name << " виконано: " << m->completed << ", виручка: " << m->revenue << " грн" << endl;
        m = m->next;
    } while (m != ring.current);

    delete[] arr;
}

void reverseJournal(struct OrderList &journal) {
    if (journal.head == NULL) {
        cout << "Журнал порожній." << endl;
        return;
    }
    journalReverse(journal);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << journal.head->data.id
         << ", останнім №" << journal.tail->data.id << "." << endl;
}

int main() {
    char line[300];
    int r;
    int n = 0;

    cout << "Кількість майстрів (від 1 до 5): ";
    r = readLine(line, 300);
    if (r == -1) {
        return 0;
    }
    if (r == 0 || !parseInt(line, n) || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5." << endl;
        return 1;
    }

    cout << "Імена майстрів через пробіл: ";
    r = readLine(line, 300);
    if (r == -1) {
        return 0;
    }
    if (r == 0) {
        cout << "Помилка: рядок з іменами занадто довгий." << endl;
        return 1;
    }
    char names[5][24];
    int code = parseNames(line, n, names);
    if (code == 1) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів." << endl;
        return 1;
    }
    if (code == 2) {
        cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
        return 1;
    }

    struct MasterRing ring;
    buildRing(ring, names, n);

    struct OrderList journal = {NULL, NULL, 0};
    struct RepairQueue queue = {NULL, 0};
    struct Action *history = NULL;
    int nextId = 101;

    int choice = -1;
    do {
        cout << "===== МЕНЮ =====" << endl;
        cout << "1 - Додати замовлення" << endl;
        cout << "2 - Журнал замовлень" << endl;
        cout << "3 - Видати замовлення майстру" << endl;
        cout << "4 - Завершити ремонт" << endl;
        cout << "5 - Видалити замовлення" << endl;
        cout << "6 - Скасувати останню дію" << endl;
        cout << "7 - Звіт" << endl;
        cout << "8 - Розвернути журнал" << endl;
        cout << "0 - Вийти" << endl;
        cout << "Ваш вибір: ";

        r = readLine(line, 300);
        if (r == -1) {
            break;
        }
        if (r == 0 || !parseInt(line, choice)) {
            cout << "Помилка: введіть номер пункту меню." << endl;
            choice = -1;
        } else {
            switch (choice) {
                case 1:
                    addOrder(journal, queue, history, nextId);
                    break;
                case 2:
                    printJournal(journal, queue);
                    break;
                case 3:
                    assignToMaster(queue, ring);
                    break;
                case 4:
                    finishRepair(journal, ring);
                    break;
                case 5:
                    deleteOrder(journal, queue, history);
                    break;
                case 6:
                    undoAction(journal, queue, history);
                    break;
                case 7:
                    report(journal, ring);
                    break;
                case 8:
                    reverseJournal(journal);
                    break;
                case 0:
                    break;
                default:
                    cout << "Помилка: пункту " << choice << " немає в меню." << endl;
                    break;
            }
        }
    } while (choice != 0);

    queueClear(queue);
    journalClear(journal);
    clearActions(history);
    freeRing(ring);

    cout << "Дякуємо за використання нашої програми!" << endl;
    return 0;
}