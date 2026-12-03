#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

enum class DeviceType { 
    PHONE = 1, 
    LAPTOP, TV 
};
enum class Status { 
    WAITING, 
    REPAIR, 
    DONE 
};
enum class ActionType { 
    ADD, 
    REMOVE 
};

struct Money {
    int hrn;
    int kop;
};

Money operator+(const Money &a, const Money &b) {
    Money r;
    r.hrn = a.hrn + b.hrn;
    r.kop = a.kop + b.kop;
    if (r.kop >= 100) {
        r.hrn++;
        r.kop -= 100;
    }
    return r;
}

Money operator-(const Money &a, const Money &b) {
    Money r;
    int totalA = a.hrn * 100 + a.kop;
    int totalB = b.hrn * 100 + b.kop;
    int diff = totalA - totalB;
    if (diff < 0) diff = 0;
    r.hrn = diff / 100;
    r.kop = diff % 100;
    return r;
}

Money operator*(const Money &a, int n) {
    Money r;
    int total = (a.hrn * 100 + a.kop) * n;
    r.hrn = total / 100;
    r.kop = total % 100;
    return r;
}

bool operator<(const Money &a, const Money &b) {
    int ta = a.hrn * 100 + a.kop;
    int tb = b.hrn * 100 + b.kop;
    return ta < tb;
}

ostream &operator<<(ostream &os, const Money &m) {
    os << m.hrn << "." << setfill('0') << setw(2) << m.kop << setfill(' ');
    return os;
}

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
    char masterName[24];
};

ostream &operator<<(ostream &os, const Order &o) {
    char details[32];
    if (o.type == DeviceType::PHONE) {
        sprintf(details, "IMEI %06d", o.info.imei);
    } else if (o.type == DeviceType::LAPTOP) {
        sprintf(details, "SN %s", o.info.serial);
    } else {
        sprintf(details, "%d inch", o.info.inches);
    }

    const char *typeStr = "PHONE";
    if (o.type == DeviceType::LAPTOP) typeStr = "LAPTOP";
    else if (o.type == DeviceType::TV) typeStr = "TV";

    const char *statusStr = "WAITING";
    if (o.status == Status::REPAIR) statusStr = "REPAIR";
    else if (o.status == Status::DONE) statusStr = "DONE";

    char priceBuf[32];
    sprintf(priceBuf, "%d.%02d", o.price.hrn, o.price.kop);

    os << "| " << setw(3) << right << o.id
       << " | " << setw(15) << left << o.client.name
       << " | " << o.client.phone
       << " | " << setfill('0') << setw(2) << o.date.day << "."
       << setw(2) << o.date.month << "." << o.date.year << setfill(' ')
       << " | " << setw(6) << left << typeStr
       << " | " << setw(14) << left << details
       << " | " << setw(2) << right << o.priority
       << " | " << setw(7) << left << statusStr
       << " | " << setw(9) << right << priceBuf << " |";
    return os;
}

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

void initList(OrderList &l) {
    l.head = nullptr;
    l.tail = nullptr;
    l.size = 0;
}

void appendToList(OrderList &l, const Order &o) {
    OrderNode *node = new OrderNode;
    node->data = o;
    node->prev = l.tail;
    node->next = nullptr;
    if (l.tail) l.tail->next = node;
    else l.head = node;
    l.tail = node;
    l.size++;
}

OrderNode *findById(const OrderList &l, int id) {
    OrderNode *p = l.head;
    while (p) {
        if (p->data.id == id) return p;
        p = p->next;
    }
    return nullptr;
}

void removeNode(OrderList &l, OrderNode *node) {
    if (node->prev) node->prev->next = node->next;
    else l.head = node->next;
    if (node->next) node->next->prev = node->prev;
    else l.tail = node->prev;
    l.size--;
}

void reverseList(OrderList &l) {
    OrderNode *p = l.head;
    while (p) {
        OrderNode *tmp = p->next;
        p->next = p->prev;
        p->prev = tmp;
        p = tmp;
    }
    OrderNode *tmp = l.head;
    l.head = l.tail;
    l.tail = tmp;
}

void freeList(OrderList &l) {
    OrderNode *p = l.head;
    while (p) {
        OrderNode *n = p->next;
        delete p;
        p = n;
    }
    l.head = l.tail = nullptr;
    l.size = 0;
}


