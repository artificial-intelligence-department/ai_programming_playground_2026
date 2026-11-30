#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;
const int LINE = 256;
const int MAX_KOP = 10000000;
const int FIRST_ID = 101;

enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionType { ADD, REMOVE };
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
struct OrderNode { Order data; OrderNode* prev; OrderNode* next; };
struct OrderList { OrderNode* head; OrderNode* tail; int size; };
struct QNode { Order* order; QNode* next; };
struct Master { char name[24]; int done; Money revenue; Master* next; };
struct Action { ActionType type; Order order; Action* next; };
struct NumNode { Money value; NumNode* next; };

// Увесь стан програми в одному місці
struct Center {
    OrderList journal;
    QNode* queue;
    Master* nextMaster;
    Action* actions;
    int nextId;
};
int toKop(const Money& m) { return m.hrn * 100 + m.kop; }
Money fromKop(int k) { return {k / 100, k % 100}; }

Money operator+(const Money& a, const Money& b) { return fromKop(toKop(a) + toKop(b)); }
Money operator-(const Money& a, const Money& b) { return fromKop(toKop(a) - toKop(b)); }
Money operator*(const Money& a, int n) { return fromKop(toKop(a) * n); }
bool operator<(const Money& a, const Money& b) { return toKop(a) < toKop(b); }

ostream& operator<<(ostream& os, const Money& m) {
    return os << m.hrn << '.' << setw(2) << setfill('0') << m.kop << setfill(' ');
}

const char* typeName(DeviceType t) {
    if (t == DeviceType::PHONE) return "PHONE";
    if (t == DeviceType::LAPTOP) return "LAPTOP";
    return "TV";
}

const char* statusName(Status s) {
    if (s == Status::WAITING) return "WAITING";
    if (s == Status::REPAIR) return "REPAIR";
    return "DONE";
}

