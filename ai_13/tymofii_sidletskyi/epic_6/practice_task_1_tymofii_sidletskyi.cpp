#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;
/* Практичне завдання сервісний центр: черга ремонтів
   Сідлецький Тимофій
*/

const int maxprice = 10000000;   // 100000.00 грн у копійках

enum class DeviceType {PHONE = 1, LAPTOP, TV};
enum class Status {WAITING, REPAIR, DONE};
enum class ActionType {ADD, REMOVE};

struct Money {int hrn; int kop;};
struct Date {int day; int month; int year;};
struct Client {char name[16]; char number[11];};
union DeviceInfo {int imei; char serial[12]; int inches;};

struct Order {
    int oNum;
    Client client;
    Date date;
    DeviceType type;
    DeviceInfo info;
    char descr[81];
    int prio;
    Money cost;
    Status status;
    char mName[24];
};

struct OrderNode {Order order; OrderNode *next; OrderNode *prev;};
struct OrderList {OrderNode *head = nullptr; OrderNode *tail = nullptr; int size = 0;};
struct QNode {Order *order; QNode *next;};
struct PrioQ {QNode *head = nullptr; int size = 0;};
struct Master {char name[24]; int repNum; Money made; Master *next;};
struct CList {Master *head = nullptr; Master *tail = nullptr;};
struct Action {ActionType type; Order order; Action *next;};
struct CostNode {int kop; CostNode *next;};

// ---------- Money ----------
Money convertToHrn(int kop) {
    Money m;
    m.hrn = kop / 100;
    m.kop = kop % 100;
    return m;
}
int toKop(const Money &m) {
    return m.hrn * 100 + m.kop;
}
Money operator+(const Money &a, const Money &b) {
    return convertToHrn(toKop(a) + toKop(b));
}
Money operator-(const Money &a, const Money &b) {
    return convertToHrn(toKop(a) - toKop(b));
}
Money operator*(const Money &a, int k) {
    return convertToHrn(toKop(a) * k);
}
bool operator<(const Money &a, const Money &b) {
    return toKop(a) < toKop(b);
}
ostream &operator<<(ostream &os, const Money &m) {
    char text[16];
    sprintf(text, "%d.%02d", m.hrn, m.kop);
    os << text;
    return os;
}

// ---------- Order ----------
const char *typeName(DeviceType type) {
    switch (type) {
    case DeviceType::PHONE:  return "PHONE";
    case DeviceType::LAPTOP: return "LAPTOP";
    default:                 return "TV";
    }
}
const char *statusName(Status status) {
    switch (status) {
    case Status::WAITING: return "WAITING";
    case Status::REPAIR:  return "REPAIR";
    default:              return "DONE";
    }
}

