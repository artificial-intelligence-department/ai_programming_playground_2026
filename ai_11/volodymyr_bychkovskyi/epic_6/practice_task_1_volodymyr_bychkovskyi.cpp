/*
Назва: Сервісний центр: черга ремонтів
Автор: Бичковський Володимир
Група: ШІ-11
*/
#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionType { ADD, DELETE };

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
    char masterName[24];
};

struct OrderNode {
    Order data;
    OrderNode* prev;
    OrderNode* next;
};

struct OrderList {
    OrderNode* head = nullptr;
    OrderNode* tail = nullptr;
    int size = 0;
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

bool readLine(char* buffer, int maxSize) {
    if (!cin.getline(buffer, maxSize)) {
        if (cin.eof()) return false;
        cin.clear();
        char ch;
        while (cin.get(ch) && ch != '\n') {}
        buffer[0] = '\0';
    }
    return true;
}

bool parseInt(const char* str, int& result) {
    int i = 0;
    while (str[i] != '\0' && isspace(static_cast<unsigned char>(str[i]))) {
        i++;
    }
    if (str[i] == '\0') return false;

    int sign = 1;
    if (str[i] == '-' || str[i] == '+') {
        if (str[i] == '-') sign = -1;
        i++;
    }
    if (!isdigit(static_cast<unsigned char>(str[i]))) return false;

    long long val = 0;
    while (str[i] != '\0' && isdigit(static_cast<unsigned char>(str[i]))) {
        val = val * 10 + (str[i] - '0');
        if (val > 2147483647LL) return false;
        i++;
    }

    while (str[i] != '\0' && isspace(static_cast<unsigned char>(str[i]))) {
        i++;
    }
    if (str[i] != '\0') return false;

    result = static_cast<int>(val * sign);
    return true;
}

bool isLatinWord(const char* word, int maxLen) {
    int len = static_cast<int>(strlen(word));
    if (len < 1 || len > maxLen) return false;
    for (int i = 0; i < len; i++) {
        unsigned char c = static_cast<unsigned char>(word[i]);
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))) {
            return false;
        }
    }
    return true;
}

Master* initMasters() {
    char line[256];
    int n = 0;

    cout << "Кількість майстрів (від 1 до 5): ";
    if (!readLine(line, sizeof(line)) || !parseInt(line, n) || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5.\n";
        return nullptr;
    }

    cout << "Імена майстрів через пробіл: ";
    if (!readLine(line, sizeof(line))) {
        cout << "Помилка: не вдалося зчитати імена майстрів.\n";
        return nullptr;
    }

    char names[5][24];
    int count = 0;
    int i = 0;

    while (line[i] != '\0') {
        while (line[i] == ' ') i++;
        if (line[i] == '\0') break;

        char token[256];
        int t = 0;
        while (line[i] != '\0' && line[i] != ' ' && t < 255) {
            token[t++] = line[i++];
        }
        token[t] = '\0';

        if (!isLatinWord(token, 23)) {
            cout << "Помилка: кількість імен має дорівнювати " << n
                 << ", кожне ім'я з латинських літер, до 23 символів.\n";
            return nullptr;
        }

        if (count >= n) {
            cout << "Помилка: кількість імен має дорівнювати " << n
                 << ", кожне ім'я з латинських літер, до 23 символів.\n";
            return nullptr;
        }

        strcpy(names[count], token);
        count++;
    }

    if (count != n) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів.\n";
        return nullptr;
    }

    for (int a = 0; a < n; ++a) {
        for (int b = a + 1; b < n; ++b) {
            if (strcmp(names[a], names[b]) == 0) {
                cout << "Помилка: імена майстрів не повинні повторюватися.\n";
                return nullptr;
            }
        }
    }

    Master* head = nullptr;
    Master* tail = nullptr;
    for (int k = 0; k < n; k++) {
        Master* node = new Master;
        strcpy(node->name, names[k]);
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
    tail->next = head;
    return head;
}

void freeMasters(Master*& current) {
    if (!current) return;
    Master* start = current;
    Master* p = current->next;
    while (p != start) {
        Master* nextNode = p->next;
        delete p;
        p = nextNode;
    }
    delete start;
    current = nullptr;
}

OrderNode* appendOrder(OrderList& list, const Order& ord) {
    OrderNode* node = new OrderNode{ord, list.tail, nullptr};
    if (!list.head) {
        list.head = list.tail = node;
    } else {
        list.tail->next = node;
        list.tail = node;
    }
    list.size++;
    return node;
}

