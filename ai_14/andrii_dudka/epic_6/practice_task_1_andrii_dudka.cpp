#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

const int LINE_SIZE = 512;
const int MAX_MASTERS = 5;
const int CLIENT_NAME_MAX = 15;
const int MASTER_NAME_MAX = 23;
const int SERIAL_MAX = 11;
const int PROBLEM_MAX = 80;
const long long PRICE_LIMIT_KOP = 10000000;
const int FIRST_ORDER_ID = 101;

bool inputEnded = false;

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
    char name[CLIENT_NAME_MAX + 1];
    char phone[11];
};

union DeviceInfo {
    int imei;
    char serial[SERIAL_MAX + 1];
    int inches;
};

struct Order {
    int id;
    Client client;
    Date date;
    DeviceType type;
    DeviceInfo info;
    char problem[PROBLEM_MAX + 1];
    int priority;
    Money price;
    Status status;
    char master[MASTER_NAME_MAX + 1];
};

struct OrderNode {
    Order order;
    OrderNode* prev;
    OrderNode* next;
};

struct OrderList {
    OrderNode* head;
    OrderNode* tail;
    int size;
};

struct QNode {
    Order* order;
    QNode* next;
};

struct PriorityQueue {
    QNode* head;
    int size;
};

struct Master {
    char name[MASTER_NAME_MAX + 1];
    int done;
    Money revenue;
    Master* next;
};

struct MasterRing {
    Master* current;
    Master* last;
    int count;
};

struct Action {
    ActionType type;
    Order order;
    Action* next;
};

struct ActionStack {
    Action* top;
};

struct NumNode {
    Money value;
    NumNode* next;
};

struct ServiceCenter {
    OrderList journal;
    PriorityQueue queue;
    MasterRing masters;
    ActionStack actions;
    int nextId;
};

long long toKop(const Money& m) {
    return (long long)m.hrn * 100 + m.kop;
}

Money fromKop(long long total) {
    Money m;
    m.hrn = (int)(total / 100);
    m.kop = (int)(total % 100);
    return m;
}

Money operator+(const Money& a, const Money& b) {
    return fromKop(toKop(a) + toKop(b));
}

Money operator-(const Money& a, const Money& b) {
    return fromKop(toKop(a) - toKop(b));
}

Money operator*(const Money& a, int k) {
    return fromKop(toKop(a) * k);
}

bool operator<(const Money& a, const Money& b) {
    return toKop(a) < toKop(b);
}

ostream& operator<<(ostream& os, const Money& m) {
    os << m.hrn << '.' << setw(2) << setfill('0') << m.kop << setfill(' ');
    return os;
}

void formatMoney(const Money& m, char* buf) {
    sprintf(buf, "%d.%02d", m.hrn, m.kop);
}

const char* deviceName(DeviceType t) {
    switch (t) {
        case DeviceType::PHONE: return "PHONE";
        case DeviceType::LAPTOP: return "LAPTOP";
        case DeviceType::TV: return "TV";
    }
    return "?";
}

const char* statusName(Status s) {
    switch (s) {
        case Status::WAITING: return "WAITING";
        case Status::REPAIR: return "REPAIR";
        case Status::DONE: return "DONE";
    }
    return "?";
}

void formatDetails(const Order& o, char* buf) {
    switch (o.type) {
        case DeviceType::PHONE: sprintf(buf, "IMEI %06d", o.info.imei); break;
        case DeviceType::LAPTOP: sprintf(buf, "SN %s", o.info.serial); break;
        case DeviceType::TV: sprintf(buf, "%d inch", o.info.inches); break;
    }
}

ostream& operator<<(ostream& os, const Order& o) {
    char details[32];
    char price[32];
    char row[256];
    formatDetails(o, details);
    formatMoney(o.price, price);
    sprintf(row, "| %3d | %-15s | %-10s | %02d.%02d.%04d | %-6s | %-14s | %2d | %-7s | %9s |",
            o.id, o.client.name, o.client.phone,
            o.date.day, o.date.month, o.date.year,
            deviceName(o.type), details, o.priority, statusName(o.status), price);
    return os << row;
}