ostream &operator<<(ostream &os, const Order &o) {
    char date[16], details[24], cost[16];
    sprintf(date, "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);

    if (o.type == DeviceType::PHONE) {
        sprintf(details, "IMEI %06d", o.info.imei);
    } else if (o.type == DeviceType::LAPTOP) {
        sprintf(details, "SN %s", o.info.serial);
    } else {
        sprintf(details, "%d inch", o.info.inches);
    }
    sprintf(cost, "%d.%02d", o.cost.hrn, o.cost.kop);

    os << "| " << right << setw(3) << o.oNum
       << " | " << left << setw(15) << o.client.name
       << " | " << setw(10) << o.client.number
       << " | " << date
       << " | " << setw(6) << typeName(o.type)
       << " | " << setw(14) << details
       << " | " << right << setw(2) << o.prio
       << " | " << left << setw(7) << statusName(o.status)
       << " | " << right << setw(9) << cost
       << " |";
    return os;
}

// ---------- ввід та розбір рядків ----------
// Повертає false при помилці або кінці вводу (у другому випадку cin.eof() == true)
bool readLine(char *buf, int size) {
    cin.getline(buf, size);
    if (cin.fail()) {
        buf[0] = '\0';
        if (!cin.eof()) {
            cin.clear();
            cin.ignore(100000, '\n');
        }
        return false;
    }
    int len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\r') {
        buf[len - 1] = '\0';
    }
    return true;
}
// Виводить підказку і зчитує поле; для задовгого рядка пише помилку
bool getField(const char *prompt, char *buf, int size) {
    printf("%s", prompt);
    if (readLine(buf, size)) {
        return true;
    }
    if (!cin.eof()) {
        printf("Помилка: рядок задовгий.\n");
    }
    return false;
}
bool dismantleInt(const char *s, int &value) {
    if (*s == '\0') {
        return false;
    }
    int result = 0;
    const char *p = s;
    while (*p != '\0') {
        if (!isdigit((unsigned char)*p)) {
            return false;
        }
        if (result > 100000000) {
            return false;
        }
        result = result * 10 + (*p - '0');
        p++;
    }
    value = result;
    return true;
}
bool dismantleCost(const char *tok, int &kop) {
    int whole = 0, frac = 0, wholeDigits = 0, fracDigits = 0;
    const char *p = tok;

    while (isdigit((unsigned char)*p)) {
        whole = whole * 10 + (*p - '0');
        wholeDigits++;
        p++;
    }
    if (wholeDigits == 0 || wholeDigits > 6) {
        return false;
    }

    if (*p == '.') {
        p++;
        while (isdigit((unsigned char)*p)) {
            frac = frac * 10 + (*p - '0');
            fracDigits++;
            p++;
        }
        if (fracDigits == 0 || fracDigits > 2) {
            return false;
        }
        if (fracDigits == 1) {
            frac *= 10;
        }
    }

    if (*p != '\0') {
        return false;
    }
    kop = whole * 100 + frac;
    return true;
}
bool isLatinWord(const char *s, int maxLen) {
    int len = strlen(s);
    if (len < 1 || len > maxLen) {
        return false;
    }
    const char *p = s;
    while (*p != '\0') {
        if (!isalpha((unsigned char)*p)) {
            return false;
        }
        p++;
    }
    return true;
}
bool isValidPhone(const char *s) {
    if (strlen(s) != 10 || s[0] != '0') {
        return false;
    }
    const char *p = s;
    while (*p != '\0') {
        if (!isdigit((unsigned char)*p)) {
            return false;
        }
        p++;
    }
    return true;
}
// formatOk показує, чи правильний формат; результат true лише для реальної дати
bool dismantleDate(const char *s, Date &d, bool &formatOk) {
    formatOk = false;
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.') {
        return false;
    }
    int i = 0;
    while (i < 10) {
        if (i != 2 && i != 5 && !isdigit((unsigned char)s[i])) {
            return false;
        }
        i++;
    }
    formatOk = true;

    d.day = (s[0] - '0') * 10 + (s[1] - '0');
    d.month = (s[3] - '0') * 10 + (s[4] - '0');
    d.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');

    if (d.year < 2000 || d.year > 2099 || d.month < 1 || d.month > 12) {
        return false;
    }
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (d.year % 4 == 0 && d.year % 100 != 0) || d.year % 400 == 0;
    if (leap) {
        daysInMonth[1] = 29;
    }
    return d.day >= 1 && d.day <= daysInMonth[d.month - 1];
}

// ---------- журнал (двозв'язний список) ----------
void listPushBack(OrderList &list, const Order &order) {
    OrderNode *n = new OrderNode;
    n->order = order;
    n->next = nullptr;
    n->prev = list.tail;

    if (list.tail != nullptr) {
        list.tail->next = n;
    } else {
        list.head = n;
    }
    list.tail = n;
    list.size++;
}
OrderNode *findById(const OrderList &list, int id) {
    OrderNode *p = list.head;
    while (p != nullptr && p->order.oNum != id) {
        p = p->next;
    }
    return p;
}
// Вилучає вузол з будь-якого місця, сам вузол не видаляє
void listUnlink(OrderList &list, OrderNode *node) {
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
    list.size--;
}
void listReverse(OrderList &list) {
    OrderNode *p = list.head;
    while (p != nullptr) {
        OrderNode *nxt = p->next;
        p->next = p->prev;
        p->prev = nxt;
        p = nxt;
    }
    OrderNode *tmp = list.head;
    list.head = list.tail;
    list.tail = tmp;
}
void listFree(OrderList &list) {
    while (list.head != nullptr) {
        OrderNode *n = list.head;
        list.head = n->next;
        delete n;
    }
    list.tail = nullptr;
    list.size = 0;
}

// ---------- стек дій ----------
void actionPush(Action *&top, ActionType type, const Order &order) {
    Action *a = new Action;
    a->type = type;
    a->order = order;
    a->next = top;
    top = a;
}
void actionsFree(Action *&top) {
    while (top != nullptr) {
        Action *a = top;
        top = a->next;
        delete a;
    }
}

