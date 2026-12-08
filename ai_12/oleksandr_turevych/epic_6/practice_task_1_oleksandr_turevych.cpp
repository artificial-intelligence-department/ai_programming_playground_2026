/*
 * Епік 6 - Практичне заняття
 * Сервісний центр: черга ремонтів.
 * Структури, вкладені структури, enum class, union, перевантаження операторів,
 * двозв'язний список, пріоритетна черга, кільцевий список, стек, RPN, рекурсія.
 *
 * Автор: Туревич Олександр
 * Група: ШІ-12
 */

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

enum class DeviceType {
    PHONE = 1,
    LAPTOP = 2,
    TV = 3
};

enum class Status {
    WAITING,
    REPAIR,
    DONE
};

enum class ActionType {
    ADD,
    DELETE
};

struct Money {
    int hrn;
    int kop;
};

Money operator+(const Money& a, const Money& b) {
    int totalKop = a.kop + b.kop;
    Money res;
    res.hrn = a.hrn + b.hrn + totalKop / 100;
    res.kop = totalKop % 100;
    return res;
}

Money operator-(const Money& a, const Money& b) {
    int totalA = a.hrn * 100 + a.kop;
    int totalB = b.hrn * 100 + b.kop;
    int diff = totalA - totalB;
    Money res;
    res.hrn = diff / 100;
    res.kop = diff % 100;
    return res;
}

Money operator*(const Money& a, int k) {
    long long total = (long long)a.hrn * 100 + a.kop;
    total = total * k;
    Money res;
    res.hrn = (int)(total / 100);
    res.kop = (int)(total % 100);
    return res;
}

bool operator<(const Money& a, const Money& b) {
    if (a.hrn != b.hrn) {
        return a.hrn < b.hrn;
    }
    return a.kop < b.kop;
}