// Вставка в чергу за пріоритетом (від 3 до 1; рівні — у порядку надходження)
void enqueueOrder(QNode*& queueHead, Order* ord) {
    QNode* qNode = new QNode{ord, nullptr};
    if (!queueHead || ord->priority > queueHead->order->priority) {
        qNode->next = queueHead;
        queueHead = qNode;
        return;
    }
    QNode* curr = queueHead;
    while (curr->next && curr->next->order->priority >= ord->priority) {
        curr = curr->next;
    }
    qNode->next = curr->next;
    curr->next = qNode;
}

void pushUndo(Action*& undoStack, ActionType type, const Order& ord) {
    Action* act = new Action{type, ord, undoStack};
    undoStack = act;
}

const long long MAX_KOP = 10000000LL;

struct NumNode {
    Money value;
    NumNode* next;
};

long long toKop(const Money& m) {
    return static_cast<long long>(m.hrn) * 100 + m.kop;
}

Money fromKop(long long totalKop) {
    return { static_cast<int>(totalKop / 100), static_cast<int>(totalKop % 100) };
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
    return os << m.hrn << '.' << setw(2) << setfill('0') << m.kop << setfill(' ');
}
const char* deviceTypeName(DeviceType type) {
    switch (type) {
        case DeviceType::PHONE:  return "PHONE";
        case DeviceType::LAPTOP: return "LAPTOP";
        case DeviceType::TV:     return "TV";
    }
    return "";
}

const char* statusName(Status status) {
    switch (status) {
        case Status::WAITING: return "WAITING";
        case Status::REPAIR:  return "REPAIR";
        case Status::DONE:    return "DONE";
    }
    return "";
}

ostream& operator<<(ostream& os, const Order& order) {
    char dateBuf[16];
    snprintf(dateBuf, sizeof(dateBuf), "%02d.%02d.%04d", order.date.day, order.date.month, order.date.year);

    char detailsBuf[24];
    switch (order.type) {
        case DeviceType::PHONE:
            snprintf(detailsBuf, sizeof(detailsBuf), "IMEI %06d", order.info.imei);
            break;
        case DeviceType::LAPTOP:
            snprintf(detailsBuf, sizeof(detailsBuf), "SN %s", order.info.serial);
            break;
        case DeviceType::TV:
            snprintf(detailsBuf, sizeof(detailsBuf), "%d inch", order.info.inches);
            break;
    }

    char priceBuf[16];
    snprintf(priceBuf, sizeof(priceBuf), "%d.%02d", order.price.hrn, order.price.kop);

    return os << "| " << right << setw(3) << order.id
              << " | " << left << setw(15) << order.client.name
              << " | " << setw(10) << order.client.phone
              << " | " << setw(10) << dateBuf
              << " | " << setw(6) << deviceTypeName(order.type)
              << " | " << setw(14) << detailsBuf
              << " | " << right << setw(2) << order.priority
              << " | " << left << setw(7) << statusName(order.status)
              << " | " << right << setw(9) << priceBuf
              << " |" << left;
}

bool isAllDigits(const char* str, int requiredLen) {
    if (static_cast<int>(strlen(str)) != requiredLen) return false;
    for (int i = 0; i < requiredLen; i++) {
        if (!isdigit(static_cast<unsigned char>(str[i]))) return false;
    }
    return true;
}

bool isValidPhone(const char* phone) {
    return isAllDigits(phone, 10) && phone[0] == '0';
}

bool isValidSerial(const char* serial) {
    int len = static_cast<int>(strlen(serial));
    if (len < 1 || len > 11) return false;
    for (int i = 0; i < len; i++) {
        unsigned char c = static_cast<unsigned char>(serial[i]);
        if (!((c >= 'A' && c <= 'Z') || isdigit(c))) {
            return false;
        }
    }
    return true;
}