// ---------- стек чисел ----------
int costPop(CostNode *&top) {
    CostNode *n = top;
    int kop = n->kop;
    top = n->next;
    delete n;
    return kop;
}
void costPush(CostNode *&top, int kop) {
    CostNode *n = new CostNode;
    n->kop = kop;
    n->next = top;
    top = n;
}
void costFree(CostNode *&top) {
    while (top != nullptr) {
        costPop(top);
    }
}

// ---------- пріоритетна черга ----------
void queuePush(PrioQ &queue, Order *order) {
    QNode *n = new QNode;
    n->order = order;

    if (queue.head == nullptr || queue.head->order->prio < order->prio) {
        n->next = queue.head;
        queue.head = n;
    } else {
        QNode *p = queue.head;
        while (p->next != nullptr && p->next->order->prio >= order->prio) {
            p = p->next;
        }
        n->next = p->next;
        p->next = n;
    }
    queue.size++;
}
Order *queuePop(PrioQ &queue) {
    if (queue.head == nullptr) {
        return nullptr;
    }
    QNode *n = queue.head;
    Order *o = n->order;
    queue.head = n->next;
    delete n;
    queue.size--;
    return o;
}
void queueRemove(PrioQ &queue, const Order *order) {
    QNode *prev = nullptr;
    QNode *p = queue.head;
    while (p != nullptr && p->order != order) {
        prev = p;
        p = p->next;
    }
    if (p == nullptr) {
        return;
    }
    if (prev != nullptr) {
        prev->next = p->next;
    } else {
        queue.head = p->next;
    }
    delete p;
    queue.size--;
}
void queueFree(PrioQ &queue) {
    while (queue.head != nullptr) {
        queuePop(queue);
    }
}

// ---------- кільце майстрів ----------
Master *findMaster(Master *start, const char *name) {
    if (start == nullptr) {
        return nullptr;
    }
    Master *p = start;
    do {
        if (strcmp(p->name, name) == 0) {
            return p;
        }
        p = p->next;
    } while (p != start);
    return nullptr;
}
// Працює і для замкненого кільця, і для незамкненого ланцюжка
void mastersFree(CList &masters) {
    if (masters.tail != nullptr) {
        masters.tail->next = nullptr;
    }
    while (masters.head != nullptr) {
        Master *m = masters.head;
        masters.head = m->next;
        delete m;
    }
    masters.tail = nullptr;
}
bool readMasters(CList &masters) {
    char line[256];
    int n;

    if (!getField("Кількість майстрів (від 1 до 5): ", line, sizeof(line))
        || !dismantleInt(line, n) || n < 1 || n > 5) {
        printf("Помилка: кількість майстрів має бути цілим числом від 1 до 5.\n");
        return false;
    }
    if (!getField("Імена майстрів через пробіл: ", line, sizeof(line))) {
        printf("Помилка: кількість імен має дорівнювати %d, кожне ім'я з латинських літер, до 23 символів.\n", n);
        return false;
    }

    int count = 0;
    char *word = strtok(line, " ");
    while (word != nullptr) {
        if (count == n || !isLatinWord(word, 23)) {
            printf("Помилка: кількість імен має дорівнювати %d, кожне ім'я з латинських літер, до 23 символів.\n", n);
            mastersFree(masters);
            return false;
        }
        Master *p = masters.head;
        while (p != nullptr) {
            if (strcmp(p->name, word) == 0) {
                printf("Помилка: імена майстрів не повинні повторюватися.\n");
                mastersFree(masters);
                return false;
            }
            p = p->next;
        }

        Master *m = new Master;
        strcpy(m->name, word);
        m->repNum = 0;
        m->made = {0, 0};
        m->next = nullptr;
        if (masters.head == nullptr) {
            masters.head = m;
        } else {
            masters.tail->next = m;
        }
        masters.tail = m;
        count++;
        word = strtok(nullptr, " ");
    }
    if (count != n) {
        printf("Помилка: кількість імен має дорівнювати %d, кожне ім'я з латинських літер, до 23 символів.\n", n);
        mastersFree(masters);
        return false;
    }
    masters.tail->next = masters.head;   // замикаємо кільце
    return true;
}