int utf8Length(const char* s) {
    int count = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        if ((s[i] & 0xC0) != 0x80) count++;
    }
    return count;
}

void printCell(const char* text, int width) {
    cout << text;
    for (int i = utf8Length(text); i < width; i++) cout << ' ';
}

const char* TABLE_LINE =
    "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";

void printTableHeader() {
    const char* titles[] = {"№", "Клієнт", "Телефон", "Дата", "Тип", "Деталі", "Пр", "Статус", "Вартість"};
    const int widths[] = {3, 15, 10, 10, 6, 14, 2, 7, 9};
    cout << TABLE_LINE << '\n' << '|';
    for (int i = 0; i < 9; i++) {
        cout << ' ';
        printCell(titles[i], widths[i]);
        cout << " |";
    }
    cout << '\n' << TABLE_LINE << '\n';
}

int readLine(char* buf, int size) {
    if (!cin.getline(buf, size)) {
        if (cin.eof()) {
            inputEnded = true;
            buf[0] = '\0';
            return -1;
        }
        cin.clear();
        cin.ignore(1 << 30, '\n');
        buf[0] = '\0';
        return 0;
    }
    int len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\r') buf[len - 1] = '\0';
    return 1;
}

int readField(const char* prompt, char* buf) {
    cout << prompt;
    int result = readLine(buf, LINE_SIZE);
    if (result < 0) cout << '\n';
    return result;
}

bool isLatin(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

bool isLatinWord(const char* s, int maxLen) {
    int len = strlen(s);
    if (len < 1 || len > maxLen) return false;
    for (int i = 0; i < len; i++) {
        if (!isLatin(s[i])) return false;
    }
    return true;
}

bool parseInt(const char* s, int& out) {
    int i = 0;
    while (s[i] == ' ' || s[i] == '\t') i++;
    bool negative = false;
    if (s[i] == '-') {
        negative = true;
        i++;
    }
    int digits = 0;
    int value = 0;
    while (isDigit(s[i])) {
        if (digits == 9) return false;
        value = value * 10 + (s[i] - '0');
        digits++;
        i++;
    }
    while (s[i] == ' ' || s[i] == '\t') i++;
    if (digits == 0 || s[i] != '\0') return false;
    out = negative ? -value : value;
    return true;
}

bool isValidPhone(const char* s) {
    if (strlen(s) != 10 || s[0] != '0') return false;
    for (int i = 0; i < 10; i++) {
        if (!isDigit(s[i])) return false;
    }
    return true;
}

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int daysInMonth(int month, int year) {
    const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) return 29;
    return days[month - 1];
}

int parseDate(const char* s, Date& date) {
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.') return 1;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isDigit(s[i])) return 1;
    }
    date.day = (s[0] - '0') * 10 + (s[1] - '0');
    date.month = (s[3] - '0') * 10 + (s[4] - '0');
    date.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
    if (date.year < 2000 || date.year > 2099) return 2;
    if (date.month < 1 || date.month > 12) return 2;
    if (date.day < 1 || date.day > daysInMonth(date.month, date.year)) return 2;
    return 0;
}

bool parseImei(const char* s, int& imei) {
    if (strlen(s) != 6) return false;
    imei = 0;
    for (int i = 0; i < 6; i++) {
        if (!isDigit(s[i])) return false;
        imei = imei * 10 + (s[i] - '0');
    }
    return true;
}

bool isValidSerial(const char* s) {
    int len = strlen(s);
    if (len < 1 || len > SERIAL_MAX) return false;
    for (int i = 0; i < len; i++) {
        if (!((s[i] >= 'A' && s[i] <= 'Z') || isDigit(s[i]))) return false;
    }
    return true;
}