ostream& operator<<(ostream& os, const Order& o) {
    char date[16], details[24], price[16];
    snprintf(date, sizeof(date), "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);
    if (o.type == DeviceType::PHONE) {
        snprintf(details, sizeof(details), "IMEI %06d", o.info.imei);
    } else if (o.type == DeviceType::LAPTOP) {
        snprintf(details, sizeof(details), "SN %s", o.info.serial);
    } else {
        snprintf(details, sizeof(details), "%d inch", o.info.inches);
    }
    snprintf(price, sizeof(price), "%d.%02d", o.price.hrn, o.price.kop);
    return os << "| " << right << setw(3) << o.id
              << " | " << left << setw(15) << o.client.name
              << " | " << o.client.phone
              << " | " << date
              << " | " << setw(6) << typeName(o.type)
              << " | " << setw(14) << details
              << " | " << right << setw(2) << o.priority
              << " | " << left << setw(7) << statusName(o.status)
              << " | " << right << setw(9) << price << " |";
}

bool readLine(char* buf) {
    if (!cin.getline(buf, LINE)) {
        if (cin.eof()) return false;
        cin.clear();
        cin.ignore(100000, '\n');
    }
    int len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\r') buf[len - 1] = '\0';
    return true;
}

bool isDigit(char c) { return isdigit((unsigned char)c) != 0; }
bool isLatin(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }

bool allDigits(const char* s) {
    if (s[0] == '\0') return false;
    for (int i = 0; s[i] != '\0'; i++) {
        if (!isDigit(s[i])) return false;
    }
    return true;
}

bool parseInt(const char* s, int& out) {
    if (!allDigits(s) || strlen(s) > 9) return false;
    out = 0;
    for (int i = 0; s[i] != '\0'; i++) out = out * 10 + (s[i] - '0');
    return true;
}

bool isLatinWord(const char* s, int maxLen) {
    int len = strlen(s);
    if (len < 1 || len > maxLen) return false;
    for (int i = 0; i < len; i++) {
        if (!isLatin(s[i])) return false;
    }
    return true;
}

bool isPhone(const char* s) {
    return strlen(s) == 10 && allDigits(s) && s[0] == '0';
}

bool isSerial(const char* s) {
    int len = strlen(s);
    if (len < 1 || len > 11) return false;
    for (int i = 0; i < len; i++) {
        if (!((s[i] >= 'A' && s[i] <= 'Z') || isDigit(s[i]))) return false;
    }
    return true;
}

int parseDate(const char* s, Date& d) {
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.') return 1;
    for (int i = 0; i < 10; i++) {
        if (i != 2 && i != 5 && !isDigit(s[i])) return 1;
    }
    d.day = (s[0] - '0') * 10 + (s[1] - '0');
    d.month = (s[3] - '0') * 10 + (s[4] - '0');
    d.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
    if (d.year < 2000 || d.year > 2099 || d.month < 1 || d.month > 12) return 2;
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = d.year % 4 == 0 && (d.year % 100 != 0 || d.year % 400 == 0);
    int maxDay = days[d.month - 1] + ((d.month == 2 && leap) ? 1 : 0);
    if (d.day < 1 || d.day > maxDay) return 2;
    return 0;
}

bool nextWord(const char* s, int& pos, char* word) {
    while (s[pos] == ' ' || s[pos] == '\t') pos++;
    if (s[pos] == '\0') return false;
    int len = 0;
    while (s[pos] != '\0' && s[pos] != ' ' && s[pos] != '\t') word[len++] = s[pos++];
    word[len] = '\0';
    return true;
}
void pushNum(NumNode*& top, const Money& m) { top = new NumNode{m, top}; }

Money popNum(NumNode*& top) {
    NumNode* t = top;
    Money m = t->value;
    top = t->next;
    delete t;
    return m;
}

void clearNums(NumNode*& top) {
    while (top != nullptr) popNum(top);
}

bool parseMoney(const char* s, Money& m) {
    int i = 0, hrn = 0, kop = 0, intDigits = 0;
    while (isDigit(s[i])) {
        if (++intDigits > 9) return false;
        hrn = hrn * 10 + (s[i] - '0');
        i++;
    }
    if (intDigits == 0) return false;
    if (s[i] == '.') {
        i++;
        int fracDigits = 0;
        while (isDigit(s[i])) {
            if (++fracDigits > 2) return false;
            kop = kop * 10 + (s[i] - '0');
            i++;
        }
        if (fracDigits == 0) return false;
        if (fracDigits == 1) kop *= 10;
    }
    if (s[i] != '\0') return false;
    m = {hrn, kop};
    return true;
}

bool evalRPN(const char* expr, Money& res) {
    NumNode* top = nullptr;
    int count = 0;
    int pos = 0;
    bool any = false;
    char tok[LINE];
    while (nextWord(expr, pos, tok)) {
        any = true;
        bool isOp = strlen(tok) == 1 && (tok[0] == '+' || tok[0] == '-' || tok[0] == '*');
        if (!isOp) {
            Money m;
            if (!parseMoney(tok, m)) {
                cout << "Помилка у виразі: «" << tok << "» не є числом або операцією.\n";
                clearNums(top);
                return false;
            }
            if (m.hrn > 100000 || toKop(m) > MAX_KOP) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                clearNums(top);
                return false;
            }
            pushNum(top, m);
            count++;
            continue;
        }
        if (count < 2) {
            cout << "Помилка у виразі: для операції «" << tok << "» бракує чисел.\n";
            clearNums(top);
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
                cout << "Помилка у виразі: проміжний результат від'ємний.\n";
                clearNums(top);
                return false;
            }
            r = a - b;
        } else {
            if (b.kop != 0 || b.hrn < 1 || b.hrn > 100) {
                cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                clearNums(top);
                return false;
            }
            r = a * b.hrn;
        }
        if (toKop(r) > MAX_KOP) {
            cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
            clearNums(top);
            return false;
        }
        pushNum(top, r);
        count++;
    }
    if (!any) {
        cout << "Помилка у виразі: порожній вираз.\n";
        return false;
    }
    if (count != 1) {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << count << ", а має бути одне.\n";
        clearNums(top);
        return false;
    }
    res = popNum(top);
    if (toKop(res) == 0) {
        cout << "Помилка у виразі: вартість має бути більшою за 0.00 грн.\n";
        return false;
    }
    return true;
}
OrderNode* pushBack(OrderList& list, const Order& o) {
    OrderNode* node = new OrderNode{o, list.tail, nullptr};
    if (list.tail != nullptr) {
        list.tail->next = node;
    } else {
        list.head = node;
    }
    list.tail = node;
    list.size++;
    return node;
}

OrderNode* findById(const OrderList& list, int id) {
    for (OrderNode* p = list.head; p != nullptr; p = p->next) {
        if (p->data.id == id) return p;
    }
    return nullptr;
}

void removeNode(OrderList& list, OrderNode* node) {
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
    delete node;
    list.size--;
}

void reverseList(OrderList& list) {
    OrderNode* cur = list.head;
    while (cur != nullptr) {
        OrderNode* next = cur->next;
        cur->next = cur->prev;
        cur->prev = next;
        cur = next;
    }
    OrderNode* t = list.head;
    list.head = list.tail;
    list.tail = t;
}

