/*
Епік 6. Practice task
Авторка: Софія Ліс
Група: ші-11
*/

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

// журнал: двозв'язний список
struct OrderNode {
    Order data;
    OrderNode* prev;
    OrderNode* next;
};

struct OrderList {
    OrderNode* head;
    OrderNode* tail;
    int size;
};

// пріоритетна черга: однозв'язний список вказівників на замовлення з журналу
struct QNode {
    Order* order;
    QNode* next;
};

struct PriorityQueue {
    QNode* head;
    int size;
};

// майстри: кільцевий список
struct Master {
    char name[24];
    int done;
    Money revenue;
    Master* next;
};

// стек дій для скасування
struct Action {
    ActionType type;
    Order order;
    Action* next;
};

// стек чисел для обчислення виразу
struct NumNode {
    Money value;
    NumNode* next;
};

// Money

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
    char buf[32];
    sprintf(buf, "%d.%02d", m.hrn, m.kop);
    os << buf;
    return os;
}

// Order
const char* typeName(DeviceType t) {
    if (t == DeviceType::PHONE) {
        return "PHONE";
    }
    if (t == DeviceType::LAPTOP) {
        return "LAPTOP";
    }
    return "TV";
}

const char* statusName(Status s) {
    if (s == Status::WAITING) {
        return "WAITING";
    }
    if (s == Status::REPAIR) {
        return "REPAIR";
    }
    return "DONE";
}

ostream& operator<<(ostream& os, const Order& o) {
    char details[32];
    if (o.type == DeviceType::PHONE) {
        sprintf(details, "IMEI %06d", o.info.imei);
    } else if (o.type == DeviceType::LAPTOP) {
        sprintf(details, "SN %s", o.info.serial);
    } else {
        sprintf(details, "%d inch", o.info.inches);
    }

    char price[32];
    sprintf(price, "%d.%02d", o.price.hrn, o.price.kop);

    char line[256];
    sprintf(line, "| %3d | %-15s | %-10s | %02d.%02d.%04d | %-6s | %-14s | %2d | %-7s | %9s |",
            o.id, o.client.name, o.client.phone,
            o.date.day, o.date.month, o.date.year,
            typeName(o.type), details, o.priority, statusName(o.status), price);
    os << line;
    return os;
}

// ввід і валдіація читає рядок
bool readLine(char* buf, int size) {
    cin.getline(buf, size);

    if (cin.fail() && !cin.eof()) {
        cin.clear();
        cin.ignore(100000, '\n');
    } else if (cin.fail()) {
        return false;
    }

    int len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    }
    return true;
}

bool ask(const char* prompt, char* buf, int size) {
    cout << prompt;
    return readLine(buf, size);
}

// ціле число з необов'язковим знаком мінус, до 9 цифр
bool parseInt(const char* s, int& value) {
    int i = 0;
    bool negative = false;

    if (s[0] == '-') {
        negative = true;
        i = 1;
    }

    int digits = strlen(s) - i;
    if (digits < 1 || digits > 9) {
        return false;
    }

    value = 0;
    for (; s[i] != '\0'; i++) {
        if (!isdigit((unsigned char)s[i])) {
            return false;
        }
        value = value * 10 + (s[i] - '0');
    }

    if (negative) {
        value = -value;
    }
    return true;
}

bool isLatinWord(const char* s, int maxLen) {
    int len = strlen(s);
    if (len < 1 || len > maxLen) {
        return false;
    }

    for (int i = 0; i < len; i++) {
        bool letter = (s[i] >= 'a' && s[i] <= 'z') || (s[i] >= 'A' && s[i] <= 'Z');
        if (!letter) {
            return false;
        }
    }
    return true;
}