void pushNum(NumNode*& top, const Money& value) {
    NumNode* node = new NumNode;
    node->value = value;
    node->next = top;
    top = node;
}

bool popNum(NumNode*& top, Money& value) {
    if (top == nullptr) return false;
    NumNode* node = top;
    value = node->value;
    top = node->next;
    delete node;
    return true;
}

int countNums(const NumNode* top) {
    int count = 0;
    for (const NumNode* p = top; p != nullptr; p = p->next) count++;
    return count;
}

void clearNums(NumNode*& top) {
    Money skip;
    while (popNum(top, skip)) {
    }
}

int parseNumber(const char* tok, Money& m) {
    int i = 0;
    int intDigits = 0;
    long long hrn = 0;
    while (isDigit(tok[i])) {
        if (intDigits < 7) hrn = hrn * 10 + (tok[i] - '0');
        intDigits++;
        i++;
    }
    if (intDigits == 0) return 0;

    int kop = 0;
    if (tok[i] == '.') {
        i++;
        int fracDigits = 0;
        while (isDigit(tok[i])) {
            if (fracDigits < 2) kop = kop * 10 + (tok[i] - '0');
            fracDigits++;
            i++;
        }
        if (fracDigits < 1 || fracDigits > 2) return 0;
        if (fracDigits == 1) kop *= 10;
    }
    if (tok[i] != '\0') return 0;
    if (intDigits > 6) return 2;

    m.hrn = (int)hrn;
    m.kop = kop;
    return 1;
}

bool evalRPN(const char* expr, Money& res) {
    NumNode* stack = nullptr;
    char token[LINE_SIZE];
    int i = 0;
    bool anyToken = false;

    while (true) {
        while (expr[i] == ' ' || expr[i] == '\t') i++;
        if (expr[i] == '\0') break;

        int len = 0;
        while (expr[i] != '\0' && expr[i] != ' ' && expr[i] != '\t') {
            token[len++] = expr[i++];
        }
        token[len] = '\0';
        anyToken = true;

        bool isOperation = len == 1 && (token[0] == '+' || token[0] == '-' || token[0] == '*');
        if (isOperation) {
            Money right = {0, 0}, left = {0, 0};
            if (countNums(stack) < 2) {
                cout << "Помилка у виразі: для операції «" << token << "» бракує чисел.\n";
                clearNums(stack);
                return false;
            }
            popNum(stack, right);
            popNum(stack, left);

            Money result;
            if (token[0] == '+') {
                result = left + right;
            } else if (token[0] == '-') {
                result = left - right;
                if (toKop(result) < 0) {
                    cout << "Помилка у виразі: проміжний результат від'ємний.\n";
                    clearNums(stack);
                    return false;
                }
            } else {
                if (right.kop != 0 || right.hrn < 1 || right.hrn > 100) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                    clearNums(stack);
                    return false;
                }
                result = left * right.hrn;
            }

            if (toKop(result) > PRICE_LIMIT_KOP) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                clearNums(stack);
                return false;
            }
            pushNum(stack, result);
        } else {
            Money number;
            int kind = parseNumber(token, number);
            if (kind == 0) {
                cout << "Помилка у виразі: «" << token << "» не є числом або операцією.\n";
                clearNums(stack);
                return false;
            }
            if (kind == 2 || toKop(number) > PRICE_LIMIT_KOP) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                clearNums(stack);
                return false;
            }
            pushNum(stack, number);
        }
    }

    if (!anyToken) {
        cout << "Помилка у виразі: порожній вираз.\n";
        return false;
    }

    int left = countNums(stack);
    if (left != 1) {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << left << ", а має бути одне.\n";
        clearNums(stack);
        return false;
    }

    popNum(stack, res);
    if (toKop(res) == 0) {
        cout << "Помилка у виразі: вартість має бути більшою за 0.00 грн.\n";
        return false;
    }
    return true;
}

