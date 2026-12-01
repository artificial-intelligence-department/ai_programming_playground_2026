#include <iostream>
#include <cstring>
#include <iomanip>
#include <cstdio>
#include <cctype>

using namespace std;

enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionType { ADD, DELETE };

union DeviceInfo {
    int imei;
    char serial[12];
    int inches;
};

struct Client {
    char name[16];
    char phone[11];
};

struct Date {
    int day;
    int month;
    int year;
};

struct Money {
    int hrn;
    int kop;
};

long long toKop (const Money &m) {
    return (long long)m.hrn*100 + m.kop;
}

Money fromKop(long long totalKop) {
    Money res;
    res.hrn = (int)(totalKop / 100);
    res.kop = (int)(totalKop % 100);
    return res; 
}

Money operator+(const Money& a, const Money& b) {
    return fromKop(toKop(a) + toKop(b));
}

Money operator-(const Money& a, const Money& b) {
    return fromKop(toKop(a) - toKop(b));
}

Money operator*(const Money& a,int mult) {
    return fromKop(toKop(a) * mult);
}

bool operator<(const Money& a, const Money& b) {
    return toKop(a) < toKop(b);
}

ostream& operator<<(ostream& os, const Money& m) {
    os << m.hrn << '.' << setw(2) << setfill('0') << m.kop << setfill(' ');
    return os;
}

struct Order{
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

struct QNode {
    Order* order;
    QNode* next;
};

struct Master {
    char name[24];
    int completedCount;
    Money revenue;
    Master* next;
};

struct Action {
    ActionType type;
    Order orderCopy;
    Action* next;
};

struct NumNode {
    long long valKop;
    bool isWhole;
    NumNode* next;
};

void pushNum(NumNode*& top, long long val, bool isWhole) {
    top = new NumNode{val, isWhole, top};
}

bool popNum(NumNode*& top, long long& outVal, bool& outWhole) {
    if (!top) return false;
    NumNode* tmp = top;
    outVal = tmp->valKop;
    outWhole = tmp->isWhole;
    top = top->next;
    delete tmp;
    return true;
}

void clearNumStack(NumNode*& top) {
    while (top) {
        NumNode* tmp = top;
        top = top->next;
        delete tmp;
    }
}

bool parseMoneyToken(const char* tok, long long& outKop, bool& outWhole) {
    int len = strlen(tok);
    if (len == 0) return false;

    const char* dot = strchr(tok, '.');
    if (!dot) {
        
        if (len > 6) return false;
        for (int i = 0; i < len; i++) {
            if (!isdigit((unsigned char)tok[i])) return false;
        }
        long long hrn = 0;
        for (int i = 0; i < len; i++) hrn = hrn * 10 + (tok[i] - '0');
        outKop = hrn * 100;
        outWhole = true;
        return true;
    } else {
        
        int intLen = dot - tok;
        int fracLen = len - intLen - 1;
        if (intLen < 1 || intLen > 6 || fracLen < 1 || fracLen > 2) return false;

        for (int i = 0; i < intLen; i++) {
            if (!isdigit((unsigned char)tok[i])) return false;
        }
        for (int i = 0; i < fracLen; i++) {
            if (!isdigit((unsigned char)dot[1 + i])) return false;
        }

        long long hrn = 0;
        for (int i = 0; i < intLen; i++) hrn = hrn * 10 + (tok[i] - '0');
        
        int kop = (dot[1] - '0') * 10;
        if (fracLen == 2) kop += (dot[2] - '0');

        outKop = hrn * 100 + kop;
        outWhole = false;
        return true;
    }
}

bool evalRPN(const char* expr, Money& res) {
    const long long MAX_KOP = 10000000LL; // 100000.00 грн
    char buf[256];
    strncpy(buf, expr, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';

    NumNode* stack = nullptr;
    char* tok = strtok(buf, " ");
    if (!tok) {
        cout << "Помилка у виразі: порожній вираз.\n";
        return false;
    }

    while (tok != nullptr) {
        if (strcmp(tok, "+") == 0 || strcmp(tok, "-") == 0 || strcmp(tok, "*") == 0) {
            long long b, a;
            bool bWhole, aWhole;
            if (!popNum(stack, b, bWhole) || !popNum(stack, a, aWhole)) {
                cout << "Помилка у виразі: для операції «" << tok << "» бракує чисел.\n";
                clearNumStack(stack);
                return false;
            }

            long long stepRes = 0;
            if (tok[0] == '+') {
                stepRes = a + b;
            } else if (tok[0] == '-') {
                stepRes = a - b;
                if (stepRes < 0) {
                    cout << "Помилка у виразі: проміжний результат від'ємний.\n";
                    clearNumStack(stack);
                    return false;
                }
            } else if (tok[0] == '*') {
                
                long long mult = b / 100;
                if (!bWhole || mult < 1 || mult > 100) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                    clearNumStack(stack);
                    return false;
                }
                stepRes = a * mult;
            }

            if (stepRes > MAX_KOP) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                clearNumStack(stack);
                return false;
            }
            pushNum(stack, stepRes, false);
        } else {
            long long valKop;
            bool isWhole;
            if (!parseMoneyToken(tok, valKop, isWhole)) {
                cout << "Помилка у виразі: «" << tok << "» не є числом або операцією.\n";
                clearNumStack(stack);
                return false;
            }
            if (valKop > MAX_KOP) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                clearNumStack(stack);
                return false;
            }
            pushNum(stack, valKop, isWhole);
        }
        tok = strtok(nullptr, " ");
    }

    long long finalKop;
    bool dummy;
    popNum(stack, finalKop, dummy);

   if (stack != nullptr) {
        int count = 1;
        for (NumNode* p = stack; p != nullptr; p = p->next) count++;
        cout << "Помилка у виразі: у стеку залишилось чисел: " << count << ", а має бути одне.\n";
        clearNumStack(stack);
        return false;
    }

    if (finalKop == 0) {
        cout << "Помилка у виразі: вартість не може дорівнювати 0.00 грн.\n";
        return false;
    }

    res = fromKop(finalKop);
    return true;
}