bool checkPhone(const char* s) {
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

bool isLeap(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

// 0 - добре, 1 - неправильний формат, 2 - такої дати немає
int parseDate(const char* s, Date& d) {
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.') {
        return 1;
    }

    for (int i = 0; i < 10; i++) {
        if (i != 2 && i != 5 && !isdigit((unsigned char)s[i])) {
            return 1;
        }
    }

    d.day = (s[0] - '0') * 10 + (s[1] - '0');
    d.month = (s[3] - '0') * 10 + (s[4] - '0');
    d.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');

    if (d.year < 2000 || d.year > 2099 || d.month < 1 || d.month > 12) {
        return 2;
    }

    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = daysInMonth[d.month - 1];
    if (d.month == 2 && isLeap(d.year)) {
        maxDay = 29;
    }

    if (d.day < 1 || d.day > maxDay) {
        return 2;
    }
    return 0;
}

bool checkImei(const char* s, int& imei) {
    if (strlen(s) != 6) {
        return false;
    }

    imei = 0;
    for (int i = 0; i < 6; i++) {
        if (!isdigit((unsigned char)s[i])) {
            return false;
        }
        imei = imei * 10 + (s[i] - '0');
    }
    return true;
}

bool checkSerial(const char* s) {
    int len = strlen(s);
    if (len < 1 || len > 11) {
        return false;
    }

    for (int i = 0; i < len; i++) {
        bool ok = (s[i] >= 'A' && s[i] <= 'Z') || isdigit((unsigned char)s[i]);
        if (!ok) {
            return false;
        }
    }
    return true;
}

// cтек чисел і обернений польський запис

void numPush(NumNode*& top, const Money& value) {
    NumNode* node = new NumNode;
    node->value = value;
    node->next = top;
    top = node;
}

Money numPop(NumNode*& top) {
    NumNode* node = top;
    Money value = node->value;
    top = node->next;
    delete node;
    return value;
}

int numCount(const NumNode* top) {
    int count = 0;
    while (top != nullptr) {
        count++;
        top = top->next;
    }
    return count;
}

void numClear(NumNode*& top) {
    while (top != nullptr) {
        numPop(top);
    }
}

// число: до 6 цифр цілої частини і до 2 після крапки
bool parseNumber(const char* s, Money& m) {
    int i = 0;
    int hrn = 0;

    while (isdigit((unsigned char)s[i])) {
        hrn = hrn * 10 + (s[i] - '0');
        i++;
    }
    if (i < 1 || i > 6) {
        return false;
    }

    int kop = 0;
    if (s[i] == '.') {
        i++;
        int start = i;
        while (isdigit((unsigned char)s[i])) {
            kop = kop * 10 + (s[i] - '0');
            i++;
        }

        int fracDigits = i - start;
        if (fracDigits < 1 || fracDigits > 2) {
            return false;
        }
        if (fracDigits == 1) {
            kop *= 10;
        }
    }

    if (s[i] != '\0') {
        return false;
    }

    m.hrn = hrn;
    m.kop = kop;
    return true;
}

bool rpnError(NumNode*& top, const char* message) {
    cout << "Помилка у виразі: " << message << "\n";
    numClear(top);
    return false;
}

bool evalRPN(const char* expr, Money& res) {
    const Money limit = {100000, 0};
    NumNode* top = nullptr;
    char token[256];
    int i = 0;
    int tokens = 0;

    while (true) {
        while (expr[i] == ' ' || expr[i] == '\t') {
            i++;
        }
        if (expr[i] == '\0') {
            break;
        }

        int len = 0;
        while (expr[i] != '\0' && expr[i] != ' ' && expr[i] != '\t') {
            token[len] = expr[i];
            len++;
            i++;
        }
        token[len] = '\0';
        tokens++;

        bool isOperation = len == 1 && (token[0] == '+' || token[0] == '-' || token[0] == '*');

        if (isOperation) {
            if (numCount(top) < 2) {
                char message[64];
                sprintf(message, "для операції «%c» бракує чисел.", token[0]);
                return rpnError(top, message);
            }

            Money b = numPop(top);
            Money a = numPop(top);
            Money result;

            if (token[0] == '+') {
                result = a + b;
            } else if (token[0] == '-') {
                if (a < b) {
                    return rpnError(top, "проміжний результат від'ємний.");
                }
                result = a - b;
            } else {
                if (b.kop != 0 || b.hrn < 1 || b.hrn > 100) {
                    return rpnError(top, "множник має бути цілим числом від 1 до 100.");
                }
                result = a * b.hrn;
            }

            if (limit < result) {
                return rpnError(top, "сума перевищує 100000.00 грн.");
            }
            numPush(top, result);
        } else {
            Money number;
            if (!parseNumber(token, number)) {
                char message[320];
                sprintf(message, "«%s» не є числом або операцією.", token);
                return rpnError(top, message);
            }
            if (limit < number) {
                return rpnError(top, "сума перевищує 100000.00 грн.");
            }
            numPush(top, number);
        }
    }

    if (tokens == 0) {
        return rpnError(top, "порожній вираз.");
    }

    int left = numCount(top);
    if (left != 1) {
        char message[96];
        sprintf(message, "у стеку залишилось чисел: %d, а має бути одне.", left);
        return rpnError(top, message);
    }

    res = numPop(top);
    if (res.hrn == 0 && res.kop == 0) {
        cout << "Помилка у виразі: вартість має бути більшою за 0.00 грн.\n";
        return false;
    }
    return true;
}

// журнал (двозв'язний список)

OrderNode* listPushBack(OrderList& list, const Order& order) {
    OrderNode* node = new OrderNode;
    node->data = order;
    node->prev = list.tail;
    node->next = nullptr;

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
    OrderNode* p = list.head;
    while (p != nullptr) {
        if (p->data.id == id) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

void listRemove(OrderList& list, OrderNode* node) {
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

void listReverse(OrderList& list) {
    OrderNode* p = list.head;
    while (p != nullptr) {
        OrderNode* next = p->next;
        p->next = p->prev;
        p->prev = next;
        p = next;
    }

    OrderNode* t = list.head;
    list.head = list.tail;
    list.tail = t;
}

void listClear(OrderList& list) {
    while (list.head != nullptr) {
        OrderNode* next = list.head->next;
        delete list.head;
        list.head = next;
    }
    list.tail = nullptr;
    list.size = 0;
}

// черга з пріоритетом стає за всіма замовленнями з таким самим або вищим пріоритетом
void queuePush(PriorityQueue& q, Order* order) {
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

Order* queuePop(PriorityQueue& q) {
    QNode* node = q.head;
    Order* order = node->order;
    q.head = node->next;
    delete node;
    q.size--;
    return order;
}

void queueRemove(PriorityQueue& q, const Order* order) {
    QNode* prev = nullptr;
    QNode* p = q.head;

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
        q.head = p->next;
    }
    delete p;
    q.size--;
}

void queueClear(PriorityQueue& q) {
    while (q.head != nullptr) {
        queuePop(q);
    }
}

// стек дій
void actionPush(Action*& top, ActionType type, const Order& order) {
    Action* node = new Action;
    node->type = type;
    node->order = order;
    node->next = top;
    top = node;
}

void actionClear(Action*& top) {
    while (top != nullptr) {
        Action* next = top->next;
        delete top;
        top = next;
    }
}

// кільце майстрів
Master* findMaster(Master* current, const char* name) {
    Master* p = current;
    do {
        if (strcmp(p->name, name) == 0) {
            return p;
        }
        p = p->next;
    } while (p != current);
    return nullptr;
}

void mastersClear(Master*& current) {
    if (current == nullptr) {
        return;
    }

    Master* p = current->next;
    while (p != current) {
        Master* next = p->next;
        delete p;
        p = next;
    }
    delete current;
    current = nullptr;
}

// зчитує майстрів
bool readMasters(Master*& current) {
    char line[256];
    int n;

    if (!ask("Кількість майстрів (від 1 до 5): ", line, sizeof(line))) {
        return false;
    }
    if (!parseInt(line, n) || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5.\n";
        return false;
    }

    if (!ask("Імена майстрів через пробіл: ", line, sizeof(line))) {
        return false;
    }

    char names[5][24];
    int count = 0;
    bool ok = true;
    char* word = strtok(line, " ");

    while (word != nullptr) {
        if (count >= n || !isLatinWord(word, 23)) {
            ok = false;
            break;
        }
        strcpy(names[count], word);
        count++;
        word = strtok(nullptr, " \t");
    }

    if (!ok || count != n) {
        cout << "Помилка: кількість імен має дорівнювати " << n << ", кожне ім'я з латинських літер, до 23 символів.\n";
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
    last->next = first; // кільце

    current = first;
    return true;
}

// сортування для звіту 
bool goesBefore(const Order* a, const Order* b) {
    if (toKop(a->price) != toKop(b->price)) {
        return b->price < a->price;
    }
    return a->id < b->id;
}

void merge(Order** arr, Order** tmp, int left, int mid, int right) {
    int i = left;
    int j = mid;
    int t = left;

    while (i < mid && j < right) {
        if (!goesBefore(arr[j], arr[i])) {
            tmp[t] = arr[i];
            i++;
        } else {
            tmp[t] = arr[j];
            j++;
        }
        t++;
    }

    while (i < mid) {
        tmp[t] = arr[i];
        i++;
        t++;
    }

    while (j < right) {
        tmp[t] = arr[j];
        j++;
        t++;
    }

    for (int p = left; p < right; p++) {
        arr[p] = tmp[p];
    }
}

void mergeSort(Order** arr, Order** tmp, int left, int right) {
    if (right - left <= 1) {
        return;
    }

    int mid = (left + right) / 2;
    mergeSort(arr, tmp, left, mid);
    mergeSort(arr, tmp, mid, right);
    merge(arr, tmp, left, mid, right);
}

Money revenue(const OrderNode* p) {
    if (p == nullptr) {
        return {0, 0};
    }

    Money rest = revenue(p->next);
    if (p->data.status == Status::DONE) {
        return p->data.price + rest;
    }
    return rest;
}

// пункт 1
void addOrder(OrderList& list, PriorityQueue& q, Action*& actions, int& nextId) {
    Order o;
    char line[256];
    int value;

    if (!ask("Ім'я клієнта: ", line, sizeof(line))) {
        return;
    }
    if (!isLatinWord(line, 15)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return;
    }
    strcpy(o.client.name, line);

    if (!ask("Телефон (10 цифр): ", line, sizeof(line))) {
        return;
    }
    if (!checkPhone(line)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return;
    }
    strcpy(o.client.phone, line);

    if (!ask("Дата прийому (ДД.ММ.РРРР): ", line, sizeof(line))) {
        return;
    }
    int dateResult = parseDate(line, o.date);
    if (dateResult == 1) {
        cout << "Помилка: дата має бути у форматі ДД.ММ.РРРР.\n";
        return;
    }
    if (dateResult == 2) {
        cout << "Помилка: некоректна дата.\n";
        return;
    }

    if (!ask("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ", line, sizeof(line))) {
        return;
    }
    if (!parseInt(line, value) || value < 1 || value > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";
        return;
    }
    o.type = (DeviceType)value;

    if (o.type == DeviceType::PHONE) {
        if (!ask("Останні 6 цифр IMEI: ", line, sizeof(line))) {
            return;
        }
        if (!checkImei(line, o.info.imei)) {
            cout << "Помилка: потрібно рівно 6 цифр.\n";
            return;
        }
    } else if (o.type == DeviceType::LAPTOP) {
        if (!ask("Серійний номер: ", line, sizeof(line))) {
            return;
        }
        if (!checkSerial(line)) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр.\n";
            return;
        }
        strcpy(o.info.serial, line);
    } else {
        if (!ask("Діагональ (дюймів): ", line, sizeof(line))) {
            return;
        }
        if (!parseInt(line, value) || value < 19 || value > 100) {
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100.\n";
            return;
        }
        o.info.inches = value;
    }

    if (!ask("Опис несправності: ", line, sizeof(line))) {
        return;
    }
    int len = strlen(line);
    if (len < 1 || len > 80) {
        cout << "Помилка: опис має містити від 1 до 80 байтів.\n";
        return;
    }
    strcpy(o.problem, line);

    if (!ask("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ", line, sizeof(line))) {
        return;
    }
    if (!parseInt(line, value) || value < 1 || value > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return;
    }
    o.priority = value;

    if (!ask("Вартість (обернений польський запис): ", line, sizeof(line))) {
        return;
    }
    if (!evalRPN(line, o.price)) {
        return;
    }

    o.id = nextId;
    nextId++;
    o.status = Status::WAITING;
    o.master[0] = '\0';

    OrderNode* node = listPushBack(list, o);
    queuePush(q, &node->data);
    actionPush(actions, ActionType::ADD, o);

    cout << "Замовлення №" << o.id << " додано: вартість " << o.price << " грн, у черзі на ремонт: " << q.size << ".\n";
}

void printBorder() {
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
}

// пункт 2
void showJournal(const OrderList& list, const PriorityQueue& q) {
    if (list.size == 0) {
        cout << "Журнал порожній.\n";
        return;
    }

    printBorder();
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n";
    printBorder();

    for (OrderNode* p = list.head; p != nullptr; p = p->next) {
        cout << p->data << "\n";
    }

    printBorder();
    cout << "Усього замовлень: " << list.size << ", у черзі на ремонт: " << q.size << "\n";
}

// пункт 3
void giveToMaster(PriorityQueue& q, Master*& current) {
    if (q.size == 0) {
        cout << "Черга на ремонт порожня.\n";
        return;
    }

    Order* o = queuePop(q);
    o->status = Status::REPAIR;
    strcpy(o->master, current->name);

    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority
         << ") передано майстру " << current->name << ".\n";
    cout << "Несправність: " << o->problem << "\n";
    cout << "У черзі залишилось: " << q.size << "\n";

    current = current->next;
}

// читає номер замовлення
bool readId(int& id) {
    char line[256];
    if (!ask("Номер замовлення: ", line, sizeof(line))) {
        return false;
    }
    if (!parseInt(line, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return false;
    }
    return true;
}

// пункт 4
void finishRepair(const OrderList& list, Master* current) {
    int id;
    if (!readId(id)) {
        return;
    }

    OrderNode* node = findById(list, id);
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

    Master* m = findMaster(current, o.master);
    o.status = Status::DONE;
    m->done++;
    m->revenue = m->revenue + o.price;

    cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name
         << ": виконано " << m->done << ", виручка " << m->revenue << " грн.\n";
}

// пункт 5
void removeOrder(OrderList& list, PriorityQueue& q, Action*& actions) {
    int id;
    if (!readId(id)) {
        return;
    }

    OrderNode* node = findById(list, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    if (node->data.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return;
    }

    actionPush(actions, ActionType::REMOVE, node->data);
    queueRemove(q, &node->data);
    listRemove(list, node);

    cout << "Замовлення №" << id << " видалено. У журналі: " << list.size
         << ", у черзі: " << q.size << ".\n";
}

// пункт 6
void undoAction(OrderList& list, PriorityQueue& q, Action*& actions) {
    if (actions == nullptr) {
        cout << "Немає дій для скасування.\n";
        return;
    }

    Action* a = actions;
    actions = a->next;
    int id = a->order.id;

    if (a->type == ActionType::ADD) {
        OrderNode* node = findById(list, id);

        if (node == nullptr) {
            cout << "Замовлення №" << id << " уже немає в журналі.\n";
        } else if (node->data.status != Status::WAITING) {
            cout << "Додавання замовлення №" << id << " скасувати неможливо: його вже передано майстру.\n";
        } else {
            queueRemove(q, &node->data);
            listRemove(list, node);
            cout << "Скасовано додавання замовлення №" << id << ": його вилучено з журналу і черги.\n";
        }
    } else {
        OrderNode* node = listPushBack(list, a->order);
        queuePush(q, &node->data);
        cout << "Скасовано видалення замовлення №" << id
             << ": його повернуто в кінець журналу і в чергу.\n";
    }

    delete a;
}

// пункт 7
void showReport(const OrderList& list, Master* current) {
    if (list.size == 0) {
        cout << "Журнал порожній.\n";
    } else {
        Order** arr = new Order*[list.size];
        Order** tmp = new Order*[list.size];

        int i = 0;
        for (OrderNode* p = list.head; p != nullptr; p = p->next) {
            arr[i] = &p->data;
            i++;
        }

        mergeSort(arr, tmp, 0, list.size);

        cout << "Замовлення за вартістю:\n";
        for (int k = 0; k < list.size; k++) {
            char price[32];
            sprintf(price, "%d.%02d", arr[k]->price.hrn, arr[k]->price.kop);
            cout << "  №" << arr[k]->id << setw(11) << right << price
                 << " грн  " << statusName(arr[k]->status) << "\n";
        }

        cout << "Різниця між найдорожчим і найдешевшим: "
             << arr[0]->price - arr[list.size - 1]->price << " грн\n";

        delete[] arr;
        delete[] tmp;
    }

    cout << "Виручка за завершеними ремонтами: " << revenue(list.head) << " грн\n";

    cout << "Майстри, починаючи з наступного в черзі:\n";
    Master* p = current;
    do {
        cout << "  " << setw(12) << left << p->name << " виконано: " << p->done
             << ", виручка: " << p->revenue << " грн\n";
        p = p->next;
    } while (p != current);
}

// пункт 8
void reverseJournal(OrderList& list) {
    if (list.size == 0) {
        cout << "Журнал порожній.\n";
        return;
    }

    listReverse(list);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head->data.id
         << ", останнім №" << list.tail->data.id << ".\n";
}

void printMenu() {
    cout << "\nПункт   Операція\n";
    cout << "1       Додати замовлення\n";
    cout << "2       Журнал замовлень\n";
    cout << "3       Видати замовлення майстру\n";
    cout << "4       Завершити ремонт\n";
    cout << "5       Видалити замовлення\n";
    cout << "6       Скасувати останню дію\n";
    cout << "7       Звіт\n";
    cout << "8       Розвернути журнал\n";
    cout << "0       Вийти\n";
}

int main() {
    Master* current = nullptr; // майстер який отримає наступне замовлення

    if (!readMasters(current)) {
        return 0;
    }

    OrderList list = {nullptr, nullptr, 0};
    PriorityQueue q = {nullptr, 0};
    Action* actions = nullptr;
    int nextId = 101;

    bool running = true;
    while (running) {
        printMenu();

        char line[256];
        if (!ask("Ваш вибір: ", line, sizeof(line))) {
            break; 
        }

        int choice;
        if (!parseInt(line, choice)) {
            cout << "Помилка: введіть номер пункту меню.\n";
            continue;
        }

        switch (choice) {
            case 1:
                addOrder(list, q, actions, nextId);
                break;
            case 2:
                showJournal(list, q);
                break;
            case 3:
                giveToMaster(q, current);
                break;
            case 4:
                finishRepair(list, current);
                break;
            case 5:
                removeOrder(list, q, actions);
                break;
            case 6:
                undoAction(list, q, actions);
                break;
            case 7:
                showReport(list, current);
                break;
            case 8:
                reverseJournal(list);
                break;
            case 0:
                running = false;
                break;
            default:
                cout << "Помилка: пункту " << choice << " немає в меню.\n";
                break;
        }
    }

    listClear(list);
    queueClear(q);
    actionClear(actions);
    mastersClear(current);

    return 0;
}
