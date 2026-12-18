#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

const long long MAX_KOP = 10000000LL; // 100000.00 грн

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
    int hrn = 0;
    int kop = 0;
};

long long toKop(const Money& m) {
    return (long long)m.hrn * 100LL + (long long)m.kop;
}

Money fromKop(long long kopTotal) {
    Money m;
    if (kopTotal < 0) kopTotal = 0;
    m.hrn = (int)(kopTotal / 100LL);
    m.kop = (int)(kopTotal % 100LL);
    return m;
}

Money operator+(const Money& a, const Money& b) {
    return fromKop(toKop(a) + toKop(b));
}

Money operator-(const Money& a, const Money& b) {
    return fromKop(toKop(a) - toKop(b));
}

Money operator*(const Money& a, int mult) {
    return fromKop(toKop(a) * (long long)mult);
}

bool operator<(const Money& a, const Money& b) {
    return toKop(a) < toKop(b);
}

ostream& operator<<(ostream& os, const Money& m) {
    os << m.hrn << "." << setw(2) << setfill('0') << m.kop << setfill(' ');
    return os;
}

struct Date {
    int day = 1;
    int month = 1;
    int year = 2000;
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
    int id = 101;
    Client client;
    Date date;
    DeviceType type = DeviceType::PHONE;
    DeviceInfo info;
    char problem[81];
    int priority = 1;
    Money price;
    Status status = Status::WAITING;
    char master[24] = "";
};

struct OrderNode {
    Order order;
    OrderNode* prev = nullptr;
    OrderNode* next = nullptr;
};

struct OrderList {
    OrderNode* head = nullptr;
    OrderNode* tail = nullptr;
    int size = 0;
};

struct QNode {
    Order* order = nullptr;
    QNode* next = nullptr;
};

struct Master {
    char name[24];
    int doneCount = 0;
    Money revenue;
    Master* next = nullptr;
};

struct Action {
    ActionType type = ActionType::ADD;
    Order orderCopy;
    Action* next = nullptr;
};

struct NumNode {
    long long kop = 0;
    NumNode* next = nullptr;
};

// --- Допоміжні функції для текстів і рядків ---

const char* typeToStr(DeviceType t) {
    if (t == DeviceType::PHONE) return "PHONE";
    if (t == DeviceType::LAPTOP) return "LAPTOP";
    return "TV";
}

const char* statusToStr(Status s) {
    if (s == Status::WAITING) return "WAITING";
    if (s == Status::REPAIR) return "REPAIR";
    return "DONE";
}

bool readLine(char* buf, int size) {
    cin.getline(buf, size);
    if (cin.eof()) return false;
    if (cin.fail()) {
        cin.clear();
        char ch = '\0';
        while (cin.get(ch) && ch != '\n') {}
        return false;
    }
    return true;
}

bool parseInt(const char* s, int& out) {
    if (s == nullptr || s[0] == '\0') return false;
    int i = 0;
    int sign = 1;
    if (s[0] == '-') {
        sign = -1;
        i++;
    } else if (s[0] == '+') {
        i++;
    }
    if (s[i] == '\0') return false;

    long long val = 0;
    while (s[i] != '\0') {
        if (!isdigit((unsigned char)s[i])) return false;
        val = val * 10LL + (s[i] - '0');
        if (val > 2147483647LL) return false;
        i++;
    }
    out = (int)(sign * val);
    return true;
}

// --- Перевірки полів замовлення ---

bool checkName(const char* s) {
    int len = (int)strlen(s);
    if (len < 1 || len > 15) return false;
    for (int i = 0; i < len; i++) {
        if (!isalpha((unsigned char)s[i])) return false;
    }
    return true;
}

bool checkPhone(const char* s) {
    if (strlen(s) != 10 || s[0] != '0') return false;
    for (int i = 0; i < 10; i++) {
        if (!isdigit((unsigned char)s[i])) return false;
    }
    return true;
}

int daysInMonth(int m, int y) {
    if (m == 2) {
        bool leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
        return leap ? 29 : 28;
    }
    if (m == 4 || m == 6 || m == 9 || m == 11) return 30;
    return 31;
}

