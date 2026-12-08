/*
    Class Practice Work, Момоток Артем, ШІ-13
*/
#include <cctype>
#include <cstdio>
#include <cstring>
#include <iomanip>
#include <iostream>

using namespace std;

// Типи даних

enum class DeviceType { PHONE = 1, LAPTOP, TV }; // збігається з вибором у меню
enum class Status { WAITING, REPAIR, DONE };     // у черзі -> у майстра -> завершено
enum class ActionType { ADD, REMOVE };           // дії, які можна скасувати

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

// union, активне поле визначається за Order::type.
union DeviceInfo {
    int imei;        // телефон
    char serial[12]; // ноутбук
    int inches;      // телевізор
};

// Повний запис про одне замовлення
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

// Журнал (двозв'язний список, його можна розвернути та видалити вузол)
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

// Черга не копіює замовлення, а вказує на дані в журналі
struct QNode {
    Order *order;
    QNode *next;
};

struct PriorityQueue {
    QNode *head; // найтерміновіше замовлення
    int size;
};

struct Master {
    char name[24];
    int doneCount;
    Money revenue;
    Master *next;
};

// Стек історії
struct Action {
    ActionType type;
    Order orderCopy;
    Action *next;
};

// Стек для обчислення виразу в оберненому польському записі 
struct MoneyNode {
    Money value;
    MoneyNode *next;
};

// Оператори для Money

Money operator+(const Money &a, const Money &b) {
    long long total = (static_cast<long long>(a.hrn) * 100 + a.kop) +
                      (static_cast<long long>(b.hrn) * 100 + b.kop);
    Money res;
    res.hrn = static_cast<int>(total / 100);
    res.kop = static_cast<int>(total % 100);
    return res;
}

Money operator-(const Money &a, const Money &b) {
    long long total = (static_cast<long long>(a.hrn) * 100 + a.kop) -
                      (static_cast<long long>(b.hrn) * 100 + b.kop);
    if (total < 0) {
        total = 0;
    }
    Money res;
    res.hrn = static_cast<int>(total / 100);
    res.kop = static_cast<int>(total % 100);
    return res;
}

Money operator*(const Money &a, int k) {
    long long total = (static_cast<long long>(a.hrn) * 100 + a.kop) * k;
    Money res;
    res.hrn = static_cast<int>(total / 100);
    res.kop = static_cast<int>(total % 100);
    return res;
}

bool operator<(const Money &a, const Money &b) {
    if (a.hrn != b.hrn) {
        return a.hrn < b.hrn;
    }
    return a.kop < b.kop;
}

ostream &operator<<(ostream &os, const Money &m) {
    char buf[32];
    snprintf(buf, sizeof(buf), "%d.%02d", m.hrn, m.kop);
    os << buf;
    return os;
}

const char *deviceTypeToStr(DeviceType t) {
    switch (t) {
        case DeviceType::PHONE:  return "PHONE";
        case DeviceType::LAPTOP: return "LAPTOP";
        case DeviceType::TV:     return "TV";
    }
    return "";
}

const char *statusToStr(Status s) {
    switch (s) {
        case Status::WAITING: return "WAITING";
        case Status::REPAIR:  return "REPAIR";
        case Status::DONE:    return "DONE";
    }
    return "";
}

// Виводить замовлення одним рядком таблиці
ostream &operator<<(ostream &os, const Order &o) {
    char dateBuf[16];
    snprintf(dateBuf, sizeof(dateBuf), "%02d.%02d.%04d",
             o.date.day, o.date.month, o.date.year);

    char detailsBuf[32];
    if (o.type == DeviceType::PHONE) {
        snprintf(detailsBuf, sizeof(detailsBuf), "IMEI %06d", o.info.imei);
    } else if (o.type == DeviceType::LAPTOP) {
        snprintf(detailsBuf, sizeof(detailsBuf), "SN %s", o.info.serial);
    } else {
        snprintf(detailsBuf, sizeof(detailsBuf), "%d inch", o.info.inches);
    }

    char priceBuf[32];
    snprintf(priceBuf, sizeof(priceBuf), "%d.%02d", o.price.hrn, o.price.kop);

    os << "| " << right << setw(3) << o.id
       << " | " << left << setw(15) << o.client.name
       << " | " << left << setw(10) << o.client.phone
       << " | " << left << setw(10) << dateBuf
       << " | " << left << setw(6) << deviceTypeToStr(o.type)
       << " | " << left << setw(14) << detailsBuf
       << " | " << right << setw(2) << o.priority
       << " | " << left << setw(7) << statusToStr(o.status)
       << " | " << right << setw(9) << priceBuf
       << " |";
    return os;
}