struct QNode {
    Order *order;
    QNode *next;
};

struct Queue {
    QNode *head;
    int size;
};

void initQueue(Queue &q) {
    q.head = nullptr;
    q.size = 0;
}

void enqueue(Queue &q, Order *o) {
    QNode *node = new QNode;
    node->order = o;
    node->next = nullptr;

    if (!q.head || q.head->order->priority < o->priority) {
        node->next = q.head;
        q.head = node;
    } else {
        QNode *p = q.head;
        while (p->next && p->next->order->priority >= o->priority) {
            p = p->next;
        }
        node->next = p->next;
        p->next = node;
    }
    q.size++;
}

Order *dequeue(Queue &q) {
    if (!q.head) return nullptr;
    QNode *node = q.head;
    Order *o = node->order;
    q.head = node->next;
    delete node;
    q.size--;
    return o;
}

void removeFromQueue(Queue &q, Order *o) {
    QNode *p = q.head;
    QNode *prev = nullptr;
    while (p) {
        if (p->order == o) {
            if (prev) prev->next = p->next;
            else q.head = p->next;
            delete p;
            q.size--;
            return;
        }
        prev = p;
        p = p->next;
    }
}

void freeQueue(Queue &q) {
    QNode *p = q.head;
    while (p) {
        QNode *n = p->next;
        delete p;
        p = n;
    }
    q.head = nullptr;
    q.size = 0;
}

struct Master {
    char name[24];
    int doneCount;
    Money revenue;
    Master *next;
};

struct MasterRing {
    Master *head;
    Master *current;
    int count;
};

void freeMasters(MasterRing &r) {
    if (!r.head) return;
    Master *p = r.head;
    Master *last = r.head;
    while (last->next != r.head) last = last->next;
    last->next = nullptr;
    while (p) {
        Master *n = p->next;
        delete p;
        p = n;
    }
    r.head = r.current = nullptr;
    r.count = 0;
}


struct Action {
    ActionType type;
    Order copy;
    Action *next;
};

struct ActionStack {
    Action *top;
};

void initStack(ActionStack &s) {
    s.top = nullptr;
}

void pushAction(ActionStack &s, ActionType t, const Order &o) {
    Action *a = new Action;
    a->type = t;
    a->copy = o;
    a->next = s.top;
    s.top = a;
}

bool popAction(ActionStack &s, Action &out) {
    if (!s.top) return false;
    Action *a = s.top;
    out = *a;
    s.top = a->next;
    delete a;
    return true;
}

void freeStack(ActionStack &s) {
    while (s.top) {
        Action *n = s.top->next;
        delete s.top;
        s.top = n;
    }
}


struct NumNode {
    int total;
    NumNode *next;
};