ostream& operator<<(ostream& os, const Money& m) {
    os << m.hrn << ".";
    if (m.kop < 10) {
        os << "0";
    }
    os << m.kop;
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

const char* deviceTypeToStr(DeviceType t) {
    if (t == DeviceType::PHONE) {
        return "PHONE";
    }
    if (t == DeviceType::LAPTOP) {
        return "LAPTOP";
    }
    return "TV";
}

const char* statusToStr(Status s) {
    if (s == Status::WAITING) {
        return "WAITING";
    }
    if (s == Status::REPAIR) {
        return "REPAIR";
    }
    return "DONE";
}

ostream& operator<<(ostream& os, const Order& o) {
    char dateBuf[16];
    snprintf(dateBuf, sizeof(dateBuf), "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);

    char detailsBuf[20];
    if (o.type == DeviceType::PHONE) {
        snprintf(detailsBuf, sizeof(detailsBuf), "IMEI %06d", o.info.imei);
    } else if (o.type == DeviceType::LAPTOP) {
        snprintf(detailsBuf, sizeof(detailsBuf), "SN %s", o.info.serial);
    } else {
        snprintf(detailsBuf, sizeof(detailsBuf), "%d inch", o.info.inches);
    }

    char priceBuf[16];
    snprintf(priceBuf, sizeof(priceBuf), "%d.%02d", o.price.hrn, o.price.kop);

    os << "| " << right << setw(3) << o.id
       << " | " << left << setw(15) << o.client.name
       << " | " << left << setw(10) << o.client.phone
       << " | " << left << setw(10) << dateBuf
       << " | " << left << setw(6) << deviceTypeToStr(o.type)
       << " | " << left << setw(14) << detailsBuf
       << " | " << right << setw(2) << o.priority
       << " | " << left << setw(7) << statusToStr(o.status)
       << " | " << right << setw(9) << priceBuf << " |";
    return os;
}

// Двозв'язний список (журнал замовлень)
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

// Пріоритетна черга
struct QNode {
    Order* order;
    QNode* next;
};

struct PriorityQueue {
    QNode* head;
    int size;
};

// Кільцевий список майстрів
struct Master {
    char name[24];
    int completed;
    Money revenue;
    Master* next;
};

// Стек дій для скасування
struct Action {
    ActionType type;
    Order orderCopy;
    Action* next;
};

// Стек чисел для обчислення RPN
struct RpnNode {
    Money val;
    bool isInt;
    RpnNode* next;
};

// Безпечне зчитування рядка
bool readLine(char* buf, int bufSize, bool& tooLong) {
    tooLong = false;
    if (!cin.getline(buf, bufSize)) {
        if (cin.eof()) {
            return false;
        }
        cin.clear();
        char ch;
        while (cin.get(ch) && ch != '\n') {
        }
        tooLong = true;
        return true;
    }
    int len = (int)strlen(buf);
    if (len > 0 && buf[len - 1] == '\r') {
        buf[len - 1] = '\0';
    }
    return true;
}

// Допоміжні функції перевірки символів та парсингу
bool isLatinLetter(char c) {
    if (c >= 'A' && c <= 'Z') {
        return true;
    }
    if (c >= 'a' && c <= 'z') {
        return true;
    }
    return false;
}

bool isAsciiDigit(char c) {
    return c >= '0' && c <= '9';
}

bool parseStrictInt(const char* s, int& outVal) {
    int i = 0;
    while (s[i] == ' ' || s[i] == '\t') {
        i++;
    }
    if (s[i] == '\0') {
        return false;
    }

    int sign = 1;
    if (s[i] == '-') {
        sign = -1;
        i++;
    } else if (s[i] == '+') {
        i++;
    }

    if (!isAsciiDigit(s[i])) {
        return false;
    }

    long long val = 0;
    while (isAsciiDigit(s[i])) {
        val = val * 10 + (s[i] - '0');
        if (val > 1000000000LL) {
            return false;
        }
        i++;
    }

    while (s[i] == ' ' || s[i] == '\t') {
        i++;
    }
    if (s[i] != '\0') {
        return false;
    }

    outVal = (int)(val * sign);
    return true;
}

bool isValidClientName(const char* s) {
    int len = (int)strlen(s);
    if (len < 1 || len > 15) {
        return false;
    }
    for (int i = 0; i < len; i++) {
        if (!isLatinLetter(s[i])) {
            return false;
        }
    }
    return true;
}

bool isValidPhone(const char* s) {
    int len = (int)strlen(s);
    if (len != 10) {
        return false;
    }
    if (s[0] != '0') {
        return false;
    }
    for (int i = 0; i < 10; i++) {
        if (!isAsciiDigit(s[i])) {
            return false;
        }
    }
    return true;
}

bool isLeapYear(int year) {
    if (year % 400 == 0) {
        return true;
    }
    if (year % 100 == 0) {
        return false;
    }
    return year % 4 == 0;
}

bool parseAndValidateDate(const char* s, Date& d) {
    if (strlen(s) != 10) {
        return false;
    }
    if (s[2] != '.' || s[5] != '.') {
        return false;
    }
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) {
            continue;
        }
        if (!isAsciiDigit(s[i])) {
            return false;
        }
    }

    int day = (s[0] - '0') * 10 + (s[1] - '0');
    int month = (s[3] - '0') * 10 + (s[4] - '0');
    int year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');

    if (year < 2000 || year > 2099) {
        return false;
    }
    if (month < 1 || month > 12) {
        return false;
    }

    int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (isLeapYear(year)) {
        daysInMonth[1] = 29;
    }

    if (day < 1 || day > daysInMonth[month - 1]) {
        return false;
    }

    d.day = day;
    d.month = month;
    d.year = year;
    return true;
}

// Операції зі стеком RPN
void rpnPush(RpnNode*& top, const Money& val, bool isInt) {
    RpnNode* node = new RpnNode;
    node->val = val;
    node->isInt = isInt;
    node->next = top;
    top = node;
}

bool rpnPop(RpnNode*& top, Money& val, bool& isInt) {
    if (top == nullptr) {
        return false;
    }
    RpnNode* tmp = top;
    val = tmp->val;
    isInt = tmp->isInt;
    top = tmp->next;
    delete tmp;
    return true;
}