bool isValidClientName(const char* s) {
    int len = strlen(s);
    if (len < 1 || len > 15) return false;
    for (int i = 0; i < len; i++) {
        if (!isalpha((unsigned char)s[i])) return false;
    }
    return true;
}

bool isValidPhone(const char* s) {
    if (strlen(s) != 10 || s[0] != '0') return false;
    for (int i = 0; i < 10; i++) {
        if (!isdigit((unsigned char)s[i])) return false;
    }
    return true;
}

bool isLeapYear(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

bool isValidDate(const char* s, Date& outDate) {
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit((unsigned char)s[i])) return false;
    }

    int d = (s[0] - '0') * 10 + (s[1] - '0');
    int m = (s[3] - '0') * 10 + (s[4] - '0');
    int y = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');

    if (y < 2000 || y > 2099) return false;
    if (m < 1 || m > 12 || d < 1) return false;

    int daysInMonth[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (isLeapYear(y)) daysInMonth[2] = 29;

    if (d > daysInMonth[m]) return false;

    outDate = {d, m, y};
    return true;
}

bool parseChoice123(const char* s, int& outVal) {
    if (strlen(s) != 1 || s[0] < '1' || s[0] > '3') return false;
    outVal = s[0] - '0';
    return true;
}

bool isValidIMEI(const char* s, int& outImei) {
    if (strlen(s) != 6) return false;
    int val = 0;
    for (int i = 0; i < 6; i++) {
        if (!isdigit((unsigned char)s[i])) return false;
        val = val * 10 + (s[i] - '0');
    }
    outImei = val;
    return true;
}