bool evalRPN(const char *expr, Money &res) {
    bool empty = true;
    for (int i = 0; expr[i]; i++) {
        if (!isspace((unsigned char)expr[i])) { empty = false; break; }
    }
    if (empty) {
        cout << "Помилка у виразі: порожній вираз." << endl;
        return false;
    }

    NumNode *stack = nullptr;
    int stackSize = 0;

    const char *p = expr;
    while (*p) {
        while (*p && isspace((unsigned char)*p)) p++;
        if (!*p) break;

        char token[64];
        int ti = 0;
        bool tokenTooLong = false;
        while (*p && !isspace((unsigned char)*p)) {
            if (ti < 63) token[ti++] = *p;
            else tokenTooLong = true;
            p++;
        }
        token[ti] = '\0';

        if (tokenTooLong) {
            cout << "Помилка у виразі: токен задовгий." << endl;
            while (stack) { NumNode *n = stack->next; delete stack; stack = n; }
            return false;
        }

        if (ti == 1 && (token[0] == '+' || token[0] == '-' || token[0] == '*')) {
            char op = token[0];
            if (stackSize < 2) {
                cout << "Помилка у виразі: для операції «" << op << "» бракує чисел." << endl;
                while (stack) { NumNode *n = stack->next; delete stack; stack = n; }
                return false;
            }
            int b = stack->total;
            NumNode *tmp = stack;
            stack = stack->next;
            delete tmp;
            int a = stack->total;
            tmp = stack;
            stack = stack->next;
            delete tmp;
            stackSize -= 2;

            int r;
            if (op == '+') {
                r = a + b;
            } else if (op == '-') {
                r = a - b;
                if (r < 0) {
                    cout << "Помилка у виразі: проміжний результат від'ємний." << endl;
                    while (stack) { NumNode *n = stack->next; delete stack; stack = n; }
                    return false;
                }
            } else {
                int mult = b / 100;
                if (b % 100 != 0 || mult < 1 || mult > 100) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100." << endl;
                    while (stack) { NumNode *n = stack->next; delete stack; stack = n; }
                    return false;
                }
                r = a * mult;
            }

            if (r > 10000000) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                while (stack) { NumNode *n = stack->next; delete stack; stack = n; }
                return false;
            }

            NumNode *nn = new NumNode;
            nn->total = r;
            nn->next = stack;
            stack = nn;
            stackSize++;
        } else {
            bool valid = true;
            int digitsBefore = 0, digitsAfter = 0;
            bool dot = false;
            for (int i = 0; token[i]; i++) {
                if (token[i] == '.') {
                    if (dot) { valid = false; break; }
                    dot = true;
                } else if (isdigit((unsigned char)token[i])) {
                    if (dot) digitsAfter++;
                    else digitsBefore++;
                } else {
                    valid = false;
                    break;
                }
            }
            if (!valid || digitsBefore == 0 || digitsBefore > 6 || digitsAfter > 2 || (dot && digitsAfter == 0)) {
                cout << "Помилка у виразі: «" << token << "» не є числом або операцією." << endl;
                while (stack) { NumNode *n = stack->next; delete stack; stack = n; }
                return false;
            }

            int hrn = 0, kop = 0;
            int i = 0;
            while (token[i] && token[i] != '.') {
                hrn = hrn * 10 + (token[i] - '0');
                i++;
            }
            if (token[i] == '.') {
                i++;
                if (token[i]) { kop += (token[i] - '0') * 10; i++; }
                if (token[i]) { kop += (token[i] - '0'); i++; }
            }
            int total = hrn * 100 + kop;
            if (total > 10000000) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                while (stack) { NumNode *n = stack->next; delete stack; stack = n; }
                return false;
            }
            NumNode *nn = new NumNode;
            nn->total = total;
            nn->next = stack;
            stack = nn;
            stackSize++;
        }
    }

    if (stackSize != 1) {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << stackSize << ", а має бути одне." << endl;
        while (stack) { NumNode *n = stack->next; delete stack; stack = n; }
        return false;
    }

    int total = stack->total;
    delete stack;

    if (total == 0) {
        cout << "Помилка у виразі: кінцевий результат 0.00." << endl;
        return false;
    }

    res.hrn = total / 100;
    res.kop = total % 100;
    return true;
}


bool isValidName(const char *s) {
    int len = strlen(s);
    if (len < 1 || len > 15) return false;
    for (int i = 0; i < len; i++) {
        if (!isalpha((unsigned char)s[i])) return false;
    }
    return true;
}

bool isValidPhone(const char *s) {
    if (strlen(s) != 10) return false;
    if (s[0] != '0') return false;
    for (int i = 0; i < 10; i++) {
        if (!isdigit((unsigned char)s[i])) return false;
    }
    return true;
}

bool isLeap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int daysInMonth(int m, int y) {
    if (m == 2) return isLeap(y) ? 29 : 28;
    if (m == 4 || m == 6 || m == 9 || m == 11) return 30;
    return 31;
}

bool isValidDate(const char *s, Date &d) {
    if (strlen(s) != 10) return false;
    if (s[2] != '.' || s[5] != '.') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit((unsigned char)s[i])) return false;
    }
    d.day = (s[0] - '0') * 10 + (s[1] - '0');
    d.month = (s[3] - '0') * 10 + (s[4] - '0');
    d.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
    if (d.year < 2000 || d.year > 2099) return false;
    if (d.month < 1 || d.month > 12) return false;
    if (d.day < 1 || d.day > daysInMonth(d.month, d.year)) return false;
    return true;
}


int nextId = 101;