void clearList(OrderList& list) {
    while (list.head != nullptr) {
        OrderNode* next = list.head->next;
        delete list.head;
        list.head = next;
    }
    list.tail = nullptr;
    list.size = 0;
}
Money revenue(const OrderNode* p) {
    if (p == nullptr) return {0, 0};
    Money rest = revenue(p->next);
    if (p->data.status == Status::DONE) return rest + p->data.price;
    return rest;
}

void queuePush(QNode*& head, Order* o) {
    QNode* node = new QNode{o, nullptr};
    if (head == nullptr || o->priority > head->order->priority) {
        node->next = head;
        head = node;
        return;
    }
    QNode* p = head;
    while (p->next != nullptr && p->next->order->priority >= o->priority) p = p->next;
    node->next = p->next;
    p->next = node;
}
Order* queuePop(QNode*& head) {
    QNode* t = head;
    Order* o = t->order;
    head = t->next;
    delete t;
    return o;
}
bool queueRemove(QNode*& head, const Order* o) {
    if (head == nullptr) return false;
    if (head->order == o) {
        queuePop(head);
        return true;
    }
    QNode* prev = head;
    while (prev->next != nullptr && prev->next->order != o) prev = prev->next;
    if (prev->next == nullptr) return false;
    QNode* del = prev->next;
    prev->next = del->next;
    delete del;
    return true;
}

int queueSize(const QNode* head) {
    int n = 0;
    for (const QNode* p = head; p != nullptr; p = p->next) n++;
    return n;
}

void clearQueue(QNode*& head) {
    while (head != nullptr) queuePop(head);
}
void pushAction(Action*& top, ActionType type, const Order& o) {
    top = new Action{type, o, top};
}

void clearActions(Action*& top) {
    while (top != nullptr) {
        Action* t = top;
        top = top->next;
        delete t;
    }
}

Master* buildRing(char names[][24], int n) {
    Master* first = nullptr;
    Master* last = nullptr;
    for (int i = 0; i < n; i++) {
        Master* m = new Master;
        strcpy(m->name, names[i]);
        m->done = 0;
        m->revenue = {0, 0};
        m->next = nullptr;
        if (first == nullptr) {
            first = m;
        } else {
            last->next = m;
        }
        last = m;
    }
    last->next = first;
    return first;
}

Master* findMaster(Master* ring, const char* name) {
    if (ring == nullptr) return nullptr;
    Master* p = ring;
    do {
        if (strcmp(p->name, name) == 0) return p;
        p = p->next;
    } while (p != ring);
    return nullptr;
}