void initList(OrderList& list) {
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

OrderNode* pushBackOrder(OrderList& list, const Order& order) {
    OrderNode* node = new OrderNode;
    node->order = order;
    node->next = nullptr;
    node->prev = list.tail;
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
        if (p->order.id == id) return p;
    }
    return nullptr;
}

void removeOrderNode(OrderList& list, OrderNode* node) {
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
    OrderNode* current = list.head;
    while (current != nullptr) {
        OrderNode* next = current->next;
        current->next = current->prev;
        current->prev = next;
        current = next;
    }
    OrderNode* oldHead = list.head;
    list.head = list.tail;
    list.tail = oldHead;
}

void clearList(OrderList& list) {
    OrderNode* current = list.head;
    while (current != nullptr) {
        OrderNode* next = current->next;
        delete current;
        current = next;
    }
    initList(list);
}

void initQueue(PriorityQueue& q) {
    q.head = nullptr;
    q.size = 0;
}

void enqueue(PriorityQueue& q, Order* order) {
    QNode* node = new QNode;
    node->order = order;
    node->next = nullptr;

    if (q.head == nullptr || q.head->order->priority < order->priority) {
        node->next = q.head;
        q.head = node;
    } else {
        QNode* p = q.head;
        while (p->next != nullptr && p->next->order->priority >= order->priority) {
            p = p->next;
        }
        node->next = p->next;
        p->next = node;
    }
    q.size++;
}

Order* dequeue(PriorityQueue& q) {
    if (q.head == nullptr) return nullptr;
    QNode* node = q.head;
    Order* order = node->order;
    q.head = node->next;
    delete node;
    q.size--;
    return order;
}

bool removeFromQueue(PriorityQueue& q, const Order* order) {
    QNode* prev = nullptr;
    QNode* current = q.head;
    while (current != nullptr && current->order != order) {
        prev = current;
        current = current->next;
    }
    if (current == nullptr) return false;
    if (prev == nullptr) {
        q.head = current->next;
    } else {
        prev->next = current->next;
    }
    delete current;
    q.size--;
    return true;
}

void clearQueue(PriorityQueue& q) {
    while (dequeue(q) != nullptr) {
    }
}

void initRing(MasterRing& ring) {
    ring.current = nullptr;
    ring.last = nullptr;
    ring.count = 0;
}

void addMaster(MasterRing& ring, const char* name) {
    Master* m = new Master;
    strcpy(m->name, name);
    m->done = 0;
    m->revenue.hrn = 0;
    m->revenue.kop = 0;

    if (ring.last == nullptr) {
        m->next = m;
        ring.current = m;
    } else {
        m->next = ring.last->next;
        ring.last->next = m;
    }
    ring.last = m;
    ring.count++;
}

Master* findMaster(const MasterRing& ring, const char* name) {
    if (ring.current == nullptr) return nullptr;
    Master* p = ring.current;
    do {
        if (strcmp(p->name, name) == 0) return p;
        p = p->next;
    } while (p != ring.current);
    return nullptr;
}

void clearRing(MasterRing& ring) {
    if (ring.last == nullptr) return;
    Master* current = ring.last->next;
    ring.last->next = nullptr;
    while (current != nullptr) {
        Master* next = current->next;
        delete current;
        current = next;
    }
    initRing(ring);
}

void pushAction(ActionStack& st, ActionType type, const Order& order) {
    Action* a = new Action;
    a->type = type;
    a->order = order;
    a->next = st.top;
    st.top = a;
}

bool popAction(ActionStack& st, Action& out) {
    if (st.top == nullptr) return false;
    Action* a = st.top;
    out = *a;
    st.top = a->next;
    delete a;
    return true;
}

void clearActions(ActionStack& st) {
    Action skip;
    while (popAction(st, skip)) {
    }
}

