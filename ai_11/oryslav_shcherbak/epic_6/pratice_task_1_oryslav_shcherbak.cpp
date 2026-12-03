#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;

/*
 * Задача: Сервісний центр: черга ремонтів
 * Щербак Орислав
 * Група ШІ-11
 */

enum class DeviceType {
    PHONE = 1,
    LAPTOP,
    TV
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

struct Money {
    int hrn;
    int kop;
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

struct QNode {
    Order* order;
    QNode* next;
};

struct OrderNode {
    Order order;
    OrderNode* prev;
    OrderNode* next;
};

struct OrderList {
    OrderNode* head = nullptr;
    OrderNode* tail = nullptr;
    int size = 0;
};

struct Master {
    char name[24];
    int completed = 0;
    Money revenue = {0, 0};
    Master* next = nullptr;
};

struct Action {
    ActionType type;
    Order order;
    Action* next;
};

struct MoneyNode {
    Money value;
    MoneyNode* next;
};

bool isValidCount(const char count[]) {
    if (strlen(count) != 1) {
        return false;
    }
    if (count[0] < '1' || count[0] > '5') {
        return false;
    }
    return true;
}

bool isValidName(const char name[], size_t maxLength) {
    if (strlen(name) == 0 || strlen(name) > maxLength) {
        return false;
    }
    for (int i = 0; name[i] != '\0'; i++) {
        if (!((name[i] >= 'A' && name[i] <= 'Z') ||
              (name[i] >= 'a' && name[i] <= 'z'))) {
            return false;
        }
    }
    return true;
}

bool splitNames(char names[], char* masters[], int n, bool& duplicate) {
    char* name = strtok(names, " ");
    int count = 0;
    while (name != nullptr) {
        if (count >= n) {
            return false;
        }
        if (!isValidName(name, 23)) {
            return false;
        }
        for (int i = 0; i < count; i++) {
            if (strcmp(masters[i], name) == 0) {
                duplicate = true;
                return false;
            }
        }
        masters[count] = name;
        count++;
        name = strtok(nullptr, " ");
    }
    return count == n;
}

Master* createMasters(char* masters[], int n) {
    Master* head = nullptr;
    Master* tail = nullptr;
    for (int i = 0; i < n; i++) {
        Master* p = new Master;
        strcpy(p->name, masters[i]);
        if (head == nullptr) {
            head = p;
            tail = p;
        } else {
            tail->next = p;
            tail = p;
        }
    }
    if (tail != nullptr) {
        tail->next = head;
    }
    return head;
}

Master* findMaster(Master* head, const char name[]) {
    if (head == nullptr) {
        return nullptr;
    }
    Master* p = head;
    do {
        if (strcmp(p->name, name) == 0) {
            return p;
        }
        p = p->next;

    } while (p != head);
    return nullptr;
}

void clearMasters(Master*& head) {
    if (head == nullptr) {
        return;
    }
    Master* p = head->next;
    while (p != head) {
        Master* temp = p;
        p = p->next;
        delete temp;
    }
    delete head;
    head = nullptr;
}

long long toKop(const Money& m) {
    return 100LL * m.hrn + m.kop;
}

Money toMoney(long long value) {
    Money m;
    m.hrn = value / 100;
    m.kop = value % 100;
    return m;
}

Money operator+(const Money& a, const Money& b) {
    return toMoney(toKop(a) + toKop(b));
}

Money operator-(const Money& a, const Money& b) {
    return toMoney(toKop(a) - toKop(b));
}

Money operator*(const Money& a, int n) {
    return toMoney(toKop(a) * n);
}

bool operator<(const Money& a, const Money& b) {
    return toKop(a) < toKop(b);
}

ostream& operator<<(ostream& output, const Money& m) {
    char amount[32];
    snprintf(amount, sizeof(amount), "%d.%02d", m.hrn, m.kop);
    return output << amount;
}

OrderNode* pushBack(OrderList& list, const Order& order) {
    OrderNode* p = new OrderNode;
    p->order = order;
    p->prev = list.tail;
    p->next = nullptr;
    if (list.tail == nullptr) {
        list.head = p;
    } else {
        list.tail->next = p;
    }
    list.tail = p;
    list.size++;
    return p;
}

OrderNode* findById(const OrderList& list, int id) {
    OrderNode* p = list.head;
    while (p != nullptr) {
        if (p->order.id == id) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

void deleteNode(OrderList& list, OrderNode* p) {
    if (p == nullptr) {
        return;
    }
    if (p->prev != nullptr) {
        p->prev->next = p->next;
    } else {
        list.head = p->next;
    }
    if (p->next != nullptr) {
        p->next->prev = p->prev;
    } else {
        list.tail = p->prev;
    }
    delete p;
    list.size--;
}

void reverseList(OrderList& list) {
    OrderNode* p = list.head;
    while (p != nullptr) {
        OrderNode* temp = p->next;
        p->next = p->prev;
        p->prev = temp;
        p = temp;
    }
    OrderNode* temp = list.head;
    list.head = list.tail;
    list.tail = temp;
}

void clearList(OrderList& list) {
    OrderNode* p = list.head;
    while (p != nullptr) {
        OrderNode* temp = p;
        p = p->next;
        delete temp;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

void enqueue(QNode*& queue, Order* order) {
    QNode* p = new QNode;
    p->order = order;
    p->next = nullptr;
    QNode* cur = queue;
    QNode* prev = nullptr;
    while (cur != nullptr && cur->order->priority >= order->priority) {
        prev = cur;
        cur = cur->next;
    }
    p->next = cur;
    if (prev == nullptr) {
        queue = p;
    } else {
        prev->next = p;
    }
}

Order* dequeue(QNode*& queue) {
    if (queue == nullptr) {
        return nullptr;
    }   
    QNode* p = queue;
    Order* order = p->order;
    queue = queue->next;
    delete p;
    return order;
}   

void removeFromQueue(QNode*& queue, int id) {
    QNode* p = queue;
    QNode* prev = nullptr;
    while (p != nullptr) {
        if (p->order->id == id) {
            if (prev == nullptr) {
                queue = p->next;
            } else {
                prev->next = p->next;
            }
            delete p;
            return;
        }
        prev = p;
        p = p->next;
    }
}

int queueSize(const QNode* queue) {
    int count = 0;
    const QNode* p = queue;
    while (p != nullptr) {
        count++;
        p = p->next;
    }
    return count;
}

void clearQueue(QNode*& queue) {
    while (queue != nullptr) {
        QNode* p = queue;
        queue = queue->next;
        delete p;
    }
}

void pushAction(Action*& history, ActionType type, const Order& order) {
    Action* p = new Action;
    p->type = type;
    p->order = order;
    p->next = history;
    history = p;
}

bool popAction(Action*& history, ActionType& type, Order& order) {
    if (history == nullptr) {
        return false;
    }
    Action* p = history;
    type = p->type;
    order = p->order;
    history = history->next;
    delete p;
    return true;
}

void clearActions(Action*& history) {
    while (history != nullptr) {
        Action* p = history;
        history = history->next;
        delete p;
    }
}

void pushMoney(MoneyNode*& top, const Money& value) {
    MoneyNode* p = new MoneyNode;
    p->value = value;
    p->next = top;
    top = p;
}

bool popMoney(MoneyNode*& top, Money& value) {
    if (top == nullptr) {
        return false;
    }
    MoneyNode* p = top;
    value = p->value;
    top = top->next;
    delete p;
    return true;
}

void clearMoneyStack(MoneyNode*& top) {
    while (top != nullptr) {
        MoneyNode* p = top;
        top = top->next;
        delete p;
    }
}

bool parseMoney(const char token[], Money& value) {
    int hrn = 0;
    int kop = 0;
    int hrnDigits = 0;
    int kopDigits = 0;
    bool dot = false;
    for (int i = 0; token[i] != '\0'; i++) {
        if (token[i] == '.') {
            if (dot || hrnDigits == 0) {
                return false;
            }
            dot = true;
        }
        else if (token[i] >= '0' && token[i] <= '9') {
            int digit = token[i] - '0';
            if (!dot) {
                hrnDigits++;
                if (hrnDigits > 6) {
                    return false;
                }
                hrn = hrn * 10 + digit;
            }
            else {
                kopDigits++;
                if (kopDigits > 2) {
                    return false;
                }
                kop = kop * 10 + digit;
            }
        }
        else {
            return false;
        }
    }
    if (hrnDigits == 0 || (dot && kopDigits == 0)) {
        return false;
    }
    if (kopDigits == 1) {
        kop *= 10;
    }
    value.hrn = hrn;
    value.kop = kop;
    return true;
}

bool evalRPN(const char* expr, Money& res) {
    MoneyNode* top = nullptr;
    char* buffer = new char[strlen(expr) + 1];
    strcpy(buffer, expr);
    char* token = strtok(buffer, " ");
    bool valid = true;
    if (token == nullptr) {
        cout << "Помилка у виразі: порожній вираз." << endl;
        valid = false;
    }
    while (token != nullptr && valid) {
        if (strcmp(token, "+") == 0 || strcmp(token, "-") == 0 || strcmp(token, "*") == 0) {
            Money a, b, result;
            if (!popMoney(top, b) || !popMoney(top, a)) {
                cout << "Помилка у виразі: для операції «" << token << "» бракує чисел." << endl;
                valid = false;
                break;
            }
            if (strcmp(token, "+") == 0) {
                result = a + b;
            }
            else if (strcmp(token, "-") == 0) {
                if (a < b) {
                    cout << "Помилка у виразі: проміжний результат від'ємний." << endl;
                    valid = false;
                    break;
                }
                result = a - b;
            }
            else {
                if (b.kop != 0 || b.hrn < 1 || b.hrn > 100) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100." << endl;
                    valid = false;
                    break;
                }
                result = a * b.hrn;
            }
            if (toKop(result) > 10000000LL) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                valid = false;
                break;
            }
            pushMoney(top, result);
        }
        else {
            Money value;
            if (!parseMoney(token, value)) {
                cout << "Помилка у виразі: «" << token << "» не є числом або операцією." << endl;
                valid = false;
                break;
            }
            if (toKop(value) > 10000000LL) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                valid = false;
                break;
            }
            pushMoney(top, value);
        }
        token = strtok(nullptr, " ");
    }
    if (valid) {
        if (top == nullptr || top->next != nullptr) {
            int count = 0;
            for (const MoneyNode* p = top; p != nullptr; p = p->next) {
                count++;
            }
            cout << "Помилка у виразі: у стеку залишилось чисел: " << count
                 << ", а має бути одне." << endl;
            valid = false;
        }
        else if (toKop(top->value) == 0) {
            cout << "Помилка у виразі: вартість не може дорівнювати 0.00 грн." << endl;
            valid = false;
        }
        else {
            res = top->value;
        }
    }
    clearMoneyStack(top);
    delete[] buffer;
    return valid;
}

bool isNumber(const char text[]) {
    if (strlen(text) == 0) {
        return false;
    }
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    return true;
}

bool parseInt(const char text[], int& value) {
    if (!isNumber(text)) {
        return false;
    }
    long long result = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        result = result * 10 + (text[i] - '0');
        if (result > 2147483647LL) {
            return false;
        }
    }
    value = result;
    return true;
}

bool isLeapYear(int year) {
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

bool isValidPhone(const char phone[]) {
    if (strlen(phone) != 10) {
        return false;
    }
    if (phone[0] != '0') {
        return false;
    }
    return isNumber(phone);
}

bool isValidDate(const char text[], Date& date) {
    if (strlen(text) != 10) {
        return false;
    }
    if (text[2] != '.' || text[5] != '.') {
        return false;
    }
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) {
            continue;
        }
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    int day = (text[0] - '0') * 10 + (text[1] - '0');
    int month = (text[3] - '0') * 10 + (text[4] - '0');
    int year = 0;
    for (int i = 6; i < 10; i++) {
        year = year * 10 + (text[i] - '0');
    }
    if (year < 2000 || year > 2099) {
        return false;
    }
    if (month < 1 || month > 12) {
        return false;
    }
    int daysInMonth[12] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };
    if (isLeapYear(year)) {
        daysInMonth[1] = 29;
    }
    if (day < 1 || day > daysInMonth[month - 1]) {
        return false;
    }
    date.day = day;
    date.month = month;
    date.year = year;
    return true;
}

bool isValidIMEI(const char text[]) {
    if (strlen(text) != 6) {
        return false;
    }
    return isNumber(text);
}

bool isValidSerial(const char serial[]) {
    if (strlen(serial) == 0 || strlen(serial) > 11) {
        return false;
    }
    for (int i = 0; serial[i] != '\0'; i++) {
        if (!((serial[i] >= 'A' && serial[i] <= 'Z') || (serial[i] >= '0' && serial[i] <= '9'))) {
            return false;
        }
    }
    return true;
}

bool isValidProblem(const char problem[]) {
    return strlen(problem) >= 1 && strlen(problem) <= 80;
}

bool parseRange(const char text[], int& value, int min, int max) {
    int number;
    if (!parseInt(text, number)) {
        return false;
    }
    if (number < min || number > max) {
        return false;
    }
    value = number;
    return true;
}

void addOrder(OrderList& list, QNode*& queue, Action*& history, int& nextId) {
    Order order = {};
    char text[256];
    cout << "Ім'я клієнта: ";
    if (!cin.getline(text, 256) || !isValidName(text, 15)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
        return;
    }
    strcpy(order.client.name, text);
    cout << "Телефон (10 цифр): ";
    if (!cin.getline(text, 256) || !isValidPhone(text)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
        return;
    }
    strcpy(order.client.phone, text);
    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if (!cin.getline(text, 256) || !isValidDate(text, order.date)) {
        cout << "Помилка: некоректна дата." << endl;
        return;
    }
    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    int type;
    if (!cin.getline(text, 256) || !parseRange(text, type, 1, 3)) {
        cout << "Помилка: некоректний тип пристрою." << endl;
        return;
    }
    if (type == 1) {
        order.type = DeviceType::PHONE;
    } else if (type == 2) {
        order.type = DeviceType::LAPTOP;
    } else if (type == 3) {
        order.type = DeviceType::TV;
    }
    switch (order.type) {
        case DeviceType::PHONE:
            cout << "Останні 6 цифр IMEI: ";
            if (!cin.getline(text, 256) || !isValidIMEI(text)) {
                cout << "Помилка: потрібно рівно 6 цифр." << endl;
                return;
            }
            parseInt(text, order.info.imei);
            break;
        case DeviceType::LAPTOP:
            cout << "Серійний номер (1-11 великих латинських літер або цифр): ";
            if (!cin.getline(text, 256) || !isValidSerial(text)) {
                cout << "Помилка: некоректний серійний номер." << endl;
                return;
            }
            strcpy(order.info.serial, text);
            break;
        case DeviceType::TV:
            cout << "Діагональ телевізора (19-100 дюймів): ";
            if (!cin.getline(text, 256) || 
                !parseRange(text, order.info.inches, 19, 100)) {
                cout << "Помилка: некоректна діагональ." << endl;
                return;
            }
            break;
    }
    cout << "Опис несправності: ";
    if (!cin.getline(text, 256) || !isValidProblem(text)) {
        cout << "Помилка: некоректний опис несправності." << endl;
        return;
    }
    strcpy(order.problem, text);
    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if (!cin.getline(text, 256) || 
        !parseRange(text, order.priority, 1, 3)) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl;
        return;
    }
    cout << "Вартість (обернений польський запис): ";
    if (!cin.getline(text, 256)) {
        cout << "Помилка: некоректна вартість." << endl;
        return;
    }
    if (!evalRPN(text, order.price)) {
        return;
    }
    order.id = nextId++;
    order.status = Status::WAITING;
    order.master[0] = '\0';
    OrderNode* p = pushBack(list, order);
    enqueue(queue, &p->order);
    pushAction(history, ActionType::ADD, order);
    cout << "Замовлення №" << order.id << " додано: вартість " << order.price << " грн, у черзі на ремонт: " << queueSize(queue) << "." << endl;
}