bool isValidSerial(const char* s) {
    int len = strlen(s);
    if (len < 1 || len > 11) return false;
    for (int i = 0; i < len; i++) {
        unsigned char c = (unsigned char)s[i];
        if (!isupper(c) && !isdigit(c)) return false;
    }
    return true;
}

bool isValidInches(const char* s, int& outInches) {
    int len = strlen(s);
    if (len < 2 || len > 3) return false;
    int val = 0;
    for (int i = 0; i < len; i++) {
        if (!isdigit((unsigned char)s[i])) return false;
        val = val * 10 + (s[i] - '0');
    }
    if (val < 19 || val > 100) return false;
    outInches = val;
    return true;
}

void appendOrder(OrderList& list, const Order& order) {
    OrderNode* node = new OrderNode{order, list.tail, nullptr};
    if (list.tail) {
        list.tail->next = node;
    } else {
        list.head = node;
    }
    list.tail = node;
    list.size++;
}

void pushQueue(QNode*& head, Order* orderPtr) {
    QNode* node = new QNode{orderPtr, nullptr};
    if (!head || orderPtr->priority > head->order->priority) {
        node->next = head;
        head = node;
        return;
    }
    QNode* curr = head;
    
    while (curr->next && curr->next->order->priority >= orderPtr->priority) {
        curr = curr->next;
    }
    node->next = curr->next;
    curr->next = node;
}

int getQueueSize(const QNode* head) {
    int cnt = 0;
    for (const QNode* p = head; p; p = p->next) cnt++;
    return cnt;
}

void pushAction(Action*& top, ActionType type, const Order& order) {
    top = new Action{type, order, top};
}

bool isValidPriority(const char* str, int& outPriority) {
    if (strlen(str) != 1) {
        return false;
    }
    if (str[0] < '1' || str[0] > '3') {
        return false;
    }
    outPriority = str[0] - '0'; // перетворюємо символ '1'..'3' у число 1..3
    return true;
}

void addOrder(OrderList& journal, QNode*& queueHead, Action*& actionTop, int& nextId) {
    Order ord;
    char buf[256];

    cout << "Ім'я клієнта: ";
    cin.getline(buf, sizeof(buf));
    if (!isValidClientName(buf)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return;
    }
    strcpy(ord.client.name, buf);

    cout << "Телефон (10 цифр): ";
    cin.getline(buf, sizeof(buf));
    if (!isValidPhone(buf)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return;
    }
    strcpy(ord.client.phone, buf);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    cin.getline(buf, sizeof(buf));
    if (!isValidDate(buf, ord.date)) {
        cout << "Помилка: некоректна дата.\n";
        return;
    }
    
    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    cin.getline(buf, sizeof(buf));
    int typeInt;
    if (!parseChoice123(buf, typeInt)) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";
        return;
    }
    ord.type = (DeviceType)typeInt;

    if (ord.type == DeviceType::PHONE) {
        cout << "Останні 6 цифр IMEI: ";
        cin.getline(buf, sizeof(buf));
        if (!isValidIMEI(buf, ord.info.imei)) {
            cout << "Помилка: потрібно рівно 6 цифр.\n";
            return;
        }
    } else if (ord.type == DeviceType::LAPTOP) {
        cout << "Серійний номер: ";
        cin.getline(buf, sizeof(buf));
        if (!isValidSerial(buf)) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер або цифр.\n";
            return;
        }
        strcpy(ord.info.serial, buf);
    } else {
        cout << "Діагональ (дюймів): ";
        cin.getline(buf, sizeof(buf));
        if (!isValidInches(buf, ord.info.inches)) {
            cout << "Помилка: діагональ має бути від 19 до 100 дюймів.\n";
            return;
        }
    }

    cout << "Опис несправності: ";
    cin.getline(buf, sizeof(buf));
    int probLen = strlen(buf);
    if (probLen < 1 || probLen > 80) {
        cout << "Помилка: опис несправності має містити від 1 до 80 байтів.\n";
        return;
    }
    strcpy(ord.problem, buf);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    cin.getline(buf, sizeof(buf));
    if (!parseChoice123(buf, ord.priority)) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return;
    }
 
    cout << "Вартість (обернений польський запис): ";
    cin.getline(buf, sizeof(buf));
    if (!evalRPN(buf, ord.price)) {
        return; 
    }

    ord.id = nextId++;
    ord.status = Status::WAITING;
    ord.masterName[0] = '\0';

    appendOrder(journal, ord);
    pushQueue(queueHead, &journal.tail->data);
    pushAction(actionTop, ActionType::ADD, ord);

    cout << "Замовлення №" << ord.id << " додано: вартість "
         << ord.price << " грн, у черзі на ремонт: " << getQueueSize(queueHead) << ".\n";
}