void printMenu() {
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

void printTableHeader() {
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+" << endl;
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |" << endl;
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+" << endl;
}

void printJournal(OrderList &list, Queue &q) {
    if (list.size == 0) {
        cout << "Журнал порожній." << endl;
        return;
    }
    printTableHeader();
    OrderNode *p = list.head;
    while (p) {
        cout << p->data << endl;
        p = p->next;
    }
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+" << endl;
    cout << "Усього замовлень: " << list.size << ", у черзі на ремонт: " << q.size << endl;
}

Money revenue(const OrderNode *p) {
    if (!p) {
        Money zero = {0, 0};
        return zero;
    }
    Money rest = revenue(p->next);
    if (p->data.status == Status::DONE) {
        return p->data.price + rest;
    }
    return rest;
}

void sortOrders(Order **arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            bool swap = false;
            int a = arr[j]->price.hrn * 100 + arr[j]->price.kop;
            int b = arr[j+1]->price.hrn * 100 + arr[j+1]->price.kop;
            if (a < b) swap = true;
            else if (a == b && arr[j]->id > arr[j+1]->id) swap = true;
            if (swap) {
                Order *t = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = t;
            }
        }
    }
}

const int BUF_SIZE = 512;
const int CHOICE_EOF = -1;
const int CHOICE_INVALID = -2;

enum class InputResult { OK, INVALID, END };

bool readLine(const char *prompt, char *buf) {
    cout << prompt;
    return !cin.getline(buf, BUF_SIZE).fail();
}

bool parseNumber(const char *s, int maxLen, int &out) {
    out = 0;
    if (s[0] == '\0' || (int)strlen(s) > maxLen) return false;
    for (int i = 0; s[i]; i++) {
        if (!isdigit((unsigned char)s[i])) return false;
        out = out * 10 + (s[i] - '0');
    }
    return true;
}

int readMenuChoice() {
    char buf[BUF_SIZE];
    if (!readLine("Ваш вибір: ", buf)) {
        cout << endl;
        return CHOICE_EOF;
    }
    int choice;
    if (!parseNumber(buf, BUF_SIZE, choice)) {
        cout << "Помилка: введіть номер пункту меню." << endl;
        return CHOICE_INVALID;
    }
    if (choice < 0 || choice > 8) {
        cout << "Помилка: пункту " << choice << " немає в меню." << endl;
        return CHOICE_INVALID;
    }
    return choice;
}

bool readMasterCount(int &n) {
    char buf[BUF_SIZE];
    if (!readLine("Кількість майстрів (від 1 до 5): ", buf)) {
        cout << "Помилка: не вдалося зчитати кількість майстрів." << endl;
        return false;
    }
    if (!parseNumber(buf, 1, n) || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути від 1 до 5." << endl;
        return false;
    }
    return true;
}

bool namesError(int n) {
    cout << "Помилка: кількість імен має дорівнювати " << n << ", кожне ім'я з латинських літер, до 23 символів." << endl;
    return false;
}

bool splitNames(const char *buf, char names[][24], int &nameCount) {
    bool namesOk = true;
    nameCount = 0;
    int i = 0;
    while (buf[i]) {
        while (buf[i] == ' ') i++;
        if (!buf[i]) break;
        if (nameCount >= 5) {
            nameCount++;
            break;
        }
        int len = 0;
        while (buf[i] && buf[i] != ' ') {
            if (len < 23) names[nameCount][len] = buf[i];
            else namesOk = false;
            len++;
            i++;
        }
        if (len > 23) namesOk = false;
        names[nameCount][len < 24 ? len : 23] = '\0';
        nameCount++;
    }
    return namesOk;
}

bool checkNames(char names[][24], int n) {
    for (int k = 0; k < n; k++) {
        int len = strlen(names[k]);
        if (len < 1 || len > 23) return namesError(n);
        for (int j = 0; j < len; j++) {
            if (!isalpha((unsigned char)names[k][j])) return namesError(n);
        }
    }
    for (int a = 0; a < n; a++) {
        for (int b = a + 1; b < n; b++) {
            if (strcmp(names[a], names[b]) == 0) {
                cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
                return false;
            }
        }
    }
    return true;
}