// ---------- обернений польський запис ----------
bool evalRPN(const char *expr, Money &res) {
    char copy[256];
    strcpy(copy, expr);

    CostNode *stack = nullptr;
    int count = 0;
    bool any = false;
    char *tok = strtok(copy, " ");
    while (tok) {
        any = true;
        bool isOp = (strcmp(tok, "+") == 0 || strcmp(tok, "-") == 0 || strcmp(tok, "*") == 0);
        if (!isOp) {
            int kop;
            if (!dismantleCost(tok, kop)) {
                printf("Помилка у виразі: «%s» не є числом або операцією.\n", tok);
                costFree(stack);
                return false;
            }
            if (kop > maxprice) {
                printf("Помилка у виразі: сума перевищує 100000.00 грн.\n");
                costFree(stack);
                return false;
            }
            costPush(stack, kop);
            count++;
            tok = strtok(nullptr, " ");
            continue;
        }

        if (count < 2) {
            printf("Помилка у виразі: для операції «%s» бракує чисел.\n", tok);
            costFree(stack);
            return false;
        }
        int b = costPop(stack);
        int a = costPop(stack);
        count -= 2;
        int result;
        if (tok[0] == '+') {
            result = a + b;
        } else if (tok[0] == '-') {
            result = a - b;
            if (result < 0) {
                printf("Помилка у виразі: проміжний результат від'ємний.\n");
                costFree(stack);
                return false;
            }
        } else {
            if (b % 100 != 0 || b / 100 < 1 || b / 100 > 100) {
                printf("Помилка у виразі: множник має бути цілим числом від 1 до 100.\n");
                costFree(stack);
                return false;
            }
            result = a * (b / 100);
        }
        if (result > maxprice) {
            printf("Помилка у виразі: сума перевищує 100000.00 грн.\n");
            costFree(stack);
            return false;
        }
        costPush(stack, result);
        count++;
        tok = strtok(nullptr, " ");
    }
    if (!any) {
        printf("Помилка у виразі: порожній вираз.\n");
        return false;
    }
    if (count != 1) {
        printf("Помилка у виразі: у стеку залишилось чисел: %d, а має бути одне.\n", count);
        costFree(stack);
        return false;
    }
    int total = costPop(stack);
    if (total == 0) {
        printf("Помилка у виразі: вартість має бути більшою за 0.00 грн.\n");
        return false;
    }
    res = convertToHrn(total);
    return true;
}

// ---------- алгоритми ----------
// Рекурсивно рахує виручку за завершеними ремонтами
Money revenue(const OrderNode *p) {
    if (p == nullptr) {
        return {0, 0};
    }
    Money rest = revenue(p->next);
    if (p->order.status == Status::DONE) {
        return p->order.cost + rest;
    }
    return rest;
}
// true, якщо a дорожче за b: а за рівної вартості менший номер
bool goesFirst(const Order *a, const Order *b) {
    if (b->cost < a->cost) {
        return true;
    }
    if (a->cost < b->cost) {
        return false;
    }
    return a->oNum < b->oNum;
}
// Сортування вставками масиву вказівників
void sortOrders(Order **arr, int n) {
    for (int i = 1; i < n; i++) {
        Order *cur = arr[i];
        int j;
        for (j = i - 1; j >= 0 && goesFirst(cur, arr[j]); j--) {
            arr[j + 1] = arr[j];
        }
        arr[j + 1] = cur;
    }
}
void removeOrder(OrderList &list, PrioQ &queue, OrderNode *node) {
    queueRemove(queue, &node->order);
    listUnlink(list, node);
    delete node;
}