bool initMasters(Master*& currentMaster) {
    char buf[256];
    cout << "Кількість майстрів (від 1 до 5): ";
    if (!cin.getline(buf, sizeof(buf))) return false;

    if (strlen(buf) != 1 || buf[0] < '1' || buf[0] > '5') {
        cout << "Помилка: кількість майстрів має бути від 1 до 5.\n";
        return false;
    }
    int n = buf[0] - '0';

    cout << "Імена майстрів через пробіл: ";
    if (!cin.getline(buf, sizeof(buf))) return false;

    char names[5][24];
    int count = 0;
    char* tok = strtok(buf, " ");

    while (tok != nullptr) {
        if (count >= n) {
            cout << "Помилка: кількість імен має дорівнювати " << n
                 << ", кожне ім'я з латинських літер, до 23 символів.\n";
            return false;
        }
        int len = strlen(tok);
        if (len < 1 || len > 23) {
            cout << "Помилка: кількість імен має дорівнювати " << n
                 << ", кожне ім'я з латинських літер, до 23 символів.\n";
            return false;
        }
        for (int i = 0; i < len; i++) {
            if (!isalpha((unsigned char)tok[i])) {
                cout << "Помилка: кількість імен має дорівнювати " << n
                     << ", кожне ім'я з латинських літер, до 23 символів.\n";
                return false;
            }
        }
        for (int i = 0; i < count; i++) {
            if (strcmp(names[i], tok) == 0) {
                cout << "Помилка: імена майстрів не повинні повторюватися.\n";
                return false;
            }
        }
        strcpy(names[count++], tok);
        tok = strtok(nullptr, " ");
    }

    if (count != n) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів.\n";
        return false;
    }

    // будуємо кільцевий список
    Master* head = nullptr;
    Master* tail = nullptr;
    for (int i = 0; i < n; i++) {
        Master* node = new Master;
        strcpy(node->name, names[i]);
        node->completedCount = 0;
        node->revenue = {0, 0};
        node->next = nullptr;

        if (!head) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }
    tail->next = head;      // замикаємо кільце
    currentMaster = head;   // першим отримає замовлення перший введений майстер
    return true;
}