void addOrder(ServiceCenter& sc) {
    char line[LINE_SIZE];
    Order o;
    memset(&o, 0, sizeof(o));

    int r = readField("Ім'я клієнта: ", line);
    if (r < 0) return;
    if (r == 0 || !isLatinWord(line, CLIENT_NAME_MAX)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return;
    }
    strcpy(o.client.name, line);

    r = readField("Телефон (10 цифр): ", line);
    if (r < 0) return;
    if (r == 0 || !isValidPhone(line)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return;
    }
    strcpy(o.client.phone, line);

    r = readField("Дата прийому (ДД.ММ.РРРР): ", line);
    if (r < 0) return;
    int dateResult = (r == 0) ? 1 : parseDate(line, o.date);
    if (dateResult == 1) {
        cout << "Помилка: дата має бути у форматі ДД.ММ.РРРР.\n";
        return;
    }
    if (dateResult == 2) {
        cout << "Помилка: некоректна дата.\n";
        return;
    }

    r = readField("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ", line);
    if (r < 0) return;
    int type;
    if (r == 0 || !parseInt(line, type) || type < 1 || type > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";
        return;
    }
    o.type = (DeviceType)type;

    switch (o.type) {
        case DeviceType::PHONE:
            r = readField("Останні 6 цифр IMEI: ", line);
            if (r < 0) return;
            if (r == 0 || !parseImei(line, o.info.imei)) {
                cout << "Помилка: потрібно рівно 6 цифр.\n";
                return;
            }
            break;
        case DeviceType::LAPTOP:
            r = readField("Серійний номер: ", line);
            if (r < 0) return;
            if (r == 0 || !isValidSerial(line)) {
                cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр.\n";
                return;
            }
            strcpy(o.info.serial, line);
            break;
        case DeviceType::TV:
            r = readField("Діагональ (дюймів): ", line);
            if (r < 0) return;
            if (r == 0 || !parseInt(line, o.info.inches) || o.info.inches < 19 || o.info.inches > 100) {
                cout << "Помилка: діагональ має бути цілим числом від 19 до 100 дюймів.\n";
                return;
            }
            break;
    }

    r = readField("Опис несправності: ", line);
    if (r < 0) return;
    int problemLen = strlen(line);
    if (r == 0 || problemLen < 1 || problemLen > PROBLEM_MAX) {
        cout << "Помилка: опис має містити від 1 до 80 байтів (до 80 латинських або 40 кириличних літер).\n";
        return;
    }
    strcpy(o.problem, line);

    r = readField("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ", line);
    if (r < 0) return;
    if (r == 0 || !parseInt(line, o.priority) || o.priority < 1 || o.priority > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return;
    }

    r = readField("Вартість (обернений польський запис): ", line);
    if (r < 0) return;
    if (r == 0) {
        cout << "Помилка у виразі: вираз задовгий.\n";
        return;
    }
    if (!evalRPN(line, o.price)) return;

    o.id = sc.nextId++;
    o.status = Status::WAITING;
    o.master[0] = '\0';

    OrderNode* node = pushBackOrder(sc.journal, o);
    enqueue(sc.queue, &node->order);
    pushAction(sc.actions, ActionType::ADD, o);

    cout << "Замовлення №" << o.id << " додано: вартість " << o.price
         << " грн, у черзі на ремонт: " << sc.queue.size << ".\n";
}

void showJournal(const ServiceCenter& sc) {
    if (sc.journal.head == nullptr) {
        cout << "Журнал порожній.\n";
        return;
    }
    printTableHeader();
    for (const OrderNode* p = sc.journal.head; p != nullptr; p = p->next) {
        cout << p->order << '\n';
    }
    cout << TABLE_LINE << '\n';
    cout << "Усього замовлень: " << sc.journal.size << ", у черзі на ремонт: " << sc.queue.size << '\n';
}

void assignOrder(ServiceCenter& sc) {
    Order* o = dequeue(sc.queue);
    if (o == nullptr) {
        cout << "Черга на ремонт порожня.\n";
        return;
    }
    Master* m = sc.masters.current;
    o->status = Status::REPAIR;
    strcpy(o->master, m->name);
    sc.masters.current = m->next;

    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority << ") передано майстру " << m->name << ".\n";
    cout << "Несправність: " << o->problem << '\n';
    cout << "У черзі залишилось: " << sc.queue.size << '\n';
}