void clearRing(Master*& ring) {
    if (ring == nullptr) return;
    Master* p = ring;
    while (p->next != ring) p = p->next;
    p->next = nullptr;
    while (ring != nullptr) {
        Master* t = ring;
        ring = ring->next;
        delete t;
    }
}
//читає майстрів і будує з них кільцевий список
bool readMasters(Center& c) {
    char line[LINE];
    int n;
    cout << "Кількість майстрів (від 1 до 5): ";
    if (!readLine(line) || !parseInt(line, n) || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5.\n";
        return false;
    }
    cout << "Імена майстрів через пробіл: ";
    char names[5][24];
    int count = 0;
    bool ok = readLine(line);
    int pos = 0;
    char word[LINE];
    while (ok && nextWord(line, pos, word)) {
        if (count >= n || !isLatinWord(word, 23)) {
            ok = false;
        } else {
            strcpy(names[count], word);
            count++;
        }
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
    c.nextMaster = buildRing(names, n);
    return true;
}

bool readDeviceInfo(Order& o) {
    char line[LINE];
    int value;
    if (o.type == DeviceType::PHONE) {
        cout << "Останні 6 цифр IMEI: ";
        if (!readLine(line)) return false;
        if (strlen(line) != 6 || !parseInt(line, value)) {
            cout << "Помилка: потрібно рівно 6 цифр.\n";
            return false;
        }
        o.info.imei = value;
    } else if (o.type == DeviceType::LAPTOP) {
        cout << "Серійний номер: ";
        if (!readLine(line)) return false;
        if (!isSerial(line)) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр.\n";
            return false;
        }
        strcpy(o.info.serial, line);
    } else {
        cout << "Діагональ (дюймів): ";
        if (!readLine(line)) return false;
        if (!parseInt(line, value) || value < 19 || value > 100) {
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100.\n";
            return false;
        }
        o.info.inches = value;
    }
    return true;
}
//перевіряє введення, рахує ціну
void addOrder(Center& c) {
    Order o;
    char line[LINE];
    int value;

    cout << "Ім'я клієнта: ";
    if (!readLine(line)) return;
    if (!isLatinWord(line, 15)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return;
    }
    strcpy(o.client.name, line);

    cout << "Телефон (10 цифр): ";
    if (!readLine(line)) return;
    if (!isPhone(line)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return;
    }
    strcpy(o.client.phone, line);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if (!readLine(line)) return;
    int dateResult = parseDate(line, o.date);
    if (dateResult == 1) {
        cout << "Помилка: дата має бути у форматі ДД.ММ.РРРР.\n";
        return;
    }
    if (dateResult == 2) {
        cout << "Помилка: некоректна дата.\n";
        return;
    }

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    if (!readLine(line)) return;
    if (!parseInt(line, value) || value < 1 || value > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";
        return;
    }
    o.type = static_cast<DeviceType>(value);
    if (!readDeviceInfo(o)) return;

    cout << "Опис несправності: ";
    if (!readLine(line)) return;
    int len = strlen(line);
    if (len < 1 || len > 80) {
        cout << "Помилка: опис має містити від 1 до 80 байтів.\n";
        return;
    }
    strcpy(o.problem, line);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if (!readLine(line)) return;
    if (!parseInt(line, value) || value < 1 || value > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return;
    }
    o.priority = value;

    cout << "Вартість (обернений польський запис): ";
    if (!readLine(line)) return;
    if (!evalRPN(line, o.price)) return;

    o.id = c.nextId++;
    o.status = Status::WAITING;
    o.master[0] = '\0';
    OrderNode* node = pushBack(c.journal, o);
    queuePush(c.queue, &node->data);
    pushAction(c.actions, ActionType::ADD, o);
    cout << "Замовлення №" << o.id << " додано: вартість " << o.price
         << " грн, у черзі на ремонт: " << queueSize(c.queue) << ".\n";
}
//друкує таблицю через
void showJournal(const Center& c) {
    if (c.journal.size == 0) {
        cout << "Журнал порожній.\n";
        return;
    }
    const char* border = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    cout << border
         << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n"
         << border;
    for (const OrderNode* p = c.journal.head; p != nullptr; p = p->next) {
        cout << p->data << '\n';
    }
    cout << border;
    cout << "Усього замовлень: " << c.journal.size << ", у черзі на ремонт: " << queueSize(c.queue) << '\n';
}
//бере з черги найтерміновіше замовлення і віддає наступному майстру по колу
void giveOrder(Center& c) {
    if (c.queue == nullptr) {
        cout << "Черга на ремонт порожня.\n";
        return;
    }
    Order* o = queuePop(c.queue);
    Master* m = c.nextMaster;
    c.nextMaster = m->next;
    o->status = Status::REPAIR;
    strcpy(o->master, m->name);
    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority << ") передано майстру " << m->name << ".\n";
    cout << "Несправність: " << o->problem << '\n';
    cout << "У черзі залишилось: " << queueSize(c.queue) << '\n';
}