// ---------- пункти меню ----------
void addOrder(OrderList &list, PrioQ &q, Action *&actions, int &nextNum) {
    Order o = {};
    char text[256];
    int value;

    if (!getField("Ім'я клієнта: ", text, sizeof(text))) return;
    if (!isLatinWord(text, 15)) {
        printf("Помилка: ім'я має містити від 1 до 15 латинських літер.\n");
        return;
    }
    strcpy(o.client.name, text);

    if (!getField("Телефон (10 цифр): ", text, sizeof(text))) return;
    if (!isValidPhone(text)) {
        printf("Помилка: телефон має складатися з 10 цифр і починатися з 0.\n");
        return;
    }
    strcpy(o.client.number, text);

    if (!getField("Дата прийому (ДД.ММ.РРРР): ", text, sizeof(text))) return;
    bool formatOk;
    if (!dismantleDate(text, o.date, formatOk)) {
        if (formatOk) {
            printf("Помилка: некоректна дата.\n");
        } else {
            printf("Помилка: дата має бути у форматі ДД.ММ.РРРР.\n");
        }
        return;
    }

    if (!getField("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ", text, sizeof(text))) return;
    if (!dismantleInt(text, value) || value < 1 || value > 3) {
        printf("Помилка: тип пристрою має бути 1, 2 або 3.\n");
        return;
    }
    o.type = (DeviceType)value;

    if (o.type == DeviceType::PHONE) {
        if (!getField("Останні 6 цифр IMEI: ", text, sizeof(text))) return;
        if (strlen(text) != 6 || !dismantleInt(text, value)) {
            printf("Помилка: потрібно рівно 6 цифр.\n");
            return;
        }
        o.info.imei = value;
    } else if (o.type == DeviceType::LAPTOP) {
        if (!getField("Серійний номер: ", text, sizeof(text))) return;
        int len = strlen(text);
        bool ok = (len >= 1 && len <= 11);
        int i = 0;
        while (ok && i < len) {
            if (!isdigit((unsigned char)text[i]) && !(text[i] >= 'A' && text[i] <= 'Z')) {
                ok = false;
            }
            i++;
        }
        if (!ok) {
            printf("Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр.\n");
            return;
        }
        strcpy(o.info.serial, text);
    } else {
        if (!getField("Діагональ (дюймів): ", text, sizeof(text))) return;
        if (!dismantleInt(text, value) || value < 19 || value > 100) {
            printf("Помилка: діагональ має бути цілим числом від 19 до 100 дюймів.\n");
            return;
        }
        o.info.inches = value;
    }

    if (!getField("Опис несправності: ", text, sizeof(text))) return;
    int len = strlen(text);
    if (len < 1 || len > 80) {
        printf("Помилка: опис має містити від 1 до 80 байтів (до 80 латинських або 40 кириличних літер).\n");
        return;
    }
    strcpy(o.descr, text);

    if (!getField("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ", text, sizeof(text))) return;
    if (!dismantleInt(text, value) || value < 1 || value > 3) {
        printf("Помилка: пріоритет має бути 1, 2 або 3.\n");
        return;
    }
    o.prio = value;

    if (!getField("Вартість (обернений польський запис): ", text, sizeof(text))) return;
    if (!evalRPN(text, o.cost)) return;

    o.oNum = nextNum++;
    o.status = Status::WAITING;
    o.mName[0] = '\0';

    listPushBack(list, o);
    queuePush(q, &list.tail->order);
    actionPush(actions, ActionType::ADD, o);
    cout << "Замовлення №" << o.oNum << " додано: вартість " << o.cost
         << " грн, у черзі на ремонт: " << q.size << "." << endl;
}

void showJournal(const OrderList &list, const PrioQ &q) {
    if (list.head == nullptr) {
        cout << "Журнал порожній." << endl;
        return;
    }
    const char *border = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << border << endl;
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |" << endl;
    cout << border << endl;
    const OrderNode *p = list.head;
    while (p != nullptr) {
        cout << p->order << endl;
        p = p->next;
    }
    cout << border << endl;
    cout << "Усього замовлень: " << list.size << ", у черзі на ремонт: " << q.size << endl;
}

void assignOrder(PrioQ &q, Master *&turn) {
    Order *o = queuePop(q);
    if (o == nullptr) {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }
    o->status = Status::REPAIR;
    strcpy(o->mName, turn->name);
    cout << "Замовлення №" << o->oNum << " (пріоритет " << o->prio << ") передано майстру "
         << turn->name << "." << endl;
    cout << "Несправність: " << o->descr << endl;
    cout << "У черзі залишилось: " << q.size << endl;
    turn = turn->next;
}

// Зчитує номер замовлення: 1 - успіх, 0 - кінець вводу, -1 - помилка
int readOrderNum(int &id) {
    char text[64];
    if (!getField("Номер замовлення: ", text, sizeof(text))) {
        return cin.eof() ? 0 : -1;
    }
    if (!dismantleInt(text, id)) {
        printf("Помилка: номер замовлення має бути цілим числом.\n");
        return -1;
    }
    return 1;
}