bool readOrderId(int& id) {
    char line[LINE_SIZE];
    int r = readField("Номер замовлення: ", line);
    if (r < 0) return false;
    if (r == 0 || !parseInt(line, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return false;
    }
    return true;
}

void finishRepair(ServiceCenter& sc) {
    int id;
    if (!readOrderId(id)) return;

    OrderNode* node = findById(sc.journal, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    Order& o = node->order;
    if (o.status == Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру.\n";
        return;
    }
    if (o.status == Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено.\n";
        return;
    }

    o.status = Status::DONE;
    Master* m = findMaster(sc.masters, o.master);
    if (m != nullptr) {
        m->done++;
        m->revenue = m->revenue + o.price;
        cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name
             << ": виконано " << m->done << ", виручка " << m->revenue << " грн.\n";
    }
}

void deleteOrder(ServiceCenter& sc) {
    int id;
    if (!readOrderId(id)) return;

    OrderNode* node = findById(sc.journal, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    if (node->order.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return;
    }

    removeFromQueue(sc.queue, &node->order);
    pushAction(sc.actions, ActionType::REMOVE, node->order);
    removeOrderNode(sc.journal, node);

    cout << "Замовлення №" << id << " видалено. У журналі: " << sc.journal.size
         << ", у черзі: " << sc.queue.size << ".\n";
}

void undoLastAction(ServiceCenter& sc) {
    Action a;
    if (!popAction(sc.actions, a)) {
        cout << "Немає дій для скасування.\n";
        return;
    }

    int id = a.order.id;
    if (a.type == ActionType::ADD) {
        OrderNode* node = findById(sc.journal, id);
        if (node == nullptr) {
            cout << "Замовлення №" << id << " вже немає в журналі, дію знято зі стеку.\n";
        } else if (node->order.status != Status::WAITING) {
            cout << "Додавання замовлення №" << id << " скасувати неможливо: його вже передано майстру.\n";
        } else {
            removeFromQueue(sc.queue, &node->order);
            removeOrderNode(sc.journal, node);
            cout << "Скасовано додавання замовлення №" << id << ": його вилучено з журналу і черги.\n";
        }
    } else {
        OrderNode* node = pushBackOrder(sc.journal, a.order);
        enqueue(sc.queue, &node->order);
        cout << "Скасовано видалення замовлення №" << id << ": його повернуто в кінець журналу і в чергу.\n";
    }
}

Money revenue(const OrderNode* p) {
    if (p == nullptr) {
        Money zero = {0, 0};
        return zero;
    }
    Money rest = revenue(p->next);
    if (p->order.status == Status::DONE) return p->order.price + rest;
    return rest;
}

bool comesBefore(const Order* a, const Order* b) {
    if (b->price < a->price) return true;
    if (a->price < b->price) return false;
    return a->id < b->id;
}

void sortOrders(Order** arr, int n) {
    for (int i = 1; i < n; i++) {
        Order* key = arr[i];
        int j = i - 1;
        while (j >= 0 && comesBefore(key, arr[j])) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void printMasters(const MasterRing& ring) {
    cout << "Майстри, починаючи з наступного в черзі:\n";
    int width = 0;
    Master* p = ring.current;
    do {
        int len = strlen(p->name);
        if (len > width) width = len;
        p = p->next;
    } while (p != ring.current);

    p = ring.current;
    do {
        cout << left << setw(width) << p->name << right
             << "  виконано: " << p->done << ", виручка: " << p->revenue << " грн\n";
        p = p->next;
    } while (p != ring.current);
}

void showReport(const ServiceCenter& sc) {
    int n = sc.journal.size;
    if (n == 0) {
        cout << "Журнал порожній.\n";
    } else {
        Order** arr = new Order*[n];
        int i = 0;
        for (OrderNode* p = sc.journal.head; p != nullptr; p = p->next) {
            arr[i++] = &p->order;
        }
        sortOrders(arr, n);

        cout << "Замовлення за вартістю:\n";
        for (i = 0; i < n; i++) {
            char price[32];
            formatMoney(arr[i]->price, price);
            cout << "№" << arr[i]->id << "  " << setw(9) << price << " грн  " << statusName(arr[i]->status) << '\n';
        }

        Money diff = arr[0]->price - arr[n - 1]->price;
        cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн\n";
        delete[] arr;

        cout << "Виручка за завершеними ремонтами: " << revenue(sc.journal.head) << " грн\n";
    }
    printMasters(sc.masters);
}

void reverseJournal(ServiceCenter& sc) {
    if (sc.journal.head == nullptr) {
        cout << "Журнал порожній.\n";
        return;
    }
    reverseList(sc.journal);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << sc.journal.head->order.id
         << ", останнім №" << sc.journal.tail->order.id << ".\n";
}

bool readMasters(MasterRing& ring) {
    char line[LINE_SIZE];
    int n;
    int r = readField("Кількість майстрів (від 1 до 5): ", line);
    if (r != 1 || !parseInt(line, n) || n < 1 || n > MAX_MASTERS) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5.\n";
        return false;
    }

    r = readField("Імена майстрів через пробіл: ", line);
    char names[MAX_MASTERS][MASTER_NAME_MAX + 1];
    int count = 0;
    bool valid = (r == 1);

    int i = 0;
    while (valid) {
        while (line[i] == ' ' || line[i] == '\t') i++;
        if (line[i] == '\0') break;
        char token[LINE_SIZE];
        int len = 0;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t') {
            token[len++] = line[i++];
        }
        token[len] = '\0';
        if (!isLatinWord(token, MASTER_NAME_MAX) || count >= n) {
            valid = false;
            break;
        }
        strcpy(names[count++], token);
    }

    if (!valid || count != n) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів.\n";
        return false;
    }

    for (int a = 0; a < count; a++) {
        for (int b = a + 1; b < count; b++) {
            if (strcmp(names[a], names[b]) == 0) {
                cout << "Помилка: імена майстрів не повинні повторюватися.\n";
                return false;
            }
        }
    }

    for (int a = 0; a < count; a++) addMaster(ring, names[a]);
    return true;
}

void printMenu() {
    cout << "\n===== Сервісний центр =====\n"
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

void freeAll(ServiceCenter& sc) {
    clearQueue(sc.queue);
    clearList(sc.journal);
    clearActions(sc.actions);
    clearRing(sc.masters);
}

int main() {
    ServiceCenter sc;
    initList(sc.journal);
    initQueue(sc.queue);
    initRing(sc.masters);
    sc.actions.top = nullptr;
    sc.nextId = FIRST_ORDER_ID;

    if (!readMasters(sc.masters)) {
        freeAll(sc);
        return 0;
    }

    char line[LINE_SIZE];
    while (!inputEnded) {
        printMenu();
        int r = readField("Ваш вибір: ", line);
        if (r < 0) break;

        int choice;
        if (r == 0 || !parseInt(line, choice)) {
            cout << "Помилка: введіть номер пункту меню.\n";
            continue;
        }

        switch (choice) {
            case 1: addOrder(sc); break;
            case 2: showJournal(sc); break;
            case 3: assignOrder(sc); break;
            case 4: finishRepair(sc); break;
            case 5: deleteOrder(sc); break;
            case 6: undoLastAction(sc); break;
            case 7: showReport(sc); break;
            case 8: reverseJournal(sc); break;
            case 0: break;
            default: cout << "Помилка: пункту " << choice << " немає в меню.\n"; break;
        }
        if (choice == 0) {
            cout << "До побачення!\n";
            break;
        }
    }

    freeAll(sc);
    return 0;
}