void rpnClear(RpnNode*& top) {
    while (top != nullptr) {
        RpnNode* tmp = top;
        top = top->next;
        delete tmp;
    }
}

int rpnSize(const RpnNode* top) {
    int count = 0;
    const RpnNode* cur = top;
    while (cur != nullptr) {
        count++;
        cur = cur->next;
    }
    return count;
}

bool parseMoneyToken(const char* tok, Money& outMoney, bool& outIsInt) {
    int len = (int)strlen(tok);
    if (len == 0) {
        return false;
    }

    int dotPos = -1;
    for (int i = 0; i < len; i++) {
        if (tok[i] == '.') {
            if (dotPos != -1) {
                return false;
            }
            dotPos = i;
        } else if (!isAsciiDigit(tok[i])) {
            return false;
        }
    }

    int intLen = len;
    int fracLen = 0;
    if (dotPos != -1) {
        intLen = dotPos;
        fracLen = len - dotPos - 1;
        if (fracLen < 1 || fracLen > 2) {
            return false;
        }
    }

    if (intLen < 1 || intLen > 6) {
        return false;
    }

    int hrn = 0;
    for (int i = 0; i < intLen; i++) {
        hrn = hrn * 10 + (tok[i] - '0');
    }

    int kop = 0;
    if (dotPos != -1) {
        if (fracLen == 1) {
            kop = (tok[dotPos + 1] - '0') * 10;
        } else {
            kop = (tok[dotPos + 1] - '0') * 10 + (tok[dotPos + 2] - '0');
        }
        outIsInt = false;
    } else {
        outIsInt = true;
    }

    outMoney.hrn = hrn;
    outMoney.kop = kop;
    return true;
}

// Обчислення вартості в оберненому польському записі
bool evalRPN(const char* expr, Money& res) {
    RpnNode* stackTop = nullptr;
    Money maxLimit = {100000, 0};

    int i = 0;
    bool hasAnyToken = false;

    while (expr[i] != '\0') {
        while (expr[i] == ' ' || expr[i] == '\t') {
            i++;
        }
        if (expr[i] == '\0') {
            break;
        }

        hasAnyToken = true;
        char tok[64];
        int tLen = 0;
        while (expr[i] != '\0' && expr[i] != ' ' && expr[i] != '\t') {
            if (tLen < 63) {
                tok[tLen] = expr[i];
                tLen++;
            }
            i++;
        }
        tok[tLen] = '\0';

        if (strcmp(tok, "+") == 0 || strcmp(tok, "-") == 0 || strcmp(tok, "*") == 0) {
            Money bVal, aVal;
            bool bInt, aInt;
            if (!rpnPop(stackTop, bVal, bInt) || !rpnPop(stackTop, aVal, aInt)) {
                cout << "Помилка у виразі: для операції «" << tok << "» бракує чисел." << endl;
                rpnClear(stackTop);
                return false;
            }

            Money curRes;
            bool curInt = false;

            if (tok[0] == '+') {
                curRes = aVal + bVal;
                if (maxLimit < curRes) {
                    cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                    rpnClear(stackTop);
                    return false;
                }
                if (aInt && bInt) {
                    curInt = true;
                }
            } else if (tok[0] == '-') {
                if (aVal < bVal) {
                    cout << "Помилка у виразі: проміжний результат від'ємний." << endl;
                    rpnClear(stackTop);
                    return false;
                }
                curRes = aVal - bVal;
                if (aInt && bInt) {
                    curInt = true;
                }
            } else {
                if (!bInt || bVal.kop != 0 || bVal.hrn < 1 || bVal.hrn > 100) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100." << endl;
                    rpnClear(stackTop);
                    return false;
                }
                curRes = aVal * bVal.hrn;
                if (maxLimit < curRes) {
                    cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                    rpnClear(stackTop);
                    return false;
                }
                if (aInt) {
                    curInt = true;
                }
            }

            rpnPush(stackTop, curRes, curInt);
        } else {
            Money numVal;
            bool numInt = false;
            if (!parseMoneyToken(tok, numVal, numInt)) {
                cout << "Помилка у виразі: «" << tok << "» не є числом або операцією." << endl;
                rpnClear(stackTop);
                return false;
            }
            if (maxLimit < numVal) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                rpnClear(stackTop);
                return false;
            }
            rpnPush(stackTop, numVal, numInt);
        }
    }

    if (!hasAnyToken) {
        cout << "Помилка у виразі: порожній вираз." << endl;
        rpnClear(stackTop);
        return false;
    }

    int rem = rpnSize(stackTop);
    if (rem != 1) {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << rem << ", а має бути одне." << endl;
        rpnClear(stackTop);
        return false;
    }

    bool dummyInt;
    rpnPop(stackTop, res, dummyInt);

    if (res.hrn == 0 && res.kop == 0) {
        cout << "Помилка у виразі: вартість не може дорівнювати 0.00 грн." << endl;
        return false;
    }

    return true;
}