bool readMasterNames(char names[][24], int n) {
    char buf[BUF_SIZE];
    if (!readLine("Імена майстрів через пробіл: ", buf)) {
        cout << "Помилка: не вдалося зчитати імена майстрів." << endl;
        return false;
    }
    int nameCount;
    bool namesOk = splitNames(buf, names, nameCount);
    if (!namesOk || nameCount != n) return namesError(n);
    return checkNames(names, n);
}

void buildRing(MasterRing &ring, char names[][24], int n) {
    ring.head = nullptr;
    ring.current = nullptr;
    ring.count = 0;

    Master *last = nullptr;
    for (int k = 0; k < n; k++) {
        Master *m = new Master;
        strcpy(m->name, names[k]);
        m->doneCount = 0;
        m->revenue.hrn = 0;
        m->revenue.kop = 0;
        m->next = nullptr;
        if (!ring.head) ring.head = m;
        else last->next = m;
        last = m;
        ring.count++;
    }
    last->next = ring.head;
    ring.current = ring.head;
}

bool readMasters(MasterRing &ring) {
    int n;
    if (!readMasterCount(n)) return false;
    char names[5][24];
    if (!readMasterNames(names, n)) return false;
    buildRing(ring, names, n);
    return true;
}

bool isValidSerial(const char *s) {
    int len = strlen(s);
    if (len < 1 || len > 11) return false;
    for (int i = 0; i < len; i++) {
        if (!isupper((unsigned char)s[i]) && !isdigit((unsigned char)s[i])) return false;
    }
    return true;
}

InputResult invalid(const char *msg) {
    cout << msg << endl;
    return InputResult::INVALID;
}

InputResult readClientName(Order &o, char *buf) {
    if (!readLine("Ім'я клієнта: ", buf)) return InputResult::END;
    if (!isValidName(buf)) return invalid("Помилка: ім'я має містити від 1 до 15 латинських літер.");
    strcpy(o.client.name, buf);
    return InputResult::OK;
}

InputResult readPhone(Order &o, char *buf) {
    if (!readLine("Телефон (10 цифр): ", buf)) return InputResult::END;
    if (!isValidPhone(buf)) return invalid("Помилка: телефон має складатися з 10 цифр і починатися з 0.");
    strcpy(o.client.phone, buf);
    return InputResult::OK;
}

InputResult readDate(Order &o, char *buf) {
    if (!readLine("Дата прийому (ДД.ММ.РРРР): ", buf)) return InputResult::END;
    if (!isValidDate(buf, o.date)) return invalid("Помилка: некоректна дата.");
    return InputResult::OK;
}

InputResult readType(Order &o, char *buf) {
    if (!readLine("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ", buf)) return InputResult::END;
    if (strlen(buf) != 1 || buf[0] < '1' || buf[0] > '3') {
        return invalid("Помилка: тип пристрою має бути 1, 2 або 3.");
    }
    o.type = (DeviceType)(buf[0] - '0');
    return InputResult::OK;
}

InputResult readImei(Order &o, char *buf) {
    if (!readLine("Останні 6 цифр IMEI: ", buf)) return InputResult::END;
    int imei;
    if (strlen(buf) != 6 || !parseNumber(buf, 6, imei)) return invalid("Помилка: потрібно рівно 6 цифр.");
    o.info.imei = imei;
    return InputResult::OK;
}

InputResult readSerial(Order &o, char *buf) {
    if (!readLine("Серійний номер (до 11 символів): ", buf)) return InputResult::END;
    if (!isValidSerial(buf)) {
        return invalid("Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр.");
    }
    strcpy(o.info.serial, buf);
    return InputResult::OK;
}

InputResult readInches(Order &o, char *buf) {
    if (!readLine("Діагональ (дюймів, 19-100): ", buf)) return InputResult::END;
    int inches;
    if (!parseNumber(buf, BUF_SIZE, inches) || inches < 19 || inches > 100) {
        return invalid("Помилка: діагональ має бути від 19 до 100 дюймів.");
    }
    o.info.inches = inches;
    return InputResult::OK;
}

InputResult readDeviceInfo(Order &o, char *buf) {
    if (o.type == DeviceType::PHONE) return readImei(o, buf);
    if (o.type == DeviceType::LAPTOP) return readSerial(o, buf);
    return readInches(o, buf);
}