// Функції для роботи з рядками та перевірки даних

bool isLatinLetter(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

bool isUpperLatin(char c) {
    return c >= 'A' && c <= 'Z';
}

bool isDigitChar(char c) {
    return c >= '0' && c <= '9';
}

bool readLine(char *buf, int bufSize, bool &overflow) {
    overflow = false;
    if (!cin.getline(buf, bufSize)) {
        if (cin.eof() && cin.gcount() == 0) {
            return false;
        }
        if (cin.fail() && !cin.eof()) {
            overflow = true;
            cin.clear();
            char ch;
            while (cin.get(ch) && ch != '\n') {}
        }
    }
    int len = static_cast<int>(strlen(buf));
    if (len > 0 && buf[len - 1] == '\r') {
        buf[len - 1] = '\0';
    }
    return true;
}

bool parseIntStrict(const char *s, int &out) {
    if (s[0] == '\0') {
        return false;
    }
    int i = 0;
    bool neg = false;
    if (s[0] == '-') {
        neg = true;
        i = 1;
        if (s[1] == '\0') {
            return false;
        }
    }
    long long val = 0;
    for (; s[i] != '\0'; ++i) {
        if (!isDigitChar(s[i])) {
            return false;
        }
        val = val * 10 + (s[i] - '0');
        if ((!neg && val > 2147483647LL) || (neg && val > 2147483648LL)) {
            return false;
        }
    }
    out = static_cast<int>(neg ? -val : val);
    return true;
}

bool isValidLatinWord(const char *s, int minLen, int maxLen) {
    int len = static_cast<int>(strlen(s));
    if (len < minLen || len > maxLen) {
        return false;
    }
    for (int i = 0; i < len; ++i) {
        if (!isLatinLetter(s[i])) {
            return false;
        }
    }
    return true;
}

// Телефон
bool isValidPhone(const char *s) {
    if (strlen(s) != 10 || s[0] != '0') {
        return false;
    }
    for (int i = 0; i < 10; ++i) {
        if (!isDigitChar(s[i])) {
            return false;
        }
    }
    return true;
}

bool isLeapYear(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

// Дата
bool parseDate(const char *s, Date &out) {
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.') {
        return false;
    }
    for (int i = 0; i < 10; ++i) {
        if (i == 2 || i == 5) {
            continue;
        }
        if (!isDigitChar(s[i])) {
            return false;
        }
    }
    int d = (s[0] - '0') * 10 + (s[1] - '0');
    int m = (s[3] - '0') * 10 + (s[4] - '0');
    int y = (s[6] - '0') * 1000 + (s[7] - '0') * 100 +
            (s[8] - '0') * 10 + (s[9] - '0');

    if (y < 2000 || y > 2099 || m < 1 || m > 12) {
        return false;
    }
    static const int daysInMonth[12] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };
    int maxDay = daysInMonth[m - 1];
    if (m == 2 && isLeapYear(y)) {
        maxDay = 29;
    }
    if (d < 1 || d > maxDay) {
        return false;
    }
    out.day = d;
    out.month = m;
    out.year = y;
    return true;
}

bool parseImei(const char *s, int &out) {
    if (strlen(s) != 6) {
        return false;
    }
    int val = 0;
    for (int i = 0; i < 6; ++i) {
        if (!isDigitChar(s[i])) {
            return false;
        }
        val = val * 10 + (s[i] - '0');
    }
    out = val;
    return true;
}