void finishRepair(OrderList &list, CList &masters) {
    int id;
    if (readOrderNum(id) != 1) return;

    OrderNode *node = findById(list, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    Order &o = node->order;
    if (o.status == Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру." << endl;
        return;
    }
    if (o.status == Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено." << endl;
        return;
    }
    Master *m = findMaster(masters.head, o.mName);
    o.status = Status::DONE;
    m->repNum++;
    m->made = m->made + o.cost;
    cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name
         << ": виконано " << m->repNum << ", виручка " << m->made << " грн." << endl;
}

void deleteOrder(OrderList &list, PrioQ &q, Action *&actions) {
    int id;
    if (readOrderNum(id) != 1) return;

    OrderNode *node = findById(list, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (node->order.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }
    actionPush(actions, ActionType::REMOVE, node->order);
    removeOrder(list, q, node);
    cout << "Замовлення №" << id << " видалено. У журналі: " << list.size
         << ", у черзі: " << q.size << "." << endl;
}

void undoAction(OrderList &list, PrioQ &q, Action *&actions) {
    if (actions == nullptr) {
        cout << "Немає дій для скасування." << endl;
        return;
    }
    Action *a = actions;
    actions = a->next;
    int id = a->order.oNum;

    if (a->type == ActionType::ADD) {
        OrderNode *node = findById(list, id);
        if (node == nullptr) {
            cout << "Замовлення №" << id << " уже немає в журналі." << endl;
        } else if (node->order.status != Status::WAITING) {
            cout << "Додавання замовлення №" << id << " скасувати неможливо: його вже передано майстру." << endl;
        } else {
            removeOrder(list, q, node);
            cout << "Скасовано додавання замовлення №" << id << ": його вилучено з журналу і черги." << endl;
        }
    } else {
        listPushBack(list, a->order);
        queuePush(q, &list.tail->order);
        cout << "Скасовано видалення замовлення №" << id << ": його повернуто в кінець журналу і в чергу." << endl;
    }
    delete a;
}

void showReport(const OrderList &list, Master *turn) {
    if (list.head == nullptr) {
        cout << "Журнал порожній." << endl;
    } else {
        Order **arr = new Order *[list.size];
        int n = 0;
        OrderNode *p = list.head;
        while (p != nullptr) {
            arr[n++] = &p->order;
            p = p->next;
        }
        sortOrders(arr, n);

        cout << "Замовлення за вартістю:" << endl;
        int i = 0;
        while (i < n) {
            char cost[16];
            sprintf(cost, "%d.%02d", arr[i]->cost.hrn, arr[i]->cost.kop);
            printf("№%d%11s грн  %s\n", arr[i]->oNum, cost, statusName(arr[i]->status));
            i++;
        }
        Money diff = arr[0]->cost - arr[n - 1]->cost;
        delete[] arr;

        cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн" << endl;
        cout << "Виручка за завершеними ремонтами: " << revenue(list.head) << " грн" << endl;
    }

    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    Master *m = turn;
    do {
        printf("%-12s виконано: %d, виручка: ", m->name, m->repNum);
        cout << m->made << " грн" << endl;
        m = m->next;
    } while (m != turn);
}

void reverseJournal(OrderList &list) {
    if (list.head == nullptr) {
        cout << "Журнал порожній." << endl;
        return;
    }
    listReverse(list);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head->order.oNum
         << ", останнім №" << list.tail->order.oNum << "." << endl;
}

// Повертає номер пункту, -1 якщо не число, -2 при кінці вводу
int readMenuChoice() {
    char text[64];
    printf("Ваш вибір: ");
    if (!readLine(text, sizeof(text))) {
        return cin.eof() ? -2 : -1;
    }
    int value;
    if (!dismantleInt(text, value)) {
        return -1;
    }
    return value;
}

int main() {
    CList masters;
    if (!readMasters(masters)) {
        return 1;
    }
    Master *turn = masters.head;

    OrderList list;
    PrioQ q;
    Action *actions = nullptr;
    int nextNum = 101;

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

        int choice = readMenuChoice();
        while (choice == -1 || choice > 8) {
            if (choice == -1) {
                printf("Помилка: введіть номер пункту меню.\n");
            } else {
                printf("Помилка: пункту %d немає в меню.\n", choice);
            }
            choice = readMenuChoice();
        }
        if (choice == -2) {
            choice = 0;   // кінець вводу
        }
        printf("\n");

        if (choice == 0) {
            break;
        }
        switch (choice) {
        case 1: addOrder(list, q, actions, nextNum); break;
        case 2: showJournal(list, q); break;
        case 3: assignOrder(q, turn); break;
        case 4: finishRepair(list, masters); break;
        case 5: deleteOrder(list, q, actions); break;
        case 6: undoAction(list, q, actions); break;
        case 7: showReport(list, turn); break;
        case 8: reverseJournal(list); break;
        }
    }

    queueFree(q);
    listFree(list);
    actionsFree(actions);
    mastersFree(masters);
    printf("Роботу завершено\n");
    return 0;
}