InputResult readProblem(Order &o, char *buf) {
    if (!readLine("Опис несправності: ", buf)) return InputResult::END;
    int len = strlen(buf);
    if (len < 1 || len > 80) return invalid("Помилка: опис має бути від 1 до 80 байтів.");
    strcpy(o.problem, buf);
    return InputResult::OK;
}

InputResult readPriority(Order &o, char *buf) {
    if (!readLine("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ", buf)) return InputResult::END;
    if (strlen(buf) != 1 || buf[0] < '1' || buf[0] > '3') {
        return invalid("Помилка: пріоритет має бути 1, 2 або 3.");
    }
    o.priority = buf[0] - '0';
    return InputResult::OK;
}

InputResult readPrice(Order &o, char *buf) {
    if (!readLine("Вартість (обернений польський запис): ", buf)) return InputResult::END;
    if (!evalRPN(buf, o.price)) return InputResult::INVALID;
    return InputResult::OK;
}

InputResult readOrder(Order &o) {
    char buf[BUF_SIZE];
    InputResult r = readClientName(o, buf);
    if (r == InputResult::OK) r = readPhone(o, buf);
    if (r == InputResult::OK) r = readDate(o, buf);
    if (r == InputResult::OK) r = readType(o, buf);
    if (r == InputResult::OK) r = readDeviceInfo(o, buf);
    if (r == InputResult::OK) r = readProblem(o, buf);
    if (r == InputResult::OK) r = readPriority(o, buf);
    if (r == InputResult::OK) r = readPrice(o, buf);
    return r;
}