bool checkDate(const char* s, Date& d) {
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.') return false;
    int idx[8] = {0, 1, 3, 4, 6, 7, 8, 9};
    for (int i = 0; i < 8; i++) {
        if (!isdigit((unsigned char)s[idx[i]])) return false;
    }
    int day = (s[0] - '0') * 10 + (s[1] - '0');
    int month = (s[3] - '0') * 10 + (s[4] - '0');
    int year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');

    if (year < 2000 || year > 2099) return false;
    if (month < 1 || month > 12) return false;
    if (day < 1 || day > daysInMonth(month, year)) return false;

    d.day = day;
    d.month = month;
    d.year = year;
    return true;
}

bool checkImei(const char* s, int& imeiOut) {
    if (strlen(s) != 6) return false;
    for (int i = 0; i < 6; i++) {
        if (!isdigit((unsigned char)s[i])) return false;
    }
    return parseInt(s, imeiOut);
}

bool checkSerial(const char* s, char* dest) {
    int len = (int)strlen(s);
    if (len < 1 || len > 11) return false;
    for (int i = 0; i < len; i++) {
        bool okChar = (s[i] >= 'A' && s[i] <= 'Z') || (s[i] >= '0' && s[i] <= '9');
        if (!okChar) return false;
    }
    strcpy(dest, s);
    return true;
}

bool checkInches(const char* s, int& inchesOut) {
    int val = 0;
    if (!parseInt(s, val) || val < 19 || val > 100) return false;
    inchesOut = val;
    return true;
}

bool checkProblem(const char* s) {
    int len = (int)strlen(s);
    if (len < 1 || len > 80) return false;
    for (int i = 0; i < len; i++) {
        if (!isspace((unsigned char)s[i])) return true;
    }
    return false;
}

// --- Стек чисел для RPN ---

void pushNum(NumNode*& top, long long kop) {
    NumNode* n = new NumNode;
    n->kop = kop;
    n->next = top;
    top = n;
}

bool popNum(NumNode*& top, long long& outKop) {
    if (top == nullptr) return false;
    NumNode* n = top;
    outKop = n->kop;
    top = n->next;
    delete n;
    return true;
}

void clearNumStack(NumNode*& top) {
    long long tmp = 0;
    while (popNum(top, tmp)) {}
}

bool parseRpnNumber(const char* tok, long long& outKop) {
    int len = (int)strlen(tok);
    if (len == 0) return false;

    int dotPos = -1;
    int dots = 0;
    for (int i = 0; i < len; i++) {
        if (tok[i] == '.') {
            dots++;
            dotPos = i;
            if (dots > 1) return false;
        } else if (!isdigit((unsigned char)tok[i])) {
            return false;
        }
    }

    int intDigits = (dotPos == -1) ? len : dotPos;
    int fracDigits = (dotPos == -1) ? 0 : (len - dotPos - 1);
    if (intDigits < 1 || intDigits > 6 || fracDigits > 2) return false;
    if (dotPos != -1 && fracDigits == 0) return false;

    long long hrnPart = 0;
    for (int i = 0; i < intDigits; i++) {
        hrnPart = hrnPart * 10LL + (tok[i] - '0');
    }

    long long kopPart = 0;
    if (dotPos != -1) {
        for (int i = dotPos + 1; i < len; i++) {
            kopPart = kopPart * 10LL + (tok[i] - '0');
        }
        if (fracDigits == 1) kopPart *= 10LL;
    }

    outKop = hrnPart * 100LL + kopPart;
    return true;
}