// Серійний номер
bool isValidSerial(const char *s) {
    int len = static_cast<int>(strlen(s));
    if (len < 1 || len > 11) {
        return false;
    }
    for (int i = 0; i < len; ++i) {
        if (!isUpperLatin(s[i]) && !isDigitChar(s[i])) {
            return false;
        }
    }
    return true;
}

// Стек для обчислення виразу в оберненому польському записі

// Додає значення на вершину стека
void pushMoney(MoneyNode *&top, const Money &val) {
    MoneyNode *node = new MoneyNode{val, top};
    top = node;
}

// Знімає значення з вершини
bool popMoney(MoneyNode *&top, Money &out) {
    if (!top) {
        return false;
    }
    MoneyNode *node = top;
    out = node->value;
    top = node->next;
    delete node;
    return true;
}

void clearMoneyStack(MoneyNode *&top) {
    while (top) {
        MoneyNode *nxt = top->next;
        delete top;
        top = nxt;
    }
}

int countMoneyStack(const MoneyNode *top) {
    int cnt = 0;
    while (top) {
        ++cnt;
        top = top->next;
    }
    return cnt;
}

// Статус розбору числа
int parseMoneyToken(const char *tok, Money &out) {
    int len = static_cast<int>(strlen(tok));
    if (len == 0) {
        return 0;
    }
    int dotPos = -1;
    for (int i = 0; i < len; ++i) {
        if (tok[i] == '.') {
            if (dotPos != -1) {
                return 0;
            }
            dotPos = i;
        } else if (!isDigitChar(tok[i])) {
            return 0;
        }
    }

    int intLen = (dotPos == -1) ? len : dotPos;
    int fracLen = (dotPos == -1) ? 0 : (len - dotPos - 1);

    if (intLen < 1 || intLen > 6) {
        return 0;
    }
    if (dotPos != -1 && (fracLen < 1 || fracLen > 2)) {
        return 0;
    }

    int hrn = 0;
    for (int i = 0; i < intLen; ++i) {
        hrn = hrn * 10 + (tok[i] - '0');
    }
    int kop = 0;
    if (fracLen == 1) {
        kop = (tok[dotPos + 1] - '0') * 10;
    } else if (fracLen == 2) {
        kop = (tok[dotPos + 1] - '0') * 10 + (tok[dotPos + 2] - '0');
    }

    const Money maxMoney = {100000, 0};
    Money val = {hrn, kop};
    if (maxMoney < val) {
        return 2;
    }
    out = val;
    return 1;
}

// Обчислює вираз у оберненому польському записі
bool evalRPN(const char *expr, Money &res) {
    const Money maxMoney = {100000, 0};
    MoneyNode *stackTop = nullptr;
    bool hasTokens = false;

    int i = 0;
    while (expr[i] != '\0') {
        while (expr[i] != '\0' && isspace(static_cast<unsigned char>(expr[i]))) {
            ++i;
        }
        if (expr[i] == '\0') {
            break;
        }
        hasTokens = true;

        char tok[64];
        int tLen = 0;
        bool tokTooLong = false;
        while (expr[i] != '\0' && !isspace(static_cast<unsigned char>(expr[i]))) {
            if (tLen < 63) {
                tok[tLen++] = expr[i];
            } else {
                tokTooLong = true;
            }
            ++i;
        }
        tok[tLen] = '\0';

        if (!tokTooLong && tLen == 1 && (tok[0] == '+' || tok[0] == '-' || tok[0] == '*')) {
            Money b, a;
            if (!popMoney(stackTop, b) || !popMoney(stackTop, a)) {
                cout << "Помилка у виразі: для операції «" << tok[0]
                     << "» бракує чисел.\n";
                clearMoneyStack(stackTop);
                return false;
            }
            Money c = {0, 0};
            if (tok[0] == '+') {
                c = a + b;
                if (maxMoney < c) {
                    cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                    clearMoneyStack(stackTop);
                    return false;
                }
            } else if (tok[0] == '-') {
                if (a < b) {
                    cout << "Помилка у виразі: проміжний результат від'ємний.\n";
                    clearMoneyStack(stackTop);
                    return false;
                }
                c = a - b;
            } else { 
                if (b.kop != 0 || b.hrn < 1 || b.hrn > 100) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                    clearMoneyStack(stackTop);
                    return false;
                }
                c = a * b.hrn;
                if (maxMoney < c) {
                    cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                    clearMoneyStack(stackTop);
                    return false;
                }
            }
            pushMoney(stackTop, c);
        } else {
            Money num = {0, 0};
            int st = tokTooLong ? 0 : parseMoneyToken(tok, num);
            if (st == 0) {
                cout << "Помилка у виразі: «" << tok
                     << "» не є числом або операцією.\n";
                clearMoneyStack(stackTop);
                return false;
            }
            if (st == 2) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                clearMoneyStack(stackTop);
                return false;
            }
            pushMoney(stackTop, num);
        }
    }

    if (!hasTokens) {
        cout << "Помилка у виразі: порожній вираз.\n";
        return false;
    }

    int rem = countMoneyStack(stackTop);
    if (rem != 1) {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << rem
             << ", а має бути одне.\n";
        clearMoneyStack(stackTop);
        return false;
    }

    Money finalVal = {0, 0};
    popMoney(stackTop, finalVal);
    if (finalVal.hrn == 0 && finalVal.kop == 0) {
        cout << "Помилка у виразі: вартість не може дорівнювати 0.00 грн.\n";
        return false;
    }

    res = finalVal;
    return true;
}