ostream& operator<<(ostream& os, const Order& o) {
    char dateStr[16];
    sprintf(dateStr, "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);

    const char* typeStr = (o.type == DeviceType::PHONE) ? "PHONE" :
                          (o.type == DeviceType::LAPTOP) ? "LAPTOP" : "TV";

    char detailsStr[24];
    if (o.type == DeviceType::PHONE) {
        sprintf(detailsStr, "IMEI %06d", o.info.imei);
    } else if (o.type == DeviceType::LAPTOP) {
        sprintf(detailsStr, "SN %s", o.info.serial);
    } else {
        sprintf(detailsStr, "%d inch", o.info.inches);
    }

    const char* statusStr = (o.status == Status::WAITING) ? "WAITING" :
                            (o.status == Status::REPAIR)  ? "REPAIR"  : "DONE";

    char priceStr[24];
    sprintf(priceStr, "%d.%02d", o.price.hrn, o.price.kop);

    os << "| " << right << setw(3) << o.id << " | "
       << left << setw(15) << o.client.name << " | "
       << left << setw(10) << o.client.phone << " | "
       << left << setw(10) << dateStr << " | "
       << left << setw(6) << typeStr << " | "
       << left << setw(14) << detailsStr << " | "
       << right << setw(2) << o.priority << " | "
       << left << setw(7) << statusStr << " | "
       << right << setw(9) << priceStr << " |";
    return os;
}

void printJournal(const OrderList& journal, const QNode* queueHead) {
    if (journal.head == nullptr) {
        cout << "Журнал замовлень порожній.\n";
        return;
    }

    const char* line = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << line << "\n";
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n";
    cout << line << "\n";

    for (OrderNode* curr = journal.head; curr != nullptr; curr = curr->next) {
        cout << curr->data << "\n";
    }

    cout << line << "\n";
    cout << "Усього замовлень: " << journal.size << ", у черзі на ремонт: " << getQueueSize(queueHead) << "\n";
}

Order* popQueue(QNode*& head) {
    if (!head) return nullptr;
    QNode* tmp = head;
    Order* ord = tmp->order;
    head = head->next;
    delete tmp;
    return ord;
}

void assignOrderToMaster(QNode*& queueHead, Master*& currentMaster) {
    Order* ord = popQueue(queueHead);
    if (!ord) {
        cout << "Черга на ремонт порожня.\n";
        return;
    }

    ord->status = Status::REPAIR;
    strcpy(ord->masterName, currentMaster->name);

    cout << "Замовлення №" << ord->id << " (пріоритет " << ord->priority
         << ") передано майстру " << currentMaster->name << ".\n";
    cout << "Несправність: " << ord->problem << "\n";
    cout << "У черзі залишилось: " << getQueueSize(queueHead) << "\n";

    currentMaster = currentMaster->next;
}

bool parseInt(const char* s, int& outVal) {
    int len = strlen(s);
    if (len == 0) return false;
    int start = (s[0] == '-') ? 1 : 0;
    if (start == 1 && len == 1) return false;
    for (int i = start; i < len; i++) {
        if (!isdigit((unsigned char)s[i])) return false;
    }
    // перетворення з контролем переповнення
    long long val = 0;
    for (int i = start; i < len; i++) {
        val = val * 10 + (s[i] - '0');
        if (val > 2000000000LL) return false;
    }
    outVal = (start == 1) ? -(int)val : (int)val;
    return true;
}

// обов'язкова функція пошуку за номером
OrderNode* findById(const OrderList& list, int id) {
    for (OrderNode* curr = list.head; curr != nullptr; curr = curr->next) {
        if (curr->data.id == id) return curr;
    }
    return nullptr;
}

void removeOrderNode(OrderList& journal, OrderNode* target) {
    if (!target) return;

    if (target->prev) {
        target->prev->next = target->next;
    } else {
        journal.head = target->next;
    }

    if (target->next) {
        target->next->prev = target->prev;
    } else {
        journal.tail = target->prev;
    }

    delete target;
    journal.size--;
}

void removeFromQueue(QNode*& head, const Order* targetOrder) {
    if (!head || !targetOrder) return;

    if (head->order == targetOrder) {
        QNode* temp = head;
        head = head->next;
        delete temp;
        return;
    }

    QNode* curr = head;
    while (curr->next != nullptr) {
        if (curr->next->order == targetOrder) {
            QNode* temp = curr->next;
            curr->next = temp->next;
            delete temp;
            return;
        }
        curr = curr->next;
    }
}

bool popAction(Action*& top, ActionType& outType, Order& outOrder) {
    if (top == nullptr) return false;
    Action* temp = top;
    outType = temp->type;
    outOrder = temp->orderCopy;
    top = top->next;
    delete temp;
    return true;
}

void undoLastAction(OrderList& journal, QNode*& queueHead, Action*& actionTop) {
    ActionType type;
    Order savedOrder;

    if (!popAction(actionTop, type, savedOrder)) {
        cout << "Немає дій для скасування.\n";
        return;
    }

    if (type == ActionType::ADD) {
        OrderNode* node = findById(journal, savedOrder.id);

        if (node == nullptr || node->data.status != Status::WAITING) {
            cout << "Додавання замовлення №" << savedOrder.id
                 << " скасувати неможливо: його вже передано майстру.\n";
            return;
        }

        removeFromQueue(queueHead, &node->data);
        removeOrderNode(journal, node);

        cout << "Скасовано додавання замовлення №" << savedOrder.id << ".\n";
    } else if (type == ActionType::DELETE) {
        appendOrder(journal, savedOrder);
        pushQueue(queueHead, &journal.tail->data);

        cout << "Скасовано видалення замовлення №" << savedOrder.id
             << ": його повернуто в кінець журналу і в чергу.\n";
    }
}

void completeRepair(OrderList& journal, Master* currentMaster) {
    char buf[64];
    cout << "Номер замовлення: ";
    cin.getline(buf, sizeof(buf));

    int id;
    if (!parseInt(buf, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return;
    }

    OrderNode* node = findById(journal, id);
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

    if (currentMaster) {
        Master* m = currentMaster;
        do {
            if (strcmp(m->name, node->data.masterName) == 0) {
                m->completedCount++;
                m->revenue = m->revenue + node->data.price; // оператор + для Money
                cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name
                     << ": виконано " << m->completedCount
                     << ", виручка " << m->revenue << " грн.\n";
                break;
            }
            m = m->next;
        } while (m != currentMaster);
    }
}

// пункт 5
void deleteOrder(OrderList& journal, QNode*& queueHead, Action*& actionTop) {
    char buf[64];
    cout << "Номер замовлення: ";
    cin.getline(buf, sizeof(buf));

    int id;
    if (!parseInt(buf, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return;
    }

    OrderNode* node = findById(journal, id);
    if (!node) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    if (node->data.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return;
    }

    // зберігаємо копію в стек дій перед видаленням
    pushAction(actionTop, ActionType::DELETE, node->data);

    // вилучаємо з черги та з журналу
    removeFromQueue(queueHead, &node->data);
    removeOrderNode(journal, node);

    cout << "Замовлення №" << id << " видалено. У журналі: " << journal.size
         << ", у черзі: " << getQueueSize(queueHead) << ".\n";
}

// розвернути журнал на місці
void reverseJournal(OrderList& journal) {
    if (journal.head == nullptr) {
        cout << "Журнал порожній.\n";
        return;
    }

    OrderNode* curr = journal.head;
    while (curr != nullptr) {
        // міняємо місцями prev і next у кожному вузлі
        OrderNode* tmp = curr->prev;
        curr->prev = curr->next;
        curr->next = tmp;
        // оскільки ми щойно поміняли вказівники, рухаємося вперед через старий next (тепер це prev)
        curr = curr->prev;
    }

    // міняємо місцями head і tail
    OrderNode* tmpHead = journal.head;
    journal.head = journal.tail;
    journal.tail = tmpHead;

    cout << "Журнал розвернуто: тепер першим іде замовлення №" << journal.head->data.id << ", останнім №" << journal.tail->data.id << ".\n";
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

void sortOrderPointers(Order** arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++) {
            bool higherPrice = (arr[best]->price < arr[j]->price);
            bool samePriceLowerId = !(arr[best]->price < arr[j]->price) &&
                                    !(arr[j]->price < arr[best]->price) &&
                                    (arr[j]->id < arr[best]->id);
            if (higherPrice || samePriceLowerId) {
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

void printReport(const OrderList& journal, const Master* currentMaster) {
    if (journal.size == 0) {
        cout << "Журнал порожній.\n";
    } else {
        Order** arr = new Order*[journal.size];
        int idx = 0;
        for (OrderNode* p = journal.head; p != nullptr; p = p->next) {
            arr[idx++] = &p->data;
        }

        sortOrderPointers(arr, journal.size);

        cout << "Замовлення за вартістю:\n";
        for (int i = 0; i < journal.size; i++) {
            const char* st = (arr[i]->status == Status::WAITING) ? "WAITING" :
                             (arr[i]->status == Status::REPAIR)  ? "REPAIR"  : "DONE";
            char priceStr[24];
            sprintf(priceStr, "%d.%02d", arr[i]->price.hrn, arr[i]->price.kop);

            cout << "№" << left << setw(4) << arr[i]->id << " "
                 << right << setw(9) << priceStr << " грн  "
                 << st << "\n";
        }

        Money diff = arr[0]->price - arr[journal.size - 1]->price;
        cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн\n";

        delete[] arr;

        Money totalRev = revenue(journal.head);
        cout << "Виручка за завершеними ремонтами: " << totalRev << " грн\n";
    }

    cout << "Майстри, починаючи з наступного в черзі:\n";
    if (currentMaster) {
        const Master* m = currentMaster;
        do {
            cout << left << setw(12) << m->name
                 << " виконано: " << m->completedCount
                 << ", виручка: " << m->revenue << " грн\n";
            m = m->next;
        } while (m != currentMaster);
    }
}

void freeQueue(QNode*& head) {
    while (head) {
        QNode* tmp = head;
        head = head->next;
        delete tmp;
    }
}

void freeJournal(OrderList& journal) {
    OrderNode* curr = journal.head;
    while (curr) {
        OrderNode* tmp = curr;
        curr = curr->next;
        delete tmp;
    }
    journal.head = journal.tail = nullptr;
    journal.size = 0;
}

void freeActions(Action*& top) {
    while (top) {
        Action* tmp = top;
        top = top->next;
        delete tmp;
    }
}

void freeMasters(Master*& currentMaster) {
    if (!currentMaster) return;
    Master* curr = currentMaster->next;
    while (curr != currentMaster) {
        Master* tmp = curr;
        curr = curr->next;
        delete tmp;
    }
    delete currentMaster;
    currentMaster = nullptr;
}

void printMenu() {
    cout << "\nМеню:\n"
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

int main() {
    OrderList journal = {nullptr, nullptr, 0};
    QNode* queueHead = nullptr;
    Master* currentMaster = nullptr;
    Action* actionTop = nullptr;
    int nextOrderId = 101;

    if (!initMasters(currentMaster)) {
        return 0;
    }

    char choiceBuf[64];
    while (true) {
        printMenu();
        cout << "Ваш вибір: ";

        if (!cin.getline(choiceBuf, sizeof(choiceBuf))) {
            break;
        }

        int choice = -1;
        if (!parseInt(choiceBuf, choice)) {
            cout << "Помилка: введіть номер пункту меню.\n";
            continue;
        }

        if (choice == 0) {
            break;
        }

        switch (choice) {
            case 1:
                addOrder(journal, queueHead, actionTop, nextOrderId);
                break;
            case 2:
                printJournal(journal, queueHead);
                break;
            case 3:
                assignOrderToMaster(queueHead, currentMaster);
                break;
            case 4:
                completeRepair(journal, currentMaster);
                break;
            case 5:
                deleteOrder(journal, queueHead, actionTop);
                break;
            case 6:
                undoLastAction(journal, queueHead, actionTop);
                break;
            case 7:
                printReport(journal, currentMaster);
                break;
            case 8:
                reverseJournal(journal);
                break;
            default:
                cout << "Помилка: пункту " << choice << " немає в меню.\n";
                break;
        }
    }

    // звільнення всієї динамічної пам'яті перед завершенням
    freeQueue(queueHead);
    freeJournal(journal);
    freeActions(actionTop);
    freeMasters(currentMaster);

    return 0;
}