bool readId(int& id) {
    char line[LINE];
    cout << "Номер замовлення: ";
    if (!readLine(line)) return false;
    if (!parseInt(line, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return false;
    }
    return true;
}

void finishRepair(Center& c) {
    int id;
    if (!readId(id)) return;
    OrderNode* node = findById(c.journal, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    Order& o = node->data;
    if (o.status == Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру.\n";
        return;
    }
    if (o.status == Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено.\n";
        return;
    }
    o.status = Status::DONE;
    Master* m = findMaster(c.nextMaster, o.master);
    if (m != nullptr) {
        m->done++;
        m->revenue = m->revenue + o.price;
        cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name
             << ": виконано " << m->done << ", виручка " << m->revenue << " грн.\n";
    }
}
//прибирає замовлення з черги, кладе копію в стек, видаляє вузол
void deleteOrder(Center& c) {
    int id;
    if (!readId(id)) return;
    OrderNode* node = findById(c.journal, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    if (node->data.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return;
    }
    queueRemove(c.queue, &node->data);
    pushAction(c.actions, ActionType::REMOVE, node->data);
    removeNode(c.journal, node);
    cout << "Замовлення №" << id << " видалено. У журналі: " << c.journal.size
         << ", у черзі: " << queueSize(c.queue) << ".\n";
}

void undoAction(Center& c) {
    if (c.actions == nullptr) {
        cout << "Немає дій для скасування.\n";
        return;
    }
    Action* a = c.actions;
    c.actions = a->next;
    int id = a->order.id;
    if (a->type == ActionType::ADD) {
        OrderNode* node = findById(c.journal, id);
        if (node == nullptr) {
            cout << "Замовлення №" << id << " уже немає в журналі.\n";
        } else if (node->data.status != Status::WAITING) {
            cout << "Додавання замовлення №" << id << " скасувати неможливо: його вже передано майстру.\n";
        } else {
            queueRemove(c.queue, &node->data);
            removeNode(c.journal, node);
            cout << "Скасовано додавання замовлення №" << id << ": його вилучено з журналу і черги.\n";
        }
    } else {
        OrderNode* node = pushBack(c.journal, a->order);
        queuePush(c.queue, &node->data);
        cout << "Скасовано видалення замовлення №" << id << ": його повернуто в кінець журналу і в чергу.\n";
    }
    delete a;
}

bool goesBefore(const Order* a, const Order* b) {
    if (b->price < a->price) return true;
    if (a->price < b->price) return false;
    return a->id < b->id;
}

void report(const Center& c) {
    int n = c.journal.size;
    if (n == 0) {
        cout << "Журнал порожній.\n";
    } else {
        const Order** arr = new const Order*[n];
        int k = 0;
        for (const OrderNode* p = c.journal.head; p != nullptr; p = p->next) arr[k++] = &p->data;
        for (int i = 1; i < n; i++) {
            const Order* cur = arr[i];
            int j = i - 1;
            while (j >= 0 && goesBefore(cur, arr[j])) {
                arr[j + 1] = arr[j];
                j--;
            }
            arr[j + 1] = cur;
        }

        cout << "Замовлення за вартістю:\n";
        for (int i = 0; i < n; i++) {
            char price[16];
            snprintf(price, sizeof(price), "%d.%02d", arr[i]->price.hrn, arr[i]->price.kop);
            cout << "  №" << arr[i]->id << right << setw(11) << price << " грн  "
                 << statusName(arr[i]->status) << '\n';
        }
        cout << "Різниця між найдорожчим і найдешевшим: " << (arr[0]->price - arr[n - 1]->price) << " грн\n";
        delete[] arr;
    }
    cout << "Виручка за завершеними ремонтами: " << revenue(c.journal.head) << " грн\n";
    cout << "Майстри, починаючи з наступного в черзі:\n";
    const Master* m = c.nextMaster;
    do {
        cout << "  " << left << setw(13) << m->name << right
             << "виконано: " << m->done << ", виручка: " << m->revenue << " грн\n";
        m = m->next;
    } while (m != c.nextMaster);
}
// 8. Розвернути журнал
void reverseJournal(Center& c) {
    if (c.journal.size == 0) {
        cout << "Журнал порожній.\n";
        return;
    }
    reverseList(c.journal);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << c.journal.head->data.id
         << ", останнім №" << c.journal.tail->data.id << ".\n";
}
void printMenu() {
    cout << "\n1 Додати замовлення\n2 Журнал замовлень\n3 Видати замовлення майстру\n"
         << "4 Завершити ремонт\n5 Видалити замовлення\n6 Скасувати останню дію\n"
         << "7 Звіт\n8 Розвернути журнал\n0 Вийти\n";
}
// 9. Звільнення пам'яті
void freeAll(Center& c) {
    clearQueue(c.queue); 
    clearList(c.journal);
    clearActions(c.actions);
    clearRing(c.nextMaster);
}

int main() {
    Center c = {{nullptr, nullptr, 0}, nullptr, nullptr, nullptr, FIRST_ID};
    if (!readMasters(c)) return 0;

    char line[LINE];
    bool running = true;
    while (running) {
        printMenu();
        cout << "Ваш вибір: ";
        if (!readLine(line)) break;
        int choice;
        if (!allDigits(line)) {
            cout << "Помилка: введіть номер пункту меню.\n";
            continue;
        }
        if (!parseInt(line, choice) || choice > 8) {
            cout << "Помилка: пункту " << line << " немає в меню.\n";
            continue;
        }
        switch (choice) {
            case 1: addOrder(c); break;
            case 2: showJournal(c); break;
            case 3: giveOrder(c); break;
            case 4: finishRepair(c); break;
            case 5: deleteOrder(c); break;
            case 6: undoAction(c); break;
            case 7: report(c); break;
            case 8: reverseJournal(c); break;
            case 0: running = false; break;
        }
    }
    freeAll(c);
    return 0;
}