// Журнал (двозв'язний список)

void initOrderList(OrderList &list) {
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

// Додає замовлення в кінець
OrderNode *appendOrder(OrderList &list, const Order &order) {
    OrderNode *node = new OrderNode{order, list.tail, nullptr};
    if (list.tail) {
        list.tail->next = node;
    } else {
        list.head = node;
    }
    list.tail = node;
    ++list.size;
    return node;
}

// Лінійний пошук за номером
OrderNode *findById(const OrderList &list, int id) {
    OrderNode *curr = list.head;
    while (curr) {
        if (curr->data.id == id) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

// З'єднує сусідів між собою та звільняє вузол.
void removeOrderNode(OrderList &list, OrderNode *node) {
    if (!node) {
        return;
    }
    if (node->prev) {
        node->prev->next = node->next;
    } else {
        list.head = node->next;
    }
    if (node->next) {
        node->next->prev = node->prev;
    } else {
        list.tail = node->prev;
    }
    delete node;
    --list.size;
}

// Розвертає список на місці
void reverseOrderList(OrderList &list) {
    OrderNode *curr = list.head;
    while (curr) {
        OrderNode *nxt = curr->next;
        curr->next = curr->prev;
        curr->prev = nxt;
        curr = nxt;
    }
    OrderNode *tmp = list.head;
    list.head = list.tail;
    list.tail = tmp;
}

void clearOrderList(OrderList &list) {
    OrderNode *curr = list.head;
    while (curr) {
        OrderNode *nxt = curr->next;
        delete curr;
        curr = nxt;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

// Пріоритетна черга (однозв'язний список)

void initQueue(PriorityQueue &q) {
    q.head = nullptr;
    q.size = 0;
}

void enqueueOrder(PriorityQueue &q, Order *order) {
    QNode *node = new QNode{order, nullptr};
    if (!q.head || order->priority > q.head->order->priority) {
        node->next = q.head;
        q.head = node;
    } else {
        QNode *curr = q.head;
        while (curr->next && curr->next->order->priority >= order->priority) {
            curr = curr->next;
        }
        node->next = curr->next;
        curr->next = node;
    }
    ++q.size;
}

// Забирає найпріоритетніше замовлення
Order *dequeueOrder(PriorityQueue &q) {
    if (!q.head) {
        return nullptr;
    }
    QNode *node = q.head;
    Order *ord = node->order;
    q.head = node->next;
    delete node;
    --q.size;
    return ord;
}

// Прибирає конкретне замовлення
void removeFromQueue(PriorityQueue &q, const Order *order) {
    QNode *curr = q.head;
    QNode *prev = nullptr;
    while (curr) {
        if (curr->order == order) {
            if (prev) {
                prev->next = curr->next;
            } else {
                q.head = curr->next;
            }
            delete curr;
            --q.size;
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

void clearQueue(PriorityQueue &q) {
    QNode *curr = q.head;
    while (curr) {
        QNode *nxt = curr->next;
        delete curr;
        curr = nxt;
    }
    q.head = nullptr;
    q.size = 0;
}

// Список майстрів (кільце)

Master *createMasterRing(char names[][24], int n) {
    Master *head = nullptr;
    Master *tail = nullptr;
    for (int i = 0; i < n; ++i) {
        Master *m = new Master;
        strcpy(m->name, names[i]);
        m->doneCount = 0;
        m->revenue = {0, 0};
        m->next = nullptr;
        if (!head) {
            head = tail = m;
        } else {
            tail->next = m;
            tail = m;
        }
    }
    if (tail) {
        tail->next = head;
    }
    return head;
}

Master *findMasterByName(Master *current, const char *name) {
    if (!current) {
        return nullptr;
    }
    Master *m = current;
    do {
        if (strcmp(m->name, name) == 0) {
            return m;
        }
        m = m->next;
    } while (m != current);
    return nullptr;
}

void clearMasters(Master *&current) {
    if (!current) {
        return;
    }
    Master *p = current->next;
    while (p != current) {
        Master *nxt = p->next;
        delete p;
        p = nxt;
    }
    delete current;
    current = nullptr;
}

// Стек історії дій

void pushAction(Action *&top, ActionType type, const Order &order) {
    Action *node = new Action{type, order, top};
    top = node;
}

bool popAction(Action *&top, Action &out) {
    if (!top) {
        return false;
    }
    Action *node = top;
    out.type = node->type;
    out.orderCopy = node->orderCopy;
    out.next = nullptr;
    top = node->next;
    delete node;
    return true;
}

void clearActions(Action *&top) {
    while (top) {
        Action *nxt = top->next;
        delete top;
        top = nxt;
    }
}

// Рекурсія та сортування

// Рекурсивно сумує ціни завершених замовлень
Money revenue(const OrderNode *p) {
    if (!p) {
        return {0, 0};
    }
    Money rest = revenue(p->next);
    if (p->data.status == Status::DONE) {
        return p->data.price + rest;
    }
    return rest;
}

// Порядок сортування: дорожчі першими
bool orderComesBefore(const Order *a, const Order *b) {
    if (b->price < a->price) {
        return true;
    }
    if (a->price < b->price) {
        return false;
    }
    return a->id < b->id;
}

// Сортування вставками масиву вказівників
void sortOrders(Order **arr, int n) {
    for (int i = 1; i < n; ++i) {
        Order *key = arr[i];
        int j = i - 1;
        while (j >= 0 && orderComesBefore(key, arr[j])) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

// Зчитування даних про майстрів та створення кільця

// Читає кількість та імена майстрів, перевіряє їх і створює кільце.
bool inputMasters(Master *&currentMaster) {
    char buf[256];
    bool overflow = false;

    cout << "Кількість майстрів (від 1 до 5): ";
    if (!readLine(buf, sizeof(buf), overflow) || overflow) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5.\n";
        return false;
    }
    int n = 0;
    if (!parseIntStrict(buf, n) || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5.\n";
        return false;
    }

    cout << "Імена майстрів через пробіл: ";
    if (!readLine(buf, sizeof(buf), overflow) || overflow) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів.\n";
        return false;
    }

    char names[5][24];
    int count = 0;
    int i = 0;
    while (buf[i] != '\0') {
        while (buf[i] != '\0' && isspace(static_cast<unsigned char>(buf[i]))) {
            ++i;
        }
        if (buf[i] == '\0') {
            break;
        }
        char word[64];
        int wLen = 0;
        bool tooLong = false;
        while (buf[i] != '\0' && !isspace(static_cast<unsigned char>(buf[i]))) {
            if (wLen < 63) {
                word[wLen++] = buf[i];
            } else {
                tooLong = true;
            }
            ++i;
        }
        word[wLen] = '\0';

        if (tooLong || count >= n || !isValidLatinWord(word, 1, 23)) {
            cout << "Помилка: кількість імен має дорівнювати " << n
                 << ", кожне ім'я з латинських літер, до 23 символів.\n";
            return false;
        }
        strcpy(names[count], word);
        ++count;
    }

    if (count != n) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів.\n";
        return false;
    }

    // Перевірка на однакові імена
    for (int a = 0; a < n; ++a) {
        for (int b = a + 1; b < n; ++b) {
            if (strcmp(names[a], names[b]) == 0) {
                cout << "Помилка: імена майстрів не повинні повторюватися.\n";
                return false;
            }
        }
    }

    currentMaster = createMasterRing(names, n);
    return true;
}

// Пункти меню

void printMenu() {
    cout << "\n--- Меню ---\n"
         << "1. Додати замовлення\n"
         << "2. Журнал замовлень\n"
         << "3. Видати замовлення майстру\n"
         << "4. Завершити ремонт\n"
         << "5. Видалити замовлення\n"
         << "6. Скасувати останню дію\n"
         << "7. Звіт\n"
         << "8. Розвернути журнал\n"
         << "0. Вийти\n"
         << "Ваш вибір: ";
}

// Покроково збирає дані
void menuAddOrder(OrderList &list, PriorityQueue &queue, Action *&actions, int &nextId) {
    char buf[256];
    bool overflow = false;
    Order ord;
    memset(&ord, 0, sizeof(ord)); 

    cout << "Ім'я клієнта: ";
    if (!readLine(buf, sizeof(buf), overflow) || overflow || !isValidLatinWord(buf, 1, 15)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return;
    }
    strcpy(ord.client.name, buf);

    cout << "Телефон (10 цифр): ";
    if (!readLine(buf, sizeof(buf), overflow) || overflow || !isValidPhone(buf)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return;
    }
    strcpy(ord.client.phone, buf);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if (!readLine(buf, sizeof(buf), overflow) || overflow || !parseDate(buf, ord.date)) {
        cout << "Помилка: некоректна дата.\n";
        return;
    }

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    int typeInt = 0;
    if (!readLine(buf, sizeof(buf), overflow) || overflow ||
        !parseIntStrict(buf, typeInt) || typeInt < 1 || typeInt > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";
        return;
    }
    ord.type = static_cast<DeviceType>(typeInt);

    if (ord.type == DeviceType::PHONE) {
        cout << "Останні 6 цифр IMEI: ";
        if (!readLine(buf, sizeof(buf), overflow) || overflow || !parseImei(buf, ord.info.imei)) {
            cout << "Помилка: потрібно рівно 6 цифр.\n";
            return;
        }
    } else if (ord.type == DeviceType::LAPTOP) {
        cout << "Серійний номер: ";
        if (!readLine(buf, sizeof(buf), overflow) || overflow || !isValidSerial(buf)) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр.\n";
            return;
        }
        strcpy(ord.info.serial, buf);
    } else {
        cout << "Діагональ (19-100 дюймів): ";
        int inches = 0;
        if (!readLine(buf, sizeof(buf), overflow) || overflow ||
            !parseIntStrict(buf, inches) || inches < 19 || inches > 100) {
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100.\n";
            return;
        }
        ord.info.inches = inches;
    }

    cout << "Опис несправності: ";
    if (!readLine(buf, sizeof(buf), overflow) || overflow) {
        cout << "Помилка: опис несправності має містити від 1 до 80 байтів.\n";
        return;
    }
    int probLen = static_cast<int>(strlen(buf));
    if (probLen < 1 || probLen > 80) {
        cout << "Помилка: опис несправності має містити від 1 до 80 байтів.\n";
        return;
    }
    strcpy(ord.problem, buf);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    int prio = 0;
    if (!readLine(buf, sizeof(buf), overflow) || overflow ||
        !parseIntStrict(buf, prio) || prio < 1 || prio > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return;
    }
    ord.priority = prio;

    cout << "Вартість (обернений польський запис): ";
    if (!readLine(buf, sizeof(buf), overflow) || overflow) {
        cout << "Помилка у виразі: рядок занадто довгий.\n";
        return;
    }
    if (!evalRPN(buf, ord.price)) {
        return;
    }

    ord.id = nextId++;
    ord.status = Status::WAITING;
    ord.masterName[0] = '\0';

    OrderNode *node = appendOrder(list, ord);
    enqueueOrder(queue, &(node->data));
    pushAction(actions, ActionType::ADD, node->data);

    cout << "Замовлення №" << ord.id << " додано: вартість " << ord.price
         << " грн, у черзі на ремонт: " << queue.size << ".\n";
}

void menuShowJournal(const OrderList &list, const PriorityQueue &queue) {
    if (list.size == 0) {
        cout << "Журнал порожній.\n";
        return;
    }
    const char *sep =
        "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << sep << "\n"
         << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n"
         << sep << "\n";
    for (const OrderNode *curr = list.head; curr != nullptr; curr = curr->next) {
        cout << curr->data << "\n"; 
    }
    cout << sep << "\n"
         << "Усього замовлень: " << list.size
         << ", у черзі на ремонт: " << queue.size << "\n";
}

// Передає перше замовлення черги поточному майстру 
void menuAssignOrder(PriorityQueue &queue, Master *&currentMaster) {
    Order *ord = dequeueOrder(queue);
    if (!ord) {
        cout << "Черга на ремонт порожня.\n";
        return;
    }
    ord->status = Status::REPAIR;
    strcpy(ord->masterName, currentMaster->name);

    cout << "Замовлення №" << ord->id << " (пріоритет " << ord->priority
         << ") передано майстру " << currentMaster->name << ".\n"
         << "Несправність: " << ord->problem << "\n"
         << "У черзі залишилось: " << queue.size << "\n";

    currentMaster = currentMaster->next;
}

void menuCompleteRepair(OrderList &list, Master *currentMaster) {
    char buf[64];
    bool overflow = false;
    cout << "Номер замовлення: ";
    int id = 0;
    if (!readLine(buf, sizeof(buf), overflow) || overflow || !parseIntStrict(buf, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return;
    }

    OrderNode *node = findById(list, id);
    if (!node) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    if (node->data.status == Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру.\n";
        return;
    }
    if (node->data.status == Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено.\n";
        return;
    }

    node->data.status = Status::DONE;
    Master *m = findMasterByName(currentMaster, node->data.masterName);
    if (m) {
        ++m->doneCount;
        m->revenue = m->revenue + node->data.price;
        cout << "Ремонт замовлення №" << id << " завершено. Майстер "
             << m->name << ": виконано " << m->doneCount
             << ", виручка " << m->revenue << " грн.\n";
    }
}

void menuDeleteOrder(OrderList &list, PriorityQueue &queue, Action *&actions) {
    char buf[64];
    bool overflow = false;
    cout << "Номер замовлення: ";
    int id = 0;
    if (!readLine(buf, sizeof(buf), overflow) || overflow || !parseIntStrict(buf, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return;
    }

    OrderNode *node = findById(list, id);
    if (!node) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    if (node->data.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return;
    }

    pushAction(actions, ActionType::REMOVE, node->data);
    removeFromQueue(queue, &(node->data));
    removeOrderNode(list, node);

    cout << "Замовлення №" << id << " видалено. У журналі: " << list.size
         << ", у черзі: " << queue.size << ".\n";
}


void menuUndo(OrderList &list, PriorityQueue &queue, Action *&actions) {
    Action act;
    if (!popAction(actions, act)) {
        cout << "Немає дій для скасування.\n";
        return;
    }

    if (act.type == ActionType::ADD) {
        OrderNode *node = findById(list, act.orderCopy.id);
        if (node && node->data.status == Status::WAITING) {
            removeFromQueue(queue, &(node->data));
            removeOrderNode(list, node);
            cout << "Скасовано додавання замовлення №" << act.orderCopy.id
                 << ": його видалено з журналу і черги.\n";
        } else {
            cout << "Додавання замовлення №" << act.orderCopy.id
                 << " скасувати неможливо: його вже передано майстру.\n";
        }
    } else {
        OrderNode *node = appendOrder(list, act.orderCopy);
        enqueueOrder(queue, &(node->data));
        cout << "Скасовано видалення замовлення №" << act.orderCopy.id
             << ": його повернуто в кінець журналу і в чергу.\n";
    }
}

void printMastersReport(Master *currentMaster) {
    if (!currentMaster) {
        return;
    }
    cout << "Майстри, починаючи з наступного в черзі:\n";
    Master *m = currentMaster;
    do {
        cout << "  " << left << setw(12) << m->name
             << " виконано: " << m->doneCount
             << ", виручка: " << m->revenue << " грн\n";
        m = m->next;
    } while (m != currentMaster);
}

// Звіт: замовлення за ціною, різниця крайніх цін, виручка та статистика майстрів
void menuReport(const OrderList &list, Master *currentMaster) {
    if (list.size == 0) {
        cout << "Журнал порожній.\n";
        printMastersReport(currentMaster);
        return;
    }

    // Динамічний масив вказівників для сортування без копіювання замовлень
    Order **arr = new Order *[list.size];
    int idx = 0;
    for (OrderNode *curr = list.head; curr != nullptr; curr = curr->next) {
        arr[idx++] = &(curr->data);
    }

    sortOrders(arr, list.size);

    cout << "Замовлення за вартістю:\n";
    for (int i = 0; i < list.size; ++i) {
        char priceBuf[32];
        snprintf(priceBuf, sizeof(priceBuf), "%d.%02d",
                 arr[i]->price.hrn, arr[i]->price.kop);
        cout << "  №" << arr[i]->id << "  "
             << right << setw(9) << priceBuf
             << " грн  " << statusToStr(arr[i]->status) << "\n";
    }

    // Після сортування перший елемент найдорожчий, останній найдешевший
    Money diff = arr[0]->price - arr[list.size - 1]->price;
    delete[] arr;

    Money totalRev = revenue(list.head);
    cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн\n"
         << "Виручка за завершеними ремонтами: " << totalRev << " грн\n";

    printMastersReport(currentMaster);
}

void menuReverseJournal(OrderList &list) {
    if (list.size == 0) {
        cout << "Журнал порожній.\n";
        return;
    }
    reverseOrderList(list);
    cout << "Журнал розвернуто: тепер першим іде замовлення №"
         << list.head->data.id << ", останнім №"
         << list.tail->data.id << ".\n";
}

// Основна функція
int main() {

    Master *currentMaster = nullptr;
    if (!inputMasters(currentMaster)) {
        return 0;
    }

    OrderList journal;
    initOrderList(journal);

    PriorityQueue queue;
    initQueue(queue);

    Action *actionStack = nullptr;
    int nextId = 101;

    char choiceBuf[64];
    bool overflow = false;

    // Головний цикл меню
    while (true) {
        printMenu();
        if (!readLine(choiceBuf, sizeof(choiceBuf), overflow)) {
            break;
        }
        int choice = -1;
        if (overflow || !parseIntStrict(choiceBuf, choice)) {
            cout << "Помилка: введіть номер пункту меню.\n";
            continue;
        }

        if (choice == 0) {
            break;
        } else if (choice == 1) {
            menuAddOrder(journal, queue, actionStack, nextId);
        } else if (choice == 2) {
            menuShowJournal(journal, queue);
        } else if (choice == 3) {
            menuAssignOrder(queue, currentMaster);
        } else if (choice == 4) {
            menuCompleteRepair(journal, currentMaster);
        } else if (choice == 5) {
            menuDeleteOrder(journal, queue, actionStack);
        } else if (choice == 6) {
            menuUndo(journal, queue, actionStack);
        } else if (choice == 7) {
            menuReport(journal, currentMaster);
        } else if (choice == 8) {
            menuReverseJournal(journal);
        } else {
            cout << "Помилка: пункту " << choice << " немає в меню.\n";
        }
    }

    // Звільняємо всю динамічну пам'ять
    clearActions(actionStack);
    clearQueue(queue);
    clearOrderList(journal);
    clearMasters(currentMaster);
    return 0;
}