bool evalRPN(const char* expr, Money& res) {
    if (expr == nullptr || expr[0] == '\0') {
        cout << "Помилка у виразі: порожній вираз.\n";
        return false;
    }

    NumNode* stackTop = nullptr;
    int pos = 0;
    int len = (int)strlen(expr);
    int tokenCount = 0;

    while (pos < len) {
        while (pos < len && isspace((unsigned char)expr[pos])) pos++;
        if (pos >= len) break;

        char tok[64];
        int tLen = 0;
        while (pos < len && !isspace((unsigned char)expr[pos])) {
            if (tLen < 63) tok[tLen] = expr[pos];
            tLen++;
            pos++;
        }
        tok[(tLen < 63) ? tLen : 63] = '\0';
        tokenCount++;

        if (strcmp(tok, "+") == 0 || strcmp(tok, "-") == 0 || strcmp(tok, "*") == 0) {
            long long b = 0, a = 0;
            if (!popNum(stackTop, b) || !popNum(stackTop, a)) {
                cout << "Помилка у виразі: для операції «" << tok << "» бракує чисел.\n";
                clearNumStack(stackTop);
                return false;
            }

            long long r = 0;
            if (tok[0] == '+') {
                if (a > MAX_KOP - b) {
                    cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                    clearNumStack(stackTop);
                    return false;
                }
                r = a + b;
            } else if (tok[0] == '-') {
                if (a < b) {
                    cout << "Помилка у виразі: проміжний результат від'ємний.\n";
                    clearNumStack(stackTop);
                    return false;
                }
                r = a - b;
            } else {
                if (b % 100LL != 0) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                    clearNumStack(stackTop);
                    return false;
                }
                long long mult = b / 100LL;
                if (mult < 1 || mult > 100) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                    clearNumStack(stackTop);
                    return false;
                }
                if (a > 0 && mult > MAX_KOP / a) {
                    cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                    clearNumStack(stackTop);
                    return false;
                }
                r = a * mult;
            }

            if (r > MAX_KOP) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                clearNumStack(stackTop);
                return false;
            }
            pushNum(stackTop, r);
        } else {
            long long val = 0;
            if (!parseRpnNumber(tok, val)) {
                cout << "Помилка у виразі: «" << tok << "» не є числом або операцією.\n";
                clearNumStack(stackTop);
                return false;
            }
            if (val > MAX_KOP) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                clearNumStack(stackTop);
                return false;
            }
            pushNum(stackTop, val);
        }
    }

    if (tokenCount == 0) {
        cout << "Помилка у виразі: порожній вираз.\n";
        return false;
    }

    long long finalKop = 0;
    if (!popNum(stackTop, finalKop)) {
        cout << "Помилка у виразі: порожній вираз.\n";
        return false;
    }

    if (stackTop != nullptr) {
        int left = 1;
        while (stackTop != nullptr) {
            long long tmp = 0;
            popNum(stackTop, tmp);
            left++;
        }
        cout << "Помилка у виразі: у стеку залишилось чисел: " << left << ", а має бути одне.\n";
        return false;
    }

    if (finalKop <= 0) {
        cout << "Помилка у виразі: вартість має бути більшою за 0.00 грн.\n";
        return false;
    }

    res = fromKop(finalKop);
    return true;
}

// --- Двозв'язний список журналу ---

OrderNode* addToJournal(OrderList& list, const Order& o) {
    OrderNode* node = new OrderNode;
    node->order = o;
    node->prev = list.tail;
    node->next = nullptr;

    if (list.tail == nullptr) {
        list.head = node;
    } else {
        list.tail->next = node;
    }
    list.tail = node;
    list.size++;
    return node;
}

OrderNode* findOrderNode(const OrderList& list, int id) {
    OrderNode* cur = list.head;
    while (cur != nullptr) {
        if (cur->order.id == id) return cur;
        cur = cur->next;
    }
    return nullptr;
}

void removeFromJournal(OrderList& list, OrderNode* node) {
    if (node == nullptr) return;
    if (node->prev != nullptr) node->prev->next = node->next;
    else list.head = node->next;

    if (node->next != nullptr) node->next->prev = node->prev;
    else list.tail = node->prev;

    delete node;
    list.size--;
}

void reverseJournalList(OrderList& list) {
    OrderNode* cur = list.head;
    while (cur != nullptr) {
        OrderNode* nextNode = cur->next;
        cur->next = cur->prev;
        cur->prev = nextNode;
        cur = nextNode;
    }
    OrderNode* tmp = list.head;
    list.head = list.tail;
    list.tail = tmp;
}

// --- Пріоритетна черга ---

void pushPriorityQueue(QNode*& pqHead, int& pqSize, Order* ord) {
    QNode* node = new QNode;
    node->order = ord;
    node->next = nullptr;

    if (pqHead == nullptr || ord->priority > pqHead->order->priority) {
        node->next = pqHead;
        pqHead = node;
        pqSize++;
        return;
    }

    QNode* cur = pqHead;
    while (cur->next != nullptr && cur->next->order->priority >= ord->priority) {
        cur = cur->next;
    }
    node->next = cur->next;
    cur->next = node;
    pqSize++;
}