int daysInMonth(int month, int year) {
    const int days[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    bool isLeap = (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
    if (month == 2 && isLeap) return 29;
    return days[month - 1];
}

bool parseDate(const char* str, Date& date) {
    if (strlen(str) != 10 || str[2] != '.' || str[5] != '.') return false;
    for (int i = 0; i < 10; i++) {
        if (i != 2 && i != 5 && !isdigit(static_cast<unsigned char>(str[i]))) {
            return false;
        }
    }
    int day = (str[0] - '0') * 10 + (str[1] - '0');
    int month = (str[3] - '0') * 10 + (str[4] - '0');
    int year = (str[6] - '0') * 1000 + (str[7] - '0') * 100 + (str[8] - '0') * 10 + (str[9] - '0');

    if (year < 2000 || year > 2099 || month < 1 || month > 12) return false;
    if (day < 1 || day > daysInMonth(month, year)) return false;

    date = { day, month, year };
    return true;
}

void pushNum(NumNode*& top, const Money& val) {
    top = new NumNode{ val, top };
}

bool popNum(NumNode*& top, Money& val) {
    if (!top) return false;
    NumNode* tmp = top;
    val = tmp->value;
    top = tmp->next;
    delete tmp;
    return true;
}

void clearNum(NumNode*& top) {
    while (top) {
        NumNode* tmp = top;
        top = top->next;
        delete tmp;
    }
}

int countNum(const NumNode* top) {
    int count = 0;
    for (const NumNode* p = top; p != nullptr; p = p->next) {
        count++;
    }
    return count;
}

bool parseMoney(const char* token, Money& out) {
    int hrn = 0;
    int kop = 0;
    int i = 0;
    int intDigits = 0;

    while (isdigit(static_cast<unsigned char>(token[i]))) {
        hrn = hrn * 10 + (token[i] - '0');
        i++;
        intDigits++;
        if (intDigits > 6) return false;
    }
    if (intDigits < 1) return false;

    if (token[i] == '.') {
        i++;
        int fracDigits = 0;
        while (isdigit(static_cast<unsigned char>(token[i]))) {
            kop = kop * 10 + (token[i] - '0');
            i++;
            fracDigits++;
            if (fracDigits > 2) return false;
        }
        if (fracDigits < 1) return false;
        if (fracDigits == 1) kop *= 10;
    }

    if (token[i] != '\0') return false;

    out = { hrn, kop };
    return true;
}

bool evalRPN(const char* expr, Money& res) {
    if (strlen(expr) >= 256) {
        cout << "Помилка у виразі: занадто довгий вираз.\n";
        return false;
    }
    char buf[256];
    strcpy(buf, expr);

    NumNode* stack = nullptr;
    int tokens = 0;

    for (char* token = strtok(buf, " "); token != nullptr; token = strtok(nullptr, " ")) {
        tokens++;
        Money val;
        bool isOp = (strlen(token) == 1 && (token[0] == '+' || token[0] == '-' || token[0] == '*'));

        if (isOp) {
            Money a, b;
            if (!popNum(stack, b) || !popNum(stack, a)) {
                cout << "Помилка у виразі: для операції «" << token[0] << "» бракує чисел.\n";
                clearNum(stack);
                return false;
            }
            if (token[0] == '+') {
                val = a + b;
            } else if (token[0] == '-') {
                if (a < b) {
                    cout << "Помилка у виразі: проміжний результат від'ємний.\n";
                    clearNum(stack);
                    return false;
                }
                val = a - b;
            } else {
                if (b.kop != 0 || b.hrn < 1 || b.hrn > 100) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                    clearNum(stack);
                    return false;
                }
                val = a * b.hrn;
            }
        } else if (!parseMoney(token, val)) {
            cout << "Помилка у виразі: «" << token << "» не є числом або операцією.\n";
            clearNum(stack);
            return false;
        }

        if (toKop(val) > MAX_KOP) {
            cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
            clearNum(stack);
            return false;
        }
        pushNum(stack, val);
    }

    if (tokens == 0) {
        cout << "Помилка у виразі: порожній вираз.\n";
        return false;
    }
    int left = countNum(stack);
    if (left != 1) {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << left << ", а має бути одне.\n";
        clearNum(stack);
        return false;
    }

    popNum(stack, res);
    if (toKop(res) == 0) {
        cout << "Помилка у виразі: кінцевий результат не може дорівнювати 0.00 грн.\n";
        return false;
    }
    return true;
}

int queueLength(const QNode* queueHead) {
    int count = 0;
    for (const QNode* p = queueHead; p != nullptr; p = p->next) {
        count++;
    }
    return count;
}

void addOrder(OrderList& list, QNode*& queueHead, Action*& undoStack, int& nextId) {
    Order order;
    char line[256];

    cout << "Ім'я клієнта: ";
    if (!readLine(line, sizeof(line))) return;
    if (!isLatinWord(line, 15)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return;
    }
    strcpy(order.client.name, line);

    cout << "Телефон (10 цифр): ";
    if (!readLine(line, sizeof(line))) return;
    if (!isValidPhone(line)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return;
    }
    strcpy(order.client.phone, line);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if (!readLine(line, sizeof(line))) return;
    if (!parseDate(line, order.date)) {
        cout << "Помилка: некоректна дата.\n";
        return;
    }

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    if (!readLine(line, sizeof(line))) return;
    int typeVal = 0;
    if (!parseInt(line, typeVal) || typeVal < 1 || typeVal > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";
        return;
    }
    order.type = static_cast<DeviceType>(typeVal);
    memset(&order.info, 0, sizeof(order.info));

    if (order.type == DeviceType::PHONE) {
        cout << "Останні 6 цифр IMEI: ";
        if (!readLine(line, sizeof(line))) return;
        if (!isAllDigits(line, 6)) {
            cout << "Помилка: потрібно рівно 6 цифр.\n";
            return;
        }
        parseInt(line, order.info.imei);
    } else if (order.type == DeviceType::LAPTOP) {
        cout << "Серійний номер: ";
        if (!readLine(line, sizeof(line))) return;
        if (!isValidSerial(line)) {
            cout << "Помилка: серійний номер має складатися з великих латинських літер і цифр, довжиною до 11 символів.\n";
            return;
        }
        strcpy(order.info.serial, line);
    } else {
        cout << "Діагональ (дюймів): ";
        if (!readLine(line, sizeof(line))) return;
        int inches = 0;
        if (!parseInt(line, inches) || inches < 19 || inches > 100) {
            cout << "Помилка: діагональ має бути від 19 до 100 дюймів.\n";
            return;
        }
        order.info.inches = inches;
    }

    cout << "Опис несправності: ";
    if (!readLine(line, sizeof(line))) return;
    int probLen = static_cast<int>(strlen(line));
    if (probLen < 1 || probLen > 80) {
        cout << "Помилка: опис несправності має містити від 1 до 80 символів.\n";
        return;
    }
    strcpy(order.problem, line);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if (!readLine(line, sizeof(line))) return;
    int prio = 0;
    if (!parseInt(line, prio) || prio < 1 || prio > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return;
    }
    order.priority = prio;

    cout << "Вартість (обернений польський запис): ";
    if (!readLine(line, sizeof(line))) return;
    if (!evalRPN(line, order.price)) {
        return;
    }

    order.id = nextId++;
    order.status = Status::WAITING;
    order.masterName[0] = '\0';

    OrderNode* newNode = appendOrder(list, order);
    enqueueOrder(queueHead, &newNode->data);
    pushUndo(undoStack, ActionType::ADD, newNode->data);

    cout << "Замовлення №" << order.id << " додано: вартість " << order.price
         << " грн, у черзі на ремонт: " << queueLength(queueHead) << ".\n";
}

void printLog(const OrderList& list, const QNode* queueHead) {
    if (list.size == 0) {
        cout << "Журнал порожній.\n";
        return;
    }

    const char* border = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << border << "\n";
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n";
    cout << border << "\n";

    for (const OrderNode* node = list.head; node != nullptr; node = node->next) {
        cout << node->data << "\n";
    }

    cout << border << "\n";
    cout << "Усього замовлень: " << list.size
         << ", у черзі на ремонт: " << queueLength(queueHead) << "\n";
}

Order* dequeueOrder(QNode*& queueHead) {
    if (!queueHead) return nullptr;
    QNode* tmp = queueHead;
    Order* ord = tmp->order;
    queueHead = tmp->next;
    delete tmp;
    return ord;
}

void assignOrder(QNode*& queueHead, Master*& currentMaster) {
    if (!queueHead) {
        cout << "Черга на ремонт порожня.\n";
        return;
    }

    Order* ord = dequeueOrder(queueHead);
    Master* master = currentMaster;
    currentMaster = currentMaster->next;

    ord->status = Status::REPAIR;
    strcpy(ord->masterName, master->name);

    cout << "Замовлення №" << ord->id << " (пріоритет " << ord->priority
         << ") передано майстру " << master->name << ".\n";
    cout << "Несправність: " << ord->problem << "\n";
    cout << "У черзі залишилось: " << queueLength(queueHead) << "\n";
}

OrderNode* findById(const OrderList& list, int id) {
    for (OrderNode* node = list.head; node != nullptr; node = node->next) {
        if (node->data.id == id) {
            return node;
        }
    }
    return nullptr;
}

Master* findMaster(Master* currentMaster, const char* name) {
    if (!currentMaster) return nullptr;
    Master* p = currentMaster;
    do {
        if (strcmp(p->name, name) == 0) {
            return p;
        }
        p = p->next;
    } while (p != currentMaster);
    return nullptr;
}

void completeRepair(OrderList& list, Master* currentMaster) {
    char line[256];
    cout << "Номер замовлення: ";
    if (!readLine(line, sizeof(line))) return;

    int id = 0;
    if (!parseInt(line, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return;
    }

    OrderNode* node = findById(list, id);
    if (!node) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }

    Order& ord = node->data;
    if (ord.status == Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру.\n";
        return;
    }
    if (ord.status == Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено.\n";
        return;
    }

    ord.status = Status::DONE;
    Master* master = findMaster(currentMaster, ord.masterName);
    if (master) {
        master->completedCount++;
        master->revenue = master->revenue + ord.price;
        cout << "Ремонт замовлення №" << id << " завершено. Майстер " << master->name
             << ": виконано " << master->completedCount
             << ", виручка " << master->revenue << " грн.\n";
    }
}

void removeFromQueue(QNode*& queueHead, Order* targetOrder) {
    QNode* curr = queueHead;
    QNode* prev = nullptr;
    while (curr != nullptr) {
        if (curr->order == targetOrder) {
            if (prev) {
                prev->next = curr->next;
            } else {
                queueHead = curr->next;
            }
            delete curr;
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

void removeOrderNode(OrderList& list, OrderNode* node) {
    if (!node) return;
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
    list.size--;
}

void deleteOrder(OrderList& list, QNode*& queueHead, Action*& undoStack) {
    char line[256];
    cout << "Номер замовлення: ";
    if (!readLine(line, sizeof(line))) return;

    int id = 0;
    if (!parseInt(line, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return;
    }

    OrderNode* node = findById(list, id);
    if (!node) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }

    if (node->data.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return;
    }

    Order copy = node->data;
    removeFromQueue(queueHead, &node->data);
    removeOrderNode(list, node);
    pushUndo(undoStack, ActionType::DELETE, copy);

    cout << "Замовлення №" << id << " видалено. У журналі: " << list.size
         << ", у черзі: " << queueLength(queueHead) << ".\n";
}

bool popUndo(Action*& undoStack, Action& out) {
    if (!undoStack) return false;
    Action* tmp = undoStack;
    out = *tmp;
    undoStack = tmp->next;
    delete tmp;
    return true;
}

void undoAction(OrderList& list, QNode*& queueHead, Action*& undoStack) {
    Action act;
    if (!popUndo(undoStack, act)) {
        cout << "Немає дій для скасування.\n";
        return;
    }

    int id = act.orderCopy.id;
    if (act.type == ActionType::ADD) {
        OrderNode* node = findById(list, id);
        if (node != nullptr && node->data.status == Status::WAITING) {
            removeFromQueue(queueHead, &node->data);
            removeOrderNode(list, node);
            cout << "Скасовано додавання замовлення №" << id << ".\n";
        } else {
            cout << "Додавання замовлення №" << id
                 << " скасувати неможливо: його вже передано майстру.\n";
        }
    } else {
        OrderNode* newNode = appendOrder(list, act.orderCopy);
        enqueueOrder(queueHead, &newNode->data);
        cout << "Скасовано видалення замовлення №" << id
             << ": його повернуто в кінець журналу і в чергу.\n";
    }
}

Money revenue(const OrderNode* p) {
    if (p == nullptr) {
        return { 0, 0 };
    }
    Money rest = revenue(p->next);
    if (p->data.status == Status::DONE) {
        return p->data.price + rest;
    }
    return rest;
}

void report(const OrderList& list, const Master* currentMaster) {
    if (list.size == 0) {
        cout << "Журнал порожній.\n";
        return;
    }

    int n = list.size;
    const Order** arr = new const Order*[n];
    int idx = 0;
    for (const OrderNode* p = list.head; p != nullptr; p = p->next) {
        arr[idx++] = &p->data;
    }

    // сортування вибором: дорожчі перші, при рівній ціні — менший id
    for (int i = 0; i < n - 1; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++) {
            bool better = (arr[best]->price < arr[j]->price) ||
                          (!(arr[j]->price < arr[best]->price) && arr[j]->id < arr[best]->id);
            if (better) {
                best = j;
            }
        }
        if (best != i) {
            const Order* tmp = arr[i];
            arr[i] = arr[best];
            arr[best] = tmp;
        }
    }

    cout << "Замовлення за вартістю:\n";
    for (int i = 0; i < n; i++) {
        char priceBuf[16];
        snprintf(priceBuf, sizeof(priceBuf), "%d.%02d", arr[i]->price.hrn, arr[i]->price.kop);
        cout << "  №" << arr[i]->id
             << right << setw(11) << priceBuf << " грн  "
             << left << statusName(arr[i]->status) << "\n";
    }

    Money diff = arr[0]->price - arr[n - 1]->price;
    cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн\n";
    delete[] arr;

    cout << "Виручка за завершеними ремонтами: " << revenue(list.head) << " грн\n";

    cout << "Майстри, починаючи з наступного в черзі:\n";
    if (currentMaster != nullptr) {
        const Master* cur = currentMaster;
        do {
            cout << "  " << left << setw(12) << cur->name << right
                 << " виконано: " << cur->completedCount
                 << ", виручка: " << cur->revenue << " грн\n";
            cur = cur->next;
        } while (cur != currentMaster);
    }
}

void reverseOrderList(OrderList& list) {
    OrderNode* curr = list.head;
    while (curr != nullptr) {
        // міняємо prev і next місцями на місці
        OrderNode* nextNode = curr->next;
        curr->next = curr->prev;
        curr->prev = nextNode;
        curr = nextNode;
    }
    OrderNode* tmp = list.head;
    list.head = list.tail;
    list.tail = tmp;
}

void reverseLog(OrderList& list) {
    if (list.size == 0) {
        cout << "Журнал порожній.\n";
        return;
    }
    reverseOrderList(list);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head->data.id
         << ", останнім №" << list.tail->data.id << ".\n";
}

void freeAllMemory(OrderList& list, QNode*& queueHead, Action*& undoStack, Master*& currentMaster) {
    OrderNode* currOrder = list.head;
    while (currOrder) {
        OrderNode* nextOrder = currOrder->next;
        delete currOrder;
        currOrder = nextOrder;
    }
    list.head = list.tail = nullptr;
    list.size = 0;

    while (queueHead) {
        QNode* nextQ = queueHead->next;
        delete queueHead;
        queueHead = nextQ;
    }

    while (undoStack) {
        Action* nextAct = undoStack->next;
        delete undoStack;
        undoStack = nextAct;
    }

    freeMasters(currentMaster);
}

int main() {
    Master* currentMaster = initMasters();
    if (!currentMaster) {
        return 0;
    }

    OrderList orderList;
    QNode* repairQueue = nullptr;
    Action* undoStack = nullptr;
    int nextOrderId = 101;

    char input[256];
    int choice = -1;

    do {
        cout << "\n------------МЕНЮ------------\n";
        cout << "1. Додати замовлення\n";
        cout << "2. Журнал замовлень\n";
        cout << "3. Видати замовлення майстру\n";
        cout << "4. Завершити ремонт\n";
        cout << "5. Видалити замовлення\n";
        cout << "6. Скасувати останню дію\n";
        cout << "7. Звіт\n";
        cout << "8. Розвернути журнал\n";
        cout << "0. Вийти\n";
        cout << "Ваш вибір: ";

        if (!readLine(input, sizeof(input))) {
            break;
        }

        if (!parseInt(input, choice)) {
            cout << "Помилка: введіть номер пункту меню.\n";
            continue;
        }

        switch (choice) {
            case 1:
                addOrder(orderList, repairQueue, undoStack, nextOrderId);
                break;
            case 2:
                printLog(orderList, repairQueue);
                break;
            case 3:
                assignOrder(repairQueue, currentMaster);
                break;
            case 4:
                completeRepair(orderList, currentMaster);
                break;
            case 5:
                deleteOrder(orderList, repairQueue, undoStack);
                break;
            case 6:
                undoAction(orderList, repairQueue, undoStack);
                break;
            case 7:
                report(orderList, currentMaster);
                break;
            case 8:
                reverseLog(orderList);
                break;
            case 0:
                break;
            default:
                cout << "Помилка: пункту " << choice << " немає в меню.\n";
                break;
        }
    } while (choice != 0);

    freeAllMemory(orderList, repairQueue, undoStack, currentMaster);
    return 0;
}