const char* deviceTypeToString(DeviceType type) {
    switch (type) {
        case DeviceType::PHONE:
            return "PHONE";
        case DeviceType::LAPTOP:
            return "LAPTOP";
        case DeviceType::TV:
            return "TV";
    }
    return "UNKNOWN";
}

const char* statusToString(Status status) {
    switch (status) {
        case Status::WAITING:
            return "WAITING";
        case Status::REPAIR:
            return "REPAIR";
        case Status::DONE:
            return "DONE";
    }
    return "UNKNOWN";
}

void removeOrder(OrderList& list, QNode*& queue, Action*& history) {
    char text[256];
    int id;
    cout << "Номер замовлення: ";
    if (!cin.getline(text, 256) || !parseInt(text, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }
    OrderNode* p = findById(list, id);
    if (p == nullptr) {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (p->order.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }
    pushAction(history, ActionType::REMOVE, p->order);
    removeFromQueue(queue, id);
    deleteNode(list, p);
    cout << "Замовлення №" << id << " видалено. У журналі: " << list.size << ", у черзі: " << queueSize(queue) << "." << endl;
}



ostream& operator<<(ostream& output, const Order& order) {
    char date[11];
    char deviceInfo[24];
    snprintf(date, sizeof(date), "%02d.%02d.%04d", order.date.day, order.date.month, order.date.year);
    switch (order.type) {
        case DeviceType::PHONE:
            snprintf(deviceInfo, sizeof(deviceInfo), "IMEI %06d", order.info.imei);
            break;
        case DeviceType::LAPTOP:
            snprintf(deviceInfo, sizeof(deviceInfo), "SN %s", order.info.serial);
            break;
        case DeviceType::TV:
            snprintf(deviceInfo, sizeof(deviceInfo), "%d inch", order.info.inches);
            break;
    }
    output << "| " << right << setw(3) << order.id
           << " | " << left << setw(15) << order.client.name
           << " | " << setw(10) << order.client.phone
           << " | " << setw(10) << date
           << " | " << setw(6) << deviceTypeToString(order.type)
           << " | " << setw(14) << deviceInfo
           << " | " << right << setw(2) << order.priority
           << " | " << left << setw(7) << statusToString(order.status)
           << " | " << right << setw(9) << order.price << " |";
    return output;
}

void printJournal(const OrderList& list, const QNode* queue) {
    if (list.head == nullptr) {
        cout << "Журнал порожній." << endl;
        return;
    }
    const char border[] = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << border << endl;
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |" << endl;
    cout << border << endl;
    const OrderNode* p = list.head;
    while (p != nullptr) {
        cout << p->order << endl;
        p = p->next;
    }
    cout << border << endl;
    cout << "Усього замовлень: " << list.size
         << ", у черзі на ремонт: " << queueSize(queue) << endl;
}

void assignOrder(QNode*& queue, Master*& currentMaster) {
    if (queue == nullptr) {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }
    Order* order = dequeue(queue);
    order->status = Status::REPAIR;
    strcpy(order->master, currentMaster->name);
    cout << "Замовлення №" << order->id << " (пріоритет " << order->priority
         << ") передано майстру " << currentMaster->name << "." << endl;
    cout << "Несправність: " << order->problem << endl;
    currentMaster = currentMaster->next;
    cout << "У черзі залишилось: " << queueSize(queue) << endl;
}

void completeOrder(OrderList& list, Master* currentMaster) {
    char text[256];
    int id;
    cout << "Номер замовлення: ";
    if (!cin.getline(text, 256) || !parseInt(text, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }
    OrderNode* p = findById(list, id);
    if (p == nullptr) {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (p->order.status == Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру." << endl;
        return;
    }
    if (p->order.status == Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено." << endl;
        return;
    }
    Master* master = findMaster(currentMaster, p->order.master);
    if (master == nullptr) {
        cout << "Помилка: майстра не знайдено." << endl;
        return;
    }
    p->order.status = Status::DONE;
    master->completed++;
    master->revenue = master->revenue + p->order.price;
    cout << "Ремонт замовлення №" << id << " завершено. Майстер " << master->name << ": виконано " << master->completed  << ", виручка " << master->revenue << " грн." << endl;
}

void undoAction(OrderList& list, QNode*& queue, Action*& history) {
    ActionType type;
    Order order;
    if (!popAction(history, type, order)) {
        cout << "Немає дій для скасування." << endl;
        return;
    }
    if (type == ActionType::ADD) {
        OrderNode* p = findById(list, order.id);
        if (p == nullptr) {
            cout << "Замовлення №" << order.id << " не знайдено." << endl;
            return;
        }
        if (p->order.status != Status::WAITING) {
            cout << "Додавання замовлення №" << order.id << " скасувати неможливо: його вже передано майстру." << endl;
            return;
        }
        removeFromQueue(queue, order.id);
        deleteNode(list, p);
        cout << "Скасовано додавання замовлення №" << order.id << "." << endl;
    }
    else if (type == ActionType::REMOVE) {
        OrderNode* p = pushBack(list, order);
        enqueue(queue, &p->order);
        cout << "Скасовано видалення замовлення №" << order.id << ": його повернуто в кінець журналу і в чергу." << endl;
    }
}

Money revenue(const OrderNode* p) {
    if (p == nullptr) {
        return {0, 0};
    }
    if (p->order.status == Status::DONE) {
        return p->order.price + revenue(p->next);
    }
    return revenue(p->next);
}

void sortOrders(Order** arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j]->price < arr[j + 1]->price ||
                (toKop(arr[j]->price) == toKop(arr[j + 1]->price) && arr[j]->id > arr[j + 1]->id)){
                Order* temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void printReport(const OrderList& list, Master* currentMaster) {
    if (list.size == 0) {
        cout << "Журнал порожній." << endl;
    }
    else {
        Order** arr = new Order*[list.size];
        OrderNode* p = list.head;
        for (int i = 0; i < list.size; i++) {
            arr[i] = &p->order;
            p = p->next;
        }
        sortOrders(arr, list.size);
        cout << "Замовлення за вартістю:" << endl;
        for (int i = 0; i < list.size; i++) {
            cout << "  №" << arr[i]->id << right << setw(11) << arr[i]->price << " грн  " << statusToString(arr[i]->status) << '\n';
        }
        Money difference = arr[0]->price - arr[list.size - 1]->price;
        cout << "Різниця між найдорожчим і найдешевшим: " << difference << " грн" << endl;
        delete[] arr;
    }
    cout << "Виручка за завершеними ремонтами: " << revenue(list.head) << " грн" << endl;
    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    if (currentMaster != nullptr) {
        Master* p = currentMaster;
        do {
            cout << "  " << left << setw(12) << p->name << " виконано: " << p->completed << ", виручка: " << p->revenue << " грн\n";
            p = p->next;
        } while (p != currentMaster);
    }
}

void reverseJournal(OrderList& list) {
    if (list.head == nullptr) {
        cout << "Журнал порожній." << endl;
        return;
    }
    reverseList(list);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head->order.id << ", останнім №" << list.tail->order.id << "." << endl;
}

bool skipLongLine() {
    if (!cin.fail() || cin.eof() || cin.bad()) {
        return false;
    }
    cin.clear();
    char ch;
    while (cin.get(ch) && ch != '\n') {
    }
    return true;
}

int main() {
    char count[10];
    char names[120];
    char choice[10];
    cout << "Кількість майстрів (від 1 до 5): ";
    cin.getline(count, 10); 
    if (!cin || !isValidCount(count)) {
        cout << "Помилка: некоректна кількість майстрів." << endl;
        return 0;
    }   
    int n = count[0] - '0';
    cout << "Імена майстрів через пробіл: ";
    cin.getline(names, 120);
    char* masters[5];
    bool duplicate = false;
    if (!cin || !splitNames(names, masters, n, duplicate)) {
        if (duplicate) {
            cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
        }
        else {
            cout << "Помилка: кількість імен має дорівнювати " << n
                 << ", кожне ім'я з латинських літер, до 23 символів." << endl;
        }
        return 0;
    }
    Master* currentMaster = createMasters(masters, n);
    OrderList list;
    QNode* queue = nullptr;
    Action* history = nullptr;
    int nextId = 101;
    while (true) {
        cout << endl << "========== МЕНЮ ==========" << endl;
        cout << "1. Додати замовлення" << endl;
        cout << "2. Журнал замовлень" << endl;
        cout << "3. Видати замовлення майстру" << endl;
        cout << "4. Завершити ремонт" << endl;
        cout << "5. Видалити замовлення" << endl;
        cout << "6. Скасувати останню дію" << endl;
        cout << "7. Звіт" << endl;
        cout << "8. Розвернути журнал" << endl;
        cout << "0. Вийти" << endl;
        cout << "==========================" << endl;
        cout << "Ваш вибір: ";
        if (!cin.getline(choice, 10)) {
            if (!skipLongLine()) {
                break;
            }
            cout << "Помилка: введіть номер пункту меню." << endl;
            continue;
        }
        if (strlen(choice) != 1 || !isNumber(choice)) {
            cout << "Помилка: введіть номер пункту меню." << endl;
            continue;
        }
        switch (choice[0]) {
            case '1':
                addOrder(list, queue, history, nextId);
                skipLongLine();
                break;
            case '2':
                printJournal(list, queue);
                break;
            case '3':
                assignOrder(queue, currentMaster);
                break;
            case '4':
                completeOrder(list, currentMaster);
                skipLongLine();
                break;
            case '5':
                removeOrder(list, queue, history);
                skipLongLine();  
                break;
            case '6':
                undoAction(list, queue, history);
                break;
            case '7':
                printReport(list, currentMaster); 
                break;
            case '8':
                reverseJournal(list);
                break;
            case '0':
                cout << "Завершення роботи програми." << endl;
                clearActions(history);
                clearQueue(queue);
                clearList(list);
                clearMasters(currentMaster);    
                return 0;
            default:
                cout << "Помилка: пункту " << choice[0] << " немає в меню." << endl;
        }
    }
    clearActions(history);
    clearQueue(queue);
    clearList(list);
    clearMasters(currentMaster);
    return 0;
}