Order* popPriorityQueue(QNode*& pqHead, int& pqSize) {
    if (pqHead == nullptr) return nullptr;
    QNode* top = pqHead;
    Order* ord = top->order;
    pqHead = top->next;
    delete top;
    pqSize--;
    return ord;
}

void removeFromPriorityQueue(QNode*& pqHead, int& pqSize, const Order* ord) {
    if (pqHead == nullptr) return;
    if (pqHead->order == ord) {
        QNode* top = pqHead;
        pqHead = top->next;
        delete top;
        pqSize--;
        return;
    }
    QNode* prev = pqHead;
    QNode* cur = pqHead->next;
    while (cur != nullptr) {
        if (cur->order == ord) {
            prev->next = cur->next;
            delete cur;
            pqSize--;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

// --- Стек дій ---

void pushAction(Action*& top, ActionType type, const Order& ord) {
    Action* a = new Action;
    a->type = type;
    a->orderCopy = ord;
    a->next = top;
    top = a;
}

bool popAction(Action*& top, ActionType& typeOut, Order& ordOut) {
    if (top == nullptr) return false;
    Action* a = top;
    typeOut = a->type;
    ordOut = a->orderCopy;
    top = a->next;
    delete a;
    return true;
}

// --- Кільцевий список майстрів ---

void freeMasters(Master*& curMaster, int count) {
    if (curMaster == nullptr || count <= 0) {
        curMaster = nullptr;
        return;
    }
    Master* p = curMaster->next;
    for (int i = 1; i < count; i++) {
        Master* nxt = p->next;
        delete p;
        p = nxt;
    }
    delete curMaster;
    curMaster = nullptr;
}

bool initMasters(Master*& curMaster, int& masterCount) {
    char buf[256];
    cout << "Кількість майстрів (від 1 до 5): ";
    if (!readLine(buf, sizeof(buf)) || !parseInt(buf, masterCount) || masterCount < 1 || masterCount > 5) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5.\n";
        return false;
    }

    cout << "Імена майстрів через пробіл: ";
    if (!readLine(buf, sizeof(buf))) {
        cout << "Помилка: кількість імен має дорівнювати " << masterCount
             << ", кожне ім'я з латинських літер, до 23 символів.\n";
        return false;
    }

    char names[5][24];
    int found = 0;
    int pos = 0;
    int len = (int)strlen(buf);

    while (pos < len) {
        while (pos < len && isspace((unsigned char)buf[pos])) pos++;
        if (pos >= len) break;

        char word[64];
        int wLen = 0;
        while (pos < len && !isspace((unsigned char)buf[pos])) {
            if (wLen < 63) word[wLen] = buf[pos];
            wLen++;
            pos++;
        }
        word[(wLen < 63) ? wLen : 63] = '\0';

        if (found >= masterCount || wLen > 23) {
            cout << "Помилка: кількість імен має дорівнювати " << masterCount
                 << ", кожне ім'я з латинських літер, до 23 символів.\n";
            return false;
        }
        for (int i = 0; i < wLen; i++) {
            if (!isalpha((unsigned char)word[i])) {
                cout << "Помилка: кількість імен має дорівнювати " << masterCount
                     << ", кожне ім'я з латинських літер, до 23 символів.\n";
                return false;
            }
        }
        for (int j = 0; j < found; j++) {
            if (strcmp(names[j], word) == 0) {
                cout << "Помилка: імена майстрів не повинні повторюватися.\n";
                return false;
            }
        }
        strcpy(names[found], word);
        found++;
    }

    if (found != masterCount) {
        cout << "Помилка: кількість імен має дорівнювати " << masterCount
             << ", кожне ім'я з латинських літер, до 23 символів.\n";
        return false;
    }

    Master* first = nullptr;
    Master* last = nullptr;
    for (int i = 0; i < masterCount; i++) {
        Master* m = new Master;
        strcpy(m->name, names[i]);
        m->doneCount = 0;
        m->revenue.hrn = 0;
        m->revenue.kop = 0;
        m->next = nullptr;
        if (first == nullptr) first = m;
        else last->next = m;
        last = m;
    }
    last->next = first;
    curMaster = first;
    return true;
}

// --- Друк рядка журналу ---

ostream& operator<<(ostream& os, const Order& o) {
    char details[32];
    if (o.type == DeviceType::PHONE) {
        sprintf(details, "IMEI %06d", o.info.imei);
    } else if (o.type == DeviceType::LAPTOP) {
        sprintf(details, "SN %s", o.info.serial);
    } else {
        sprintf(details, "%d inch", o.info.inches);
    }

    char dateStr[16];
    sprintf(dateStr, "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);

    char priceStr[16];
    sprintf(priceStr, "%d.%02d", o.price.hrn, o.price.kop);

    os << "| " << setw(3) << right << o.id << " "
       << "| " << setw(15) << left << o.client.name << " "
       << "| " << setw(10) << left << o.client.phone << " "
       << "| " << setw(10) << left << dateStr << " "
       << "| " << setw(6) << left << typeToStr(o.type) << " "
       << "| " << setw(14) << left << details << " "
       << "| " << setw(2) << right << o.priority << " "
       << "| " << setw(7) << left << statusToStr(o.status) << " "
       << "| " << setw(9) << right << priceStr << " |\n";
    return os;
}

// --- Операції меню (пункти 1-8) ---

void menuAddOrder(OrderList& journal, QNode*& pqHead, int& pqSize, Action*& actionTop, int& nextId) {
    Order o;
    o.id = nextId;
    o.status = Status::WAITING;
    o.master[0] = '\0';

    char buf[128];

    cout << "Ім'я клієнта: ";
    if (!readLine(buf, sizeof(buf)) || !checkName(buf)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return;
    }
    strcpy(o.client.name, buf);

    cout << "Телефон (10 цифр): ";
    if (!readLine(buf, sizeof(buf)) || !checkPhone(buf)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return;
    }
    strcpy(o.client.phone, buf);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if (!readLine(buf, sizeof(buf)) || !checkDate(buf, o.date)) {
        cout << "Помилка: некоректна дата.\n";
        return;
    }

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    int typeNum = 0;
    if (!readLine(buf, sizeof(buf)) || !parseInt(buf, typeNum) || typeNum < 1 || typeNum > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";
        return;
    }
    o.type = (DeviceType)typeNum;

    if (o.type == DeviceType::PHONE) {
        cout << "Останні 6 цифр IMEI: ";
        if (!readLine(buf, sizeof(buf)) || !checkImei(buf, o.info.imei)) {
            cout << "Помилка: потрібно рівно 6 цифр.\n";
            return;
        }
    } else if (o.type == DeviceType::LAPTOP) {
        cout << "Серійний номер: ";
        if (!readLine(buf, sizeof(buf)) || !checkSerial(buf, o.info.serial)) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер або цифр.\n";
            return;
        }
    } else {
        cout << "Діагональ (дюйми): ";
        if (!readLine(buf, sizeof(buf)) || !checkInches(buf, o.info.inches)) {
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100.\n";
            return;
        }
    }

    cout << "Опис несправності: ";
    if (!readLine(buf, sizeof(buf)) || !checkProblem(buf)) {
        cout << "Помилка: опис несправності має містити від 1 до 80 байтів.\n";
        return;
    }
    strcpy(o.problem, buf);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if (!readLine(buf, sizeof(buf)) || !parseInt(buf, o.priority) || o.priority < 1 || o.priority > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return;
    }

    char expr[256];
    cout << "Вартість (обернений польський запис): ";
    if (!readLine(expr, sizeof(expr))) {
        cout << "Помилка у виразі: порожній вираз.\n";
        return;
    }
    if (!evalRPN(expr, o.price)) {
        return;
    }

    OrderNode* added = addToJournal(journal, o);
    pushPriorityQueue(pqHead, pqSize, &added->order);
    pushAction(actionTop, ActionType::ADD, added->order);
    nextId++;

    cout << "Замовлення №" << added->order.id
         << " додано: вартість " << added->order.price
         << " грн, у черзі на ремонт: " << pqSize << ".\n";
}

void menuShowJournal(const OrderList& journal, int pqSize) {
    if (journal.size == 0 || journal.head == nullptr) {
        cout << "Журнал порожній.\n";
        return;
    }

    const char* line =
        "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    cout << line;
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n";
    cout << line;

    OrderNode* cur = journal.head;
    while (cur != nullptr) {
        cout << cur->order;
        cur = cur->next;
    }

    cout << line;
    cout << "Усього замовлень: " << journal.size << ", у черзі на ремонт: " << pqSize << "\n";
}

void menuGiveToMaster(QNode*& pqHead, int& pqSize, Master*& curMaster) {
    if (pqHead == nullptr || pqSize == 0) {
        cout << "Черга на ремонт порожня.\n";
        return;
    }

    Order* ord = popPriorityQueue(pqHead, pqSize);
    ord->status = Status::REPAIR;
    strcpy(ord->master, curMaster->name);

    cout << "Замовлення №" << ord->id
         << " (пріоритет " << ord->priority << ") передано майстру " << curMaster->name << ".\n";
    cout << "Несправність: " << ord->problem << "\n";
    cout << "У черзі залишилось: " << pqSize << "\n";

    curMaster = curMaster->next;
}

void menuFinishRepair(const OrderList& journal, Master* curMaster, int masterCount) {
    char buf[64];
    cout << "Номер замовлення: ";
    int id = 0;
    if (!readLine(buf, sizeof(buf)) || !parseInt(buf, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return;
    }

    OrderNode* node = findOrderNode(journal, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    if (node->order.status == Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру.\n";
        return;
    }
    if (node->order.status == Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено.\n";
        return;
    }

    node->order.status = Status::DONE;
    Master* p = curMaster;
    for (int i = 0; i < masterCount; i++) {
        if (strcmp(p->name, node->order.master) == 0) {
            p->doneCount++;
            p->revenue = p->revenue + node->order.price;
            cout << "Ремонт замовлення №" << id << " завершено. Майстер " << p->name
                 << ": виконано " << p->doneCount << ", виручка " << p->revenue << " грн.\n";
            return;
        }
        p = p->next;
    }
}

void menuDeleteOrder(OrderList& journal, QNode*& pqHead, int& pqSize, Action*& actionTop) {
    char buf[64];
    cout << "Номер замовлення: ";
    int id = 0;
    if (!readLine(buf, sizeof(buf)) || !parseInt(buf, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return;
    }

    OrderNode* node = findOrderNode(journal, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    if (node->order.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return;
    }

    Order saved = node->order;
    removeFromPriorityQueue(pqHead, pqSize, &node->order);
    removeFromJournal(journal, node);
    pushAction(actionTop, ActionType::DELETE, saved);

    cout << "Замовлення №" << id << " видалено. У журналі: " << journal.size
         << ", у черзі: " << pqSize << ".\n";
}

void menuUndo(OrderList& journal, QNode*& pqHead, int& pqSize, Action*& actionTop) {
    if (actionTop == nullptr) {
        cout << "Немає дій для скасування.\n";
        return;
    }

    ActionType actType = ActionType::ADD;
    Order saved;
    popAction(actionTop, actType, saved);

    if (actType == ActionType::ADD) {
        OrderNode* node = findOrderNode(journal, saved.id);
        if (node == nullptr) {
            cout << "Додавання замовлення №" << saved.id << " скасувати неможливо.\n";
            return;
        }
        if (node->order.status != Status::WAITING) {
            cout << "Додавання замовлення №" << saved.id
                 << " скасувати неможливо: його вже передано майстру.\n";
            return;
        }
        removeFromPriorityQueue(pqHead, pqSize, &node->order);
        removeFromJournal(journal, node);
        cout << "Скасовано додавання замовлення №" << saved.id << ".\n";
    } else {
        OrderNode* restored = addToJournal(journal, saved);
        pushPriorityQueue(pqHead, pqSize, &restored->order);
        cout << "Скасовано видалення замовлення №" << saved.id
             << ": його повернуто в кінець журналу і в чергу.\n";
    }
}

Money revenue(const OrderNode* p) {
    if (p == nullptr) {
        Money zero;
        zero.hrn = 0;
        zero.kop = 0;
        return zero;
    }
    Money rest = revenue(p->next);
    if (p->order.status == Status::DONE) {
        return p->order.price + rest;
    }
    return rest;
}

bool comesFirstInReport(const Order* a, const Order* b) {
    long long ka = toKop(a->price);
    long long kb = toKop(b->price);
    if (ka != kb) return ka > kb;
    return a->id < b->id;
}

void sortPtrs(Order** arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++) {
            if (comesFirstInReport(arr[j], arr[best])) {
                best = j;
            }
        }
        if (best != i) {
            Order* tmp = arr[i];
            arr[i] = arr[best];
            arr[best] = tmp;
        }
    }
}

void menuReport(const OrderList& journal, const Master* curMaster) {
    if (journal.size == 0 || journal.head == nullptr) {
        cout << "Журнал порожній.\n";
        return;
    }

    int n = journal.size;
    Order** arr = new Order*[n];
    OrderNode* cur = journal.head;
    for (int i = 0; i < n; i++) {
        arr[i] = &cur->order;
        cur = cur->next;
    }

    sortPtrs(arr, n);

    cout << "Замовлення за вартістю:\n";
    for (int i = 0; i < n; i++) {
        cout << "  №" << setw(4) << left << arr[i]->id
             << " " << setw(7) << right << arr[i]->price
             << " грн  " << statusToStr(arr[i]->status) << "\n";
    }

    Money diff = arr[0]->price - arr[n - 1]->price;
    delete[] arr;

    cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн\n";
    cout << "Виручка за завершеними ремонтами: " << revenue(journal.head) << " грн\n";

    cout << "Майстри, починаючи з наступного в черзі:\n";
    if (curMaster != nullptr) {
        const Master* m = curMaster;
        do {
            cout << "  " << setw(12) << left << m->name
                 << " виконано: " << m->doneCount
                 << ", виручка: " << m->revenue << " грн\n";
            m = m->next;
        } while (m != curMaster);
    }
}

void menuReverseJournal(OrderList& journal) {
    if (journal.size == 0 || journal.head == nullptr) {
        cout << "Журнал порожній.\n";
        return;
    }
    reverseJournalList(journal);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << journal.head->order.id
         << ", останнім №" << journal.tail->order.id << ".\n";
}

// --- Звільнення всієї пам'яті ---

void freeAllMemory(OrderList& journal, QNode*& pqHead, int& pqSize,
                   Action*& actionTop, Master*& curMaster, int masterCount) {
    while (pqHead != nullptr) {
        QNode* n = pqHead;
        pqHead = pqHead->next;
        delete n;
    }
    pqSize = 0;

    while (journal.head != nullptr) {
        OrderNode* n = journal.head;
        journal.head = journal.head->next;
        delete n;
    }
    journal.tail = nullptr;
    journal.size = 0;

    while (actionTop != nullptr) {
        Action* a = actionTop;
        actionTop = actionTop->next;
        delete a;
    }

    freeMasters(curMaster, masterCount);
}

int main() {
    Master* curMaster = nullptr;
    int masterCount = 0;
    if (!initMasters(curMaster, masterCount)) {
        return 1;
    }

    OrderList journal;
    QNode* pqHead = nullptr;
    int pqSize = 0;
    Action* actionTop = nullptr;
    int nextOrderId = 101;

    while (true) {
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

        char buf[64];
        if (!readLine(buf, sizeof(buf))) {
            break;
        }

        int choice = 0;
        if (!parseInt(buf, choice)) {
            cout << "Помилка: введіть номер пункту меню.\n";
            continue;
        }

        if (choice == 0) {
            break;
        } else if (choice == 1) {
            menuAddOrder(journal, pqHead, pqSize, actionTop, nextOrderId);
        } else if (choice == 2) {
            menuShowJournal(journal, pqSize);
        } else if (choice == 3) {
            menuGiveToMaster(pqHead, pqSize, curMaster);
        } else if (choice == 4) {
            menuFinishRepair(journal, curMaster, masterCount);
        } else if (choice == 5) {
            menuDeleteOrder(journal, pqHead, pqSize, actionTop);
        } else if (choice == 6) {
            menuUndo(journal, pqHead, pqSize, actionTop);
        } else if (choice == 7) {
            menuReport(journal, curMaster);
        } else if (choice == 8) {
            menuReverseJournal(journal);
        } else {
            cout << "Помилка: пункту " << choice << " немає в меню.\n";
        }
    }

    freeAllMemory(journal, pqHead, pqSize, actionTop, curMaster, masterCount);
    return 0;
}