bool readOrderId(int &id) {
    char buf[BUF_SIZE];
    readLine("Номер замовлення: ", buf);
    if (!parseNumber(buf, 9, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return false;
    }
    return true;
}

void enqueueNewOrder(OrderList &list, Queue &queue, const Order &o) {
    appendToList(list, o);
    OrderNode *node = list.tail;
    enqueue(queue, &node->data);
}

void eraseOrder(OrderList &list, Queue &queue, OrderNode *node) {
    removeFromQueue(queue, &node->data);
    removeNode(list, node);
    delete node;
}

Master *findMaster(const MasterRing &ring, const char *name) {
    Master *m = ring.head;
    do {
        if (strcmp(m->name, name) == 0) return m;
        m = m->next;
    } while (m != ring.head);
    return nullptr;
}

const char *statusName(Status s) {
    if (s == Status::WAITING) return "WAITING";
    if (s == Status::REPAIR) return "REPAIR";
    return "DONE";
}

bool addOrder(OrderList &list, Queue &queue, ActionStack &stack) {
    Order o;
    InputResult r = readOrder(o);
    if (r == InputResult::END) return false;
    if (r == InputResult::INVALID) return true;

    o.id = nextId++;
    o.status = Status::WAITING;
    strcpy(o.masterName, "");

    enqueueNewOrder(list, queue, o);
    pushAction(stack, ActionType::ADD, o);

    cout << "Замовлення №" << o.id << " додано: вартість " << o.price
         << " грн, у черзі на ремонт: " << queue.size << "." << endl;
    return true;
}

void assignToMaster(Queue &queue, MasterRing &ring) {
    if (!queue.head) {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }
    Order *o = dequeue(queue);
    strcpy(o->masterName, ring.current->name);
    o->status = Status::REPAIR;

    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority
         << ") передано майстру " << ring.current->name << "." << endl;
    cout << "Несправність: " << o->problem << endl;
    cout << "У черзі залишилось: " << queue.size << endl;

    ring.current = ring.current->next;
}

void finishRepair(OrderList &list, MasterRing &ring) {
    int id;
    if (!readOrderId(id)) return;

    OrderNode *node = findById(list, id);
    if (!node) {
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

    Master *found = findMaster(ring, node->data.masterName);
    node->data.status = Status::DONE;
    if (found) {
        found->doneCount++;
        found->revenue = found->revenue + node->data.price;
        cout << "Ремонт замовлення №" << id << " завершено. Майстер "
             << found->name << ": виконано " << found->doneCount
             << ", виручка " << found->revenue << " грн." << endl;
    }
}

void deleteOrder(OrderList &list, Queue &queue, ActionStack &stack) {
    int id;
    if (!readOrderId(id)) return;

    OrderNode *node = findById(list, id);
    if (!node) {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (node->data.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }

    Order copy = node->data;
    eraseOrder(list, queue, node);

    pushAction(stack, ActionType::REMOVE, copy);
    cout << "Замовлення №" << id << " видалено. У журналі: "
         << list.size << ", у черзі: " << queue.size << "." << endl;
}

void undoAdd(OrderList &list, Queue &queue, const Order &copy) {
    OrderNode *node = findById(list, copy.id);
    if (!node) {
        cout << "Замовлення №" << copy.id << " вже відсутнє в журналі." << endl;
        return;
    }
    if (node->data.status != Status::WAITING) {
        cout << "Додавання замовлення №" << copy.id
             << " скасувати неможливо: його вже передано майстру." << endl;
        return;
    }
    eraseOrder(list, queue, node);
    cout << "Скасовано додавання замовлення №" << copy.id << "." << endl;
}

void undoRemove(OrderList &list, Queue &queue, const Order &copy) {
    enqueueNewOrder(list, queue, copy);
    cout << "Скасовано видалення замовлення №" << copy.id
         << ": його повернуто в кінець журналу і в чергу." << endl;
}

void undoLastAction(OrderList &list, Queue &queue, ActionStack &stack) {
    Action act;
    if (!popAction(stack, act)) {
        cout << "Немає дій для скасування." << endl;
        return;
    }
    if (act.type == ActionType::ADD) undoAdd(list, queue, act.copy);
    else undoRemove(list, queue, act.copy);
}

void printPriceReport(OrderList &list) {
    Order **arr = new Order*[list.size];
    OrderNode *p = list.head;
    int idx = 0;
    while (p) {
        arr[idx++] = &p->data;
        p = p->next;
    }
    sortOrders(arr, list.size);

    cout << "Замовлення за вартістю:" << endl;
    for (int i = 0; i < list.size; i++) {
        cout << "  №" << arr[i]->id << "    " << setw(8) << right
             << arr[i]->price << " грн  " << statusName(arr[i]->status) << endl;
    }

    Money maxP = arr[0]->price;
    Money minP = arr[list.size - 1]->price;
    Money diff = maxP - minP;
    cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн" << endl;

    Money rev = revenue(list.head);
    cout << "Виручка за завершеними ремонтами: " << rev << " грн" << endl;

    delete[] arr;
}

void printMasters(const MasterRing &ring) {
    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    Master *m = ring.current;
    do {
        cout << "  " << setw(12) << left << m->name
             << " виконано: " << m->doneCount
             << ", виручка: " << m->revenue << " грн" << endl;
        m = m->next;
    } while (m != ring.current);
}

void printReport(OrderList &list, const MasterRing &ring) {
    if (list.size == 0) {
        cout << "Журнал порожній." << endl;
        return;
    }
    printPriceReport(list);
    printMasters(ring);
}

void reverseJournal(OrderList &list) {
    if (list.size == 0) {
        cout << "Журнал порожній." << endl;
        return;
    }
    reverseList(list);
    cout << "Журнал розвернуто: тепер першим іде замовлення №"
         << list.head->data.id << ", останнім №"
         << list.tail->data.id << "." << endl;
}

int main() {
    MasterRing ring;
    if (!readMasters(ring)) return 0;

    OrderList list;
    initList(list);
    Queue queue;
    initQueue(queue);
    ActionStack stack;
    initStack(stack);

    bool running = true;
    while (running) {
        printMenu();
        int choice = readMenuChoice();
        if (choice == CHOICE_EOF) break;
        if (choice == CHOICE_INVALID) continue;

        switch (choice) {
        case 0: 
            running = false; 
            break;
        case 1: 
            running = addOrder(list, queue, stack); 
            break;
        case 2: 
            printJournal(list, queue); 
            break;
        case 3: 
            assignToMaster(queue, ring); 
            break;
        case 4:     
            finishRepair(list, ring); 
            break;
        case 5: 
            deleteOrder(list, queue, stack); 
            break;
        case 6: 
            undoLastAction(list, queue, stack); 
            break;
        case 7: 
            printReport(list, ring); 
            break;
        case 8: 
            reverseJournal(list); 
            break;
        }
    }

    freeList(list);
    freeQueue(queue);
    freeStack(stack);
    freeMasters(ring);

    return 0;
}