// Операції з двозв'язним списком журналу
void initOrderList(OrderList& list) {
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

OrderNode* pushBackOrder(OrderList& list, const Order& o) {
    OrderNode* node = new OrderNode;
    node->data = o;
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
    OrderNode* cur = list.head;
    while (cur != nullptr) {
        if (cur->data.id == id) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

void removeNodeFromList(OrderList& list, OrderNode* node) {
    if (node == nullptr) {
        return;
    }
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

void clearOrderList(OrderList& list) {
    OrderNode* cur = list.head;
    while (cur != nullptr) {
        OrderNode* nextNode = cur->next;
        delete cur;
        cur = nextNode;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

// Операції з пріоритетною чергою
void initQueue(PriorityQueue& q) {
    q.head = nullptr;
    q.size = 0;
}

void enqueuePriority(PriorityQueue& q, Order* ord) {
    QNode* node = new QNode;
    node->order = ord;
    node->next = nullptr;

    if (q.head == nullptr || q.head->order->priority < ord->priority) {
        node->next = q.head;
        q.head = node;
    } else {
        QNode* cur = q.head;
        while (cur->next != nullptr && cur->next->order->priority >= ord->priority) {
            cur = cur->next;
        }
        node->next = cur->next;
        cur->next = node;
    }
    q.size++;
}

Order* dequeuePriority(PriorityQueue& q) {
    if (q.head == nullptr) {
        return nullptr;
    }
    QNode* tmp = q.head;
    Order* ord = tmp->order;
    q.head = tmp->next;
    delete tmp;
    q.size--;
    return ord;
}

void removeFromQueue(PriorityQueue& q, Order* ord) {
    QNode* cur = q.head;
    QNode* prev = nullptr;
    while (cur != nullptr) {
        if (cur->order == ord) {
            if (prev != nullptr) {
                prev->next = cur->next;
            } else {
                q.head = cur->next;
            }
            delete cur;
            q.size--;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

void clearQueue(PriorityQueue& q) {
    while (q.head != nullptr) {
        QNode* tmp = q.head;
        q.head = q.head->next;
        delete tmp;
    }
    q.size = 0;
}

// Операції зі стеком дій
void pushAction(Action*& top, ActionType type, const Order& ord) {
    Action* act = new Action;
    act->type = type;
    act->orderCopy = ord;
    act->next = top;
    top = act;
}

bool popAction(Action*& top, ActionType& type, Order& ord) {
    if (top == nullptr) {
        return false;
    }
    Action* tmp = top;
    type = tmp->type;
    ord = tmp->orderCopy;
    top = tmp->next;
    delete tmp;
    return true;
}

void clearActions(Action*& top) {
    while (top != nullptr) {
        Action* tmp = top;
        top = top->next;
        delete tmp;
    }
}

// Операції з кільцевим списком майстрів
bool readMasters(Master*& currentMaster) {
    char line[256];
    bool tooLong = false;

    cout << "Кількість майстрів (від 1 до 5): ";
    if (!readLine(line, sizeof(line), tooLong) || tooLong) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5." << endl;
        return false;
    }

    int n = 0;
    if (!parseStrictInt(line, n) || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5." << endl;
        return false;
    }

    cout << "Імена майстрів через пробіл: ";
    if (!readLine(line, sizeof(line), tooLong) || tooLong) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів." << endl;
        return false;
    }

    char names[5][24];
    int count = 0;
    int i = 0;

    while (line[i] != '\0') {
        while (line[i] == ' ' || line[i] == '\t') {
            i++;
        }
        if (line[i] == '\0') {
            break;
        }
        if (count >= n) {
            cout << "Помилка: кількість імен має дорівнювати " << n
                 << ", кожне ім'я з латинських літер, до 23 символів." << endl;
            return false;
        }

        int wLen = 0;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t') {
            if (!isLatinLetter(line[i]) || wLen >= 23) {
                cout << "Помилка: кількість імен має дорівнювати " << n
                     << ", кожне ім'я з латинських літер, до 23 символів." << endl;
                return false;
            }
            names[count][wLen] = line[i];
            wLen++;
            i++;
        }
        names[count][wLen] = '\0';
        count++;
    }

    if (count != n) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів." << endl;
        return false;
    }

    for (int a = 0; a < n; a++) {
        for (int b = a + 1; b < n; b++) {
            if (strcmp(names[a], names[b]) == 0) {
                cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
                return false;
            }
        }
    }

    Master* first = nullptr;
    Master* last = nullptr;
    for (int k = 0; k < n; k++) {
        Master* m = new Master;
        strcpy(m->name, names[k]);
        m->completed = 0;
        m->revenue.hrn = 0;
        m->revenue.kop = 0;
        m->next = nullptr;

        if (first == nullptr) {
            first = m;
            last = m;
        } else {
            last->next = m;
            last = m;
        }
    }
    last->next = first;
    currentMaster = first;
    return true;
}

void clearMasters(Master*& currentMaster) {
    if (currentMaster == nullptr) {
        return;
    }
    Master* start = currentMaster;
    Master* cur = start;
    do {
        Master* nextNode = cur->next;
        delete cur;
        cur = nextNode;
    } while (cur != start);
    currentMaster = nullptr;
}

// Пункт 1: Додати замовлення
void menuAddOrder(OrderList& journal, PriorityQueue& queue, Action*& actions, int& nextOrderId) {
    Order ord;
    char buf[256];
    bool tooLong = false;

    cout << "Ім'я клієнта: ";
    if (!readLine(buf, sizeof(buf), tooLong) || tooLong || !isValidClientName(buf)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
        return;
    }
    strcpy(ord.client.name, buf);

    cout << "Телефон (10 цифр): ";
    if (!readLine(buf, sizeof(buf), tooLong) || tooLong || !isValidPhone(buf)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
        return;
    }
    strcpy(ord.client.phone, buf);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if (!readLine(buf, sizeof(buf), tooLong) || tooLong || !parseAndValidateDate(buf, ord.date)) {
        cout << "Помилка: некоректна дата." << endl;
        return;
    }

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    int typeInt = 0;
    if (!readLine(buf, sizeof(buf), tooLong) || tooLong || !parseStrictInt(buf, typeInt) || typeInt < 1 || typeInt > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3." << endl;
        return;
    }
    if (typeInt == 1) {
        ord.type = DeviceType::PHONE;
    } else if (typeInt == 2) {
        ord.type = DeviceType::LAPTOP;
    } else {
        ord.type = DeviceType::TV;
    }

    if (ord.type == DeviceType::PHONE) {
        cout << "Останні 6 цифр IMEI: ";
        if (!readLine(buf, sizeof(buf), tooLong) || tooLong || strlen(buf) != 6) {
            cout << "Помилка: потрібно рівно 6 цифр." << endl;
            return;
        }
        int imeiVal = 0;
        for (int i = 0; i < 6; i++) {
            if (!isAsciiDigit(buf[i])) {
                cout << "Помилка: потрібно рівно 6 цифр." << endl;
                return;
            }
            imeiVal = imeiVal * 10 + (buf[i] - '0');
        }
        ord.info.imei = imeiVal;
    } else if (ord.type == DeviceType::LAPTOP) {
        cout << "Серійний номер: ";
        if (!readLine(buf, sizeof(buf), tooLong) || tooLong) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер або цифр." << endl;
            return;
        }
        int sLen = (int)strlen(buf);
        if (sLen < 1 || sLen > 11) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер або цифр." << endl;
            return;
        }
        for (int i = 0; i < sLen; i++) {
            bool isUpper = (buf[i] >= 'A' && buf[i] <= 'Z');
            if (!isUpper && !isAsciiDigit(buf[i])) {
                cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер або цифр." << endl;
                return;
            }
        }
        strcpy(ord.info.serial, buf);
    } else {
        cout << "Діагональ (дюйми): ";
        int inches = 0;
        if (!readLine(buf, sizeof(buf), tooLong) || tooLong || !parseStrictInt(buf, inches) || inches < 19 || inches > 100) {
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100." << endl;
            return;
        }
        ord.info.inches = inches;
    }

    cout << "Опис несправності: ";
    if (!readLine(buf, sizeof(buf), tooLong) || tooLong) {
        cout << "Помилка: опис несправності має містити від 1 до 80 байтів." << endl;
        return;
    }
    int pLen = (int)strlen(buf);
    if (pLen < 1 || pLen > 80) {
        cout << "Помилка: опис несправності має містити від 1 до 80 байтів." << endl;
        return;
    }
    strcpy(ord.problem, buf);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    int pr = 0;
    if (!readLine(buf, sizeof(buf), tooLong) || tooLong || !parseStrictInt(buf, pr) || pr < 1 || pr > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl;
        return;
    }
    ord.priority = pr;

    cout << "Вартість (обернений польський запис): ";
    if (!readLine(buf, sizeof(buf), tooLong) || tooLong) {
        cout << "Помилка у виразі: занадто довгий рядок." << endl;
        return;
    }
    if (!evalRPN(buf, ord.price)) {
        return;
    }

    ord.id = nextOrderId;
    nextOrderId++;
    ord.status = Status::WAITING;
    ord.masterName[0] = '\0';

    OrderNode* node = pushBackOrder(journal, ord);
    enqueuePriority(queue, &node->data);
    pushAction(actions, ActionType::ADD, ord);

    cout << "Замовлення №" << ord.id << " додано: вартість " << ord.price
         << " грн, у черзі на ремонт: " << queue.size << "." << endl;
}

// Пункт 2: Журнал замовлень
void menuShowJournal(const OrderList& journal, const PriorityQueue& queue) {
    if (journal.head == nullptr) {
        cout << "Журнал порожній." << endl;
        return;
    }

    const char* sep = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << sep << endl;
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |" << endl;
    cout << sep << endl;

    OrderNode* cur = journal.head;
    while (cur != nullptr) {
        cout << cur->data << endl;
        cur = cur->next;
    }

    cout << sep << endl;
    cout << "Усього замовлень: " << journal.size << ", у черзі на ремонт: " << queue.size << endl;
}

// Пункт 3: Видати замовлення майстру
void menuAssignOrder(PriorityQueue& queue, Master*& currentMaster) {
    if (queue.head == nullptr) {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }

    Order* ord = dequeuePriority(queue);
    ord->status = Status::REPAIR;
    strcpy(ord->masterName, currentMaster->name);

    cout << "Замовлення №" << ord->id << " (пріоритет " << ord->priority
         << ") передано майстру " << currentMaster->name << "." << endl;
    cout << "Несправність: " << ord->problem << endl;
    cout << "У черзі залишилось: " << queue.size << endl;

    currentMaster = currentMaster->next;
}

// Пункт 4: Завершити ремонт
void menuCompleteOrder(OrderList& journal, Master* currentMaster) {
    char buf[256];
    bool tooLong = false;
    cout << "Номер замовлення: ";
    int id = 0;
    if (!readLine(buf, sizeof(buf), tooLong) || tooLong || !parseStrictInt(buf, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }

    OrderNode* node = findById(journal, id);
    if (node == nullptr) {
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

    Master* m = currentMaster;
    if (m != nullptr) {
        do {
            if (strcmp(m->name, node->data.masterName) == 0) {
                m->completed++;
                m->revenue = m->revenue + node->data.price;
                cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name
                     << ": виконано " << m->completed << ", виручка " << m->revenue << " грн." << endl;
                return;
            }
            m = m->next;
        } while (m != currentMaster);
    }
}

// Пункт 5: Видалити замовлення
void menuDeleteOrder(OrderList& journal, PriorityQueue& queue, Action*& actions) {
    char buf[256];
    bool tooLong = false;
    cout << "Номер замовлення: ";
    int id = 0;
    if (!readLine(buf, sizeof(buf), tooLong) || tooLong || !parseStrictInt(buf, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }

    OrderNode* node = findById(journal, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (node->data.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }

    Order backup = node->data;
    removeFromQueue(queue, &node->data);
    removeNodeFromList(journal, node);
    pushAction(actions, ActionType::DELETE, backup);

    cout << "Замовлення №" << id << " видалено. У журналі: " << journal.size
         << ", у черзі: " << queue.size << "." << endl;
}

// Пункт 6: Скасувати останню дію
void menuUndo(OrderList& journal, PriorityQueue& queue, Action*& actions) {
    ActionType type;
    Order ord;
    if (!popAction(actions, type, ord)) {
        cout << "Немає дій для скасування." << endl;
        return;
    }

    if (type == ActionType::ADD) {
        OrderNode* node = findById(journal, ord.id);
        if (node == nullptr || node->data.status != Status::WAITING) {
            cout << "Додавання замовлення №" << ord.id
                 << " скасувати неможливо: його вже передано майстру." << endl;
            return;
        }
        removeFromQueue(queue, &node->data);
        removeNodeFromList(journal, node);
        cout << "Скасовано додавання замовлення №" << ord.id
             << ": його вилучено з журналу і черги." << endl;
    } else {
        ord.status = Status::WAITING;
        OrderNode* newNode = pushBackOrder(journal, ord);
        enqueuePriority(queue, &newNode->data);
        cout << "Скасовано видалення замовлення №" << ord.id
             << ": його повернуто в кінець журналу і в чергу." << endl;
    }
}

// Рекурсивне обчислення виручки за завершеними ремонтами
Money revenue(const OrderNode* p) {
    if (p == nullptr) {
        Money zero = {0, 0};
        return zero;
    }
    Money rest = revenue(p->next);
    if (p->data.status == Status::DONE) {
        return p->data.price + rest;
    }
    return rest;
}

// Сортування бульбашкою масиву вказівників
void sortOrdersByPrice(Order** arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            bool needSwap = false;
            if (arr[j]->price < arr[j + 1]->price) {
                needSwap = true;
            } else if (!(arr[j + 1]->price < arr[j]->price)) {
                if (arr[j]->id > arr[j + 1]->id) {
                    needSwap = true;
                }
            }
            if (needSwap) {
                Order* tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
        }
    }
}

// Пункт 7: Звіт
void menuReport(const OrderList& journal, const Master* currentMaster) {
    if (journal.size == 0) {
        cout << "Журнал порожній." << endl;
    } else {
        Order** arr = new Order*[journal.size];
        OrderNode* cur = journal.head;
        int idx = 0;
        while (cur != nullptr) {
            arr[idx] = &cur->data;
            idx++;
            cur = cur->next;
        }

        sortOrdersByPrice(arr, journal.size);

        cout << "Замовлення за вартістю:" << endl;
        for (int i = 0; i < journal.size; i++) {
            char priceBuf[16];
            snprintf(priceBuf, sizeof(priceBuf), "%d.%02d", arr[i]->price.hrn, arr[i]->price.kop);
            cout << "  №" << arr[i]->id << "  " << right << setw(9) << priceBuf
                 << " грн  " << statusToStr(arr[i]->status) << endl;
        }

        Money diff = arr[0]->price - arr[journal.size - 1]->price;
        cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн" << endl;

        delete[] arr;
    }

    Money totalRev = revenue(journal.head);
    cout << "Виручка за завершеними ремонтами: " << totalRev << " грн" << endl;

    if (currentMaster != nullptr) {
        cout << "Майстри, починаючи з наступного в черзі:" << endl;
        const Master* m = currentMaster;
        do {
            cout << "  " << left << setw(12) << m->name
                 << " виконано: " << m->completed
                 << ", виручка: " << m->revenue << " грн" << endl;
            m = m->next;
        } while (m != currentMaster);
    }
}

// Пункт 8: Розвернути журнал на місці
void menuReverseJournal(OrderList& journal) {
    if (journal.head == nullptr) {
        cout << "Журнал порожній." << endl;
        return;
    }

    OrderNode* cur = journal.head;
    while (cur != nullptr) {
        OrderNode* nextNode = cur->next;
        cur->next = cur->prev;
        cur->prev = nextNode;
        cur = nextNode;
    }

    OrderNode* oldHead = journal.head;
    journal.head = journal.tail;
    journal.tail = oldHead;

    cout << "Журнал розвернуто: тепер першим іде замовлення №" << journal.head->data.id
         << ", останнім №" << journal.tail->data.id << "." << endl;
}

void printMenu() {
    cout << "\nМеню:" << endl;
    cout << "1. Додати замовлення" << endl;
    cout << "2. Журнал замовлень" << endl;
    cout << "3. Видати замовлення майстру" << endl;
    cout << "4. Завершити ремонт" << endl;
    cout << "5. Видалити замовлення" << endl;
    cout << "6. Скасувати останню дію" << endl;
    cout << "7. Звіт" << endl;
    cout << "8. Розвернути журнал" << endl;
    cout << "0. Вийти" << endl;
    cout << "Ваш вибір: ";
}

int main() {
    Master* currentMaster = nullptr;
    if (!readMasters(currentMaster)) {
        return 0;
    }

    OrderList journal;
    initOrderList(journal);

    PriorityQueue queue;
    initQueue(queue);

    Action* actions = nullptr;
    int nextOrderId = 101;

    char line[256];
    bool tooLong = false;

    bool running = true;
    while (running) {
        printMenu();
        if (!readLine(line, sizeof(line), tooLong)) {
            break;
        }
        if (tooLong) {
            cout << "Помилка: введіть номер пункту меню." << endl;
            continue;
        }

        int choice = -1;
        if (!parseStrictInt(line, choice)) {
            cout << "Помилка: введіть номер пункту меню." << endl;
            continue;
        }
        switch (choice) {
            case 0:
                running = false;
                break;

            case 1:
                menuAddOrder(journal, queue, actions, nextOrderId);
                break;
            case 2:
                menuShowJournal(journal, queue);
                break;  
            case 3:
                menuAssignOrder(queue, currentMaster);
                break;  
            case 4:
                menuCompleteOrder(journal, currentMaster);
                break;  
            case 5:
                menuDeleteOrder(journal, queue, actions);
                break;  
            case 6:
                menuUndo(journal, queue, actions);
                break;  
            case 7:
                menuReport(journal, currentMaster);
                break;
            case 8:
                menuReverseJournal(journal);
                break;
            default:
                cout << "Помилка: пункту " << choice << " немає в меню." << endl;
                continue;
        }

    }

    clearActions(actions);
    clearQueue(queue);
    clearOrderList(journal);
    clearMasters(currentMaster);

    return 0;
}
