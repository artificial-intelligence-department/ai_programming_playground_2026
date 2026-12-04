#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;

enum class DeviceType {PHONE = 1, LAPTOP, TV};
enum class Status {WAITING, REPAIR, DONE};
enum class ActionType {ADD, DELETE};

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

struct Master {
    char name[24];
    int completed;
    Money revenue;
    Master* next;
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

long long toKop(const Money& a) {
    return (long long)a.hrn * 100 + a.kop;
}

Money fromKop(long long total) {
    Money result;
    result.hrn = total / 100;
    result.kop = total % 100;
    return result;
}

Money operator+(const Money& a, const Money& b) {
    return fromKop(toKop(a) + toKop(b));
}

Money operator-(const Money& a, const Money& b) {
    return fromKop(toKop(a) - toKop(b));
}

Money operator*(const Money& a, int n) {
    return fromKop(toKop(a) * n);
}

bool operator<(const Money& a, const Money& b) {
    return toKop(a) < toKop(b);
}

ostream& operator<<(ostream& out, const Money& a) {
    out << a.hrn << ".";
    if (a.kop < 10) {
        out << "0";
    }
    out << a.kop;
    return out;
}

const char* getDeviceTypeText(DeviceType type) {
    if (type == DeviceType::PHONE) {
        return "Телефон";
    }
    if (type == DeviceType::LAPTOP) {
        return "Ноутбук";
    }
    return "Телевізор";
}

const char* getStatusText(Status status) {
    if (status == Status::WAITING) {
        return "Очікує";
    }
    if (status == Status::REPAIR) {
        return "В ремонті";
    }
    return "Завершено";
}

const char* getPriorityText(int priority) {
    if (priority == 1) {
        return "Звичайний";
    }
    if (priority == 2) {
        return "Підвищений";
    }
    return "Терміновий";
}

ostream& operator<<(ostream& out, const Order& o) {
    char date[40];
    char details[50];
    char price[32];
    sprintf(date, "%02d.%02d.%04d",
            o.date.day, o.date.month, o.date.year);
    sprintf(price, "%d.%02d", o.price.hrn, o.price.kop);
    if (o.type == DeviceType::PHONE) {
        sprintf(details, "IMEI %06d", o.info.imei);
    }
    else if (o.type == DeviceType::LAPTOP) {
        sprintf(details, "SN %s", o.info.serial);
    }
    else {
        sprintf(details, "%d дюймів", o.info.inches);
    }
    out << "-----------------------------------" << endl;
    out << "Замовлення №" << o.id << endl;
    out << "-----------------------------------" << endl;
    out << "Клієнт: " << o.client.name << endl;
    out << "Телефон: " << o.client.phone << endl;
    out << "Дата: " << date << endl;
    out << "Пристрій: " << getDeviceTypeText(o.type) << endl;
    out << "Деталі: " << details << endl;
    out << "Несправність: " << o.problem << endl;
    out << "Пріоритет: " << o.priority
        << " (" << getPriorityText(o.priority) << ")" << endl;
    out << "Статус: " << getStatusText(o.status) << endl;
    out << "Майстер: " << o.masterName << endl;
    out << "Вартість: " << right << setw(9) << price << " грн" << endl;
    out << "-----------------------------------" << endl;
    return out;
}

bool readLine(const char* message, char* input, int size) {
    cout << message;
    if (!cin.getline(input, size)) {
        if (!cin.eof()) {
            cin.clear();
            cin.ignore(2147483647, '\n');
            cout << "Помилка введення!" << endl;
        }
        return false;
    }
    return true;
}

bool isNumber(const char* input) {
    if (strlen(input) == 0) {
        return false;
    }
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] < '0' || input[i] > '9') {
            return false;
        }
    }
    return true;
}

bool isName(const char* input, int maxLength) {
    int length = strlen(input);
    if (length == 0 || length > maxLength) {
        return false;
    }
    for (int i = 0; i < length; i++) {
        if (!(input[i] >= 'A' && input[i] <= 'Z') &&
            !(input[i] >= 'a' && input[i] <= 'z')) {
            return false;
        }
    }
    return true;
}

bool readInt(const char* message, int& number) {
    char input[100];
    if (!readLine(message, input, 100)) {
        return false;
    }
    if (!isNumber(input)) {
        return false;
    }
    long long value = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        value = value * 10 + input[i] - '0';
        if (value > 2147483647) {
            return false;
        }
    }
    number = value;
    return true;
}

bool readDate(const char* input, Date& date) {
    if (strlen(input) != 10) {
        return false;
    }
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) {
            if (input[i] != '.') {
                return false;
            }
        }
        else if (input[i] < '0' || input[i] > '9') {
            return false;
        }
    }
    sscanf(input, "%d.%d.%d", &date.day, &date.month, &date.year);
    if (date.year < 2000 || date.year > 2099 ||
        date.month < 1 || date.month > 12 || date.day < 1) {
        return false;
    }
    int days[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (date.year % 4 == 0) {
        days[1] = 29;
    }
    return date.day <= days[date.month - 1];
}

void appendOrder(OrderList& list, const Order& order) {
    OrderNode* node = new OrderNode;
    node->order = order;
    node->next = nullptr;
    node->prev = list.tail;
    if (list.tail == nullptr) {
        list.head = node;
    }
    else {
        list.tail->next = node;
    }
    list.tail = node;
    list.size++;
}

OrderNode* findById(const OrderList& list, int id) {
    OrderNode* current = list.head;
    while (current != nullptr) {
        if (current->order.id == id) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

void removeOrder(OrderList& list, OrderNode* node) {
    if (node == nullptr) {
        return;
    }
    if (node->prev != nullptr) {
        node->prev->next = node->next;
    }
    else {
        list.head = node->next;
    }
    if (node->next != nullptr) {
        node->next->prev = node->prev;
    }
    else {
        list.tail = node->prev;
    }
    delete node;
    list.size--;
}

void reverseList(OrderList& list) {
    OrderNode* current = list.head;
    while (current != nullptr) {
        OrderNode* temp = current->next;
        current->next = current->prev;
        current->prev = temp;
        current = temp;
    }
    OrderNode* temp = list.head;
    list.head = list.tail;
    list.tail = temp;
}

void clearJournal(OrderList& list) {
    while (list.head != nullptr) {
        removeOrder(list, list.head);
    }
}

void enqueue(QNode*& queue, Order* order) {
    QNode* node = new QNode;
    node->order = order;
    node->next = nullptr;
    if (queue == nullptr || order->priority > queue->order->priority) {
        node->next = queue;
        queue = node;
        return;
    }
    QNode* current = queue;
    while (current->next != nullptr &&
           current->next->order->priority >= order->priority) {
        current = current->next;
    }
    node->next = current->next;
    current->next = node;
}

Order* dequeue(QNode*& queue) {
    if (queue == nullptr) {
        return nullptr;
    }
    QNode* temp = queue;
    Order* order = queue->order;
    queue = queue->next;
    delete temp;
    return order;
}

void removeFromQueue(QNode*& queue, int id) {
    QNode* current = queue;
    QNode* prev = nullptr;
    while (current != nullptr) {
        if (current->order->id == id) {
            if (prev == nullptr) {
                queue = current->next;
            }
            else {
                prev->next = current->next;
            }
            delete current;
            return;
        }
        prev = current;
        current = current->next;
    }
}

int queueSize(const QNode* queue) {
    int count = 0;
    while (queue != nullptr) {
        count++;
        queue = queue->next;
    }
    return count;
}

void clearQueue(QNode*& queue) {
    while (queue != nullptr) {
        dequeue(queue);
    }
}

void addMaster(Master*& masters, const char* name) {
    Master* node = new Master;
    strcpy(node->name, name);
    node->completed = 0;
    node->revenue = {0, 0};
    if (masters == nullptr) {
        masters = node;
        node->next = node;
        return;
    }
    Master* current = masters;
    while (current->next != masters) {
        current = current->next;
    }
    current->next = node;
    node->next = masters;
}

Master* findMaster(Master* masters, const char* name) {
    if (masters == nullptr) {
        return nullptr;
    }
    Master* current = masters;
    do {
        if (strcmp(current->name, name) == 0) {
            return current;
        }
        current = current->next;
    } while (current != masters);
    return nullptr;
}

void clearMasters(Master*& masters) {
    if (masters == nullptr) {
        return;
    }
    Master* current = masters->next;
    while (current != masters) {
        Master* temp = current;
        current = current->next;
        delete temp;
    }
    delete masters;
    masters = nullptr;
}

bool inputMasters(Master*& masters) {
    int n;
    if (!readInt("Кількість майстрів: ", n) || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів від 1 до 5." << endl;
        return false;
    }
    char input[200];
    if (!readLine("Імена майстрів: ", input, 200)) {
        return false;
    }
    char* word = strtok(input, " ");
    int count = 0;
    while (word != nullptr) {
        if (count >= n || !isName(word, 23) ||
            findMaster(masters, word) != nullptr) {
            cout << "Помилка: некоректні імена майстрів." << endl;
            return false;
        }
        addMaster(masters, word);
        count++;
        word = strtok(nullptr, " ");
    }
    if (count != n) {
        cout << "Помилка: неправильна кількість імен." << endl;
        return false;
    }
    return true;
}

void pushAction(Action*& history, ActionType type, const Order& order) {
    Action* node = new Action;
    node->type = type;
    node->order = order;
    node->next = history;
    history = node;
}

bool popAction(Action*& history, Action& action) {
    if (history == nullptr) {
        return false;
    }
    Action* temp = history;
    action = *history;
    history = history->next;
    action.next = nullptr;
    delete temp;
    return true;
}

void clearHistory(Action*& history) {
    Action action;
    while (popAction(history, action)) {
    }
}

void pushMoney(MoneyNode*& top, const Money& value) {
    MoneyNode* node = new MoneyNode;
    node->value = value;
    node->next = top;
    top = node;
}

bool popMoney(MoneyNode*& top, Money& value) {
    if (top == nullptr) {
        return false;
    }
    MoneyNode* temp = top;
    value = top->value;
    top = top->next;
    delete temp;
    return true;
}

void clearMoney(MoneyNode*& top) {
    Money value;
    while (popMoney(top, value)) {
    }
}

bool parseMoney(const char* token, Money& value) {
    int hrn = 0;
    int kop = 0;
    int i = 0;
    int count = 0;
    while (token[i] >= '0' && token[i] <= '9') {
        hrn = hrn * 10 + token[i] - '0';
        i++;
        count++;
        if (count > 6) {
            return false;
        }
    }
    if (count == 0) {
        return false;
    }
    if (token[i] == '.') {
        i++;
        count = 0;
        while (token[i] >= '0' && token[i] <= '9') {
            kop = kop * 10 + token[i] - '0';
            i++;
            count++;
            if (count > 2) {
                return false;
            }
        }
        if (count == 0) {
            return false;
        }
        if (count == 1) {
            kop *= 10;
        }
    }
    if (token[i] != '\0') {
        return false;
    }
    value = {hrn, kop};
    return toKop(value) <= 10000000;
}

bool evalRPN(const char* expr, Money& res) {
    char input[4096];
    if (strlen(expr) >= sizeof(input)) {
        return false;
    }
    strcpy(input, expr);
    MoneyNode* top = nullptr;
    char* token = strtok(input, " ");
    while (token != nullptr) {
        if (strcmp(token, "+") == 0 ||
            strcmp(token, "-") == 0 ||
            strcmp(token, "*") == 0) {
            Money a, b, result;
            if (!popMoney(top, b) || !popMoney(top, a)) {
                clearMoney(top);
                return false;
            }
            if (token[0] == '+') {
                result = a + b;
            }
            else if (token[0] == '-') {
                if (a < b) {
                    clearMoney(top);
                    return false;
                }
                result = a - b;
            }
            else {
                if (b.kop != 0 || b.hrn < 1 || b.hrn > 100) {
                    clearMoney(top);
                    return false;
                }
                result = a * b.hrn;
            }
            if (toKop(result) > 10000000) {
                clearMoney(top);
                return false;
            }
            pushMoney(top, result);
        }
        else {
            Money value;
            if (!parseMoney(token, value)) {
                clearMoney(top);
                return false;
            }
            pushMoney(top, value);
        }
        token = strtok(nullptr, " ");
    }
    if (!popMoney(top, res) || top != nullptr || toKop(res) == 0) {
        clearMoney(top);
        return false;
    }
    return true;
}

void sortOrders(Order** arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            if (arr[j]->price < arr[j + 1]->price ||
                (toKop(arr[j]->price) == toKop(arr[j + 1]->price) &&
                 arr[j]->id > arr[j + 1]->id)) {
                Order* temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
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

void addOrder(OrderList& journal, QNode*& queue, Action*& history, int& nextId) {
    Order order = {};
    char input[4096];
    if (!readLine("Ім'я клієнта: ", input, 4096)) {
        return;
    }
    if (!isName(input, 15)) {
        cout << "Помилка: некоректне ім'я." << endl;
        return;
    }
    strcpy(order.client.name, input);
    if (!readLine("Телефон: ", input, 4096)) {
        return;
    }
    if (strlen(input) != 10 || input[0] != '0' || !isNumber(input)) {
        cout << "Помилка: некоректний телефон." << endl;
        return;
    }
    strcpy(order.client.phone, input);
    if (!readLine("Дата прийому (ДД.ММ.РРРР): ", input, 4096)) {
        return;
    }
    if (!readDate(input, order.date)) {
        cout << "Помилка: некоректна дата." << endl;
        return;
    }
    int type;
    cout << "1. Телефон" << endl;
    cout << "2. Ноутбук" << endl;
    cout << "3. Телевізор" << endl;
    if (!readInt("Тип пристрою: ", type) || type < 1 || type > 3) {
        cout << "Помилка: некоректний тип." << endl;
        return;
    }
    order.type = static_cast<DeviceType>(type);
    if (order.type == DeviceType::PHONE) {
        if (!readLine("IMEI (6 цифр): ", input, 4096)) {
            return;
        }
        if (strlen(input) != 6 || !isNumber(input)) {
            cout << "Помилка: некоректний IMEI." << endl;
            return;
        }
        int imei;
        sscanf(input, "%d", &imei);
        order.info.imei = imei;
    }
    else if (order.type == DeviceType::LAPTOP) {
        if (!readLine("Серійний номер: ", input, 4096)) {
            return;
        }
        if (strlen(input) < 1 || strlen(input) > 11) {
            cout << "Помилка: некоректний серійний номер." << endl;
            return;
        }
        for (int i = 0; input[i] != '\0'; i++) {
            if (!(input[i] >= 'A' && input[i] <= 'Z') &&
                !(input[i] >= '0' && input[i] <= '9')) {
                cout << "Помилка: некоректний серійний номер." << endl;
                return;
            }
        }
        strcpy(order.info.serial, input);
    }
    else {
        int inches;
        if (!readInt("Діагональ: ", inches) ||
            inches < 19 || inches > 100) {
            cout << "Помилка: некоректна діагональ." << endl;
            return;
        }
        order.info.inches = inches;
    }
    if (!readLine("Опис несправності: ", input, 4096)) {
        return;
    }
    if (strlen(input) < 1 || strlen(input) > 80) {
        cout << "Помилка: некоректний опис." << endl;
        return;
    }
    strcpy(order.problem, input);
    cout << "1. Звичайний" << endl;
    cout << "2. Підвищений" << endl;
    cout << "3. Терміновий" << endl;
    if (!readInt("Пріоритет: ", order.priority) ||
        order.priority < 1 || order.priority > 3) {
        cout << "Помилка: некоректний пріоритет." << endl;
        return;
    }
    if (!readLine("Вираз вартості: ", input, 4096)) {
        return;
    }
    if (!evalRPN(input, order.price)) {
        cout << "Помилка: некоректний вираз вартості." << endl;
        return;
    }
    order.id = nextId++;
    order.status = Status::WAITING;
    strcpy(order.masterName, "-");
    appendOrder(journal, order);
    enqueue(queue, &journal.tail->order);
    pushAction(history, ActionType::ADD, order);
    cout << "Додано замовлення №" << order.id << endl;
    cout << "Вартість: " << order.price << " грн" << endl;
    cout << "Замовлень у черзі: " << queueSize(queue) << endl;
}

void showOrders(const OrderList& journal, const QNode* queue) {
    if (journal.head == nullptr) {
        cout << "Журнал порожній." << endl;
        return;
    }
    cout << "\nЖУРНАЛ ЗАМОВЛЕНЬ" << endl;
    const OrderNode* current = journal.head;
    while (current != nullptr) {
        cout << current->order;
        current = current->next;
    }
    cout << "Замовлень у журналі: " << journal.size << endl;
    cout << "Замовлень у черзі: " << queueSize(queue) << endl;
}

void assignOrder(QNode*& queue, Master*& masters) {
    if (queue == nullptr) {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }
    Order* order = dequeue(queue);
    order->status = Status::REPAIR;
    strcpy(order->masterName, masters->name);
    cout << "Замовлення №" << order->id << endl;
    cout << "Пріоритет: " << getPriorityText(order->priority) << endl;
    cout << "Майстер: " << masters->name << endl;
    cout << "Несправність: " << order->problem << endl;
    cout << "Замовлень у черзі: " << queueSize(queue) << endl;
    masters = masters->next;
}

void completeRepair(OrderList& journal, Master* masters) {
    int id;
    if (!readInt("Номер замовлення: ", id)) {
        cout << "Помилка: номер має бути цілим числом." << endl;
        return;
    }
    OrderNode* node = findById(journal, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (node->order.status == Status::WAITING) {
        cout << "Замовлення ще очікує ремонту." << endl;
        return;
    }
    if (node->order.status == Status::DONE) {
        cout << "Замовлення вже завершено." << endl;
        return;
    }
    Master* master = findMaster(masters, node->order.masterName);
    if (master == nullptr) {
        cout << "Майстра не знайдено." << endl;
        return;
    }
    node->order.status = Status::DONE;
    master->completed++;
    master->revenue = master->revenue + node->order.price;
    cout << "Замовлення №" << id << " завершено." << endl;
    cout << "Майстер: " << master->name << endl;
    cout << "Вартість: " << node->order.price << " грн" << endl;
}

void deleteOrder(OrderList& journal, QNode*& queue, Action*& history) {
    int id;
    if (!readInt("Номер замовлення: ", id)) {
        cout << "Помилка: номер має бути цілим числом." << endl;
        return;
    }
    OrderNode* node = findById(journal, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (node->order.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує ремонту." << endl;
        return;
    }
    pushAction(history, ActionType::DELETE, node->order);
    removeFromQueue(queue, id);
    removeOrder(journal, node);
    cout << "Замовлення №" << id << " видалено." << endl;
}

void undoAction(OrderList& journal, QNode*& queue, Action*& history) {
    Action action;
    if (!popAction(history, action)) {
        cout << "Немає дій для скасування." << endl;
        return;
    }
    if (action.type == ActionType::ADD) {
        OrderNode* node = findById(journal, action.order.id);
        if (node == nullptr || node->order.status != Status::WAITING) {
            cout << "Неможливо скасувати додавання." << endl;
            return;
        }
        removeFromQueue(queue, action.order.id);
        removeOrder(journal, node);
        cout << "Додавання замовлення №" << action.order.id << " скасовано." << endl;
    }
    else {
        appendOrder(journal, action.order);
        enqueue(queue, &journal.tail->order);
        cout << "Замовлення №" << action.order.id << " відновлено." << endl;
    }
}

void report(const OrderList& journal, const Master* masters) {
    cout << "\nЗВІТ СЕРВІСНОГО ЦЕНТРУ" << endl;
    cout << "===================================" << endl;
    if (journal.size == 0) {
        cout << "Журнал порожній." << endl;
    }
    else {
        Order** arr = new Order*[journal.size];
        OrderNode* current = journal.head;
        for (int i = 0; i < journal.size; i++) {
            arr[i] = &current->order;
            current = current->next;
        }
        sortOrders(arr, journal.size);
        cout << "Замовлення за спаданням вартості:" << endl;
        for (int i = 0; i < journal.size; i++) {
            cout << *arr[i];
        }
        Money difference = arr[0]->price - arr[journal.size - 1]->price;
        cout << "Найбільша вартість: " << arr[0]->price << " грн" << endl;
        cout << "Найменша вартість: " << arr[journal.size - 1]->price << " грн" << endl;
        cout << "Різниця вартості: " << difference << " грн" << endl;
        delete[] arr;
    }
    cout << "Загальна виручка: " << revenue(journal.head) << " грн" << endl;
    cout << "\nСТАТИСТИКА МАЙСТРІВ" << endl;
    if (masters != nullptr) {
        const Master* current = masters;
        do {
            cout << "-----------------------------------" << endl;
            cout << "Майстер: " << current->name << endl;
            cout << "Виконано ремонтів: " << current->completed << endl;
            cout << "Виручка: " << current->revenue << " грн" << endl;
            current = current->next;
        } while (current != masters);
    }
    cout << "===================================" << endl;
}

void reverseJournal(OrderList& list) {
    if (list.head == nullptr) {
        cout << "Журнал порожній." << endl;
        return;
    }
    reverseList(list);
    cout << "-----------------------------------" << endl;
    cout << "ЖУРНАЛ РОЗВЕРНУТО" << endl;
    cout << "Перше замовлення: №" << list.head->order.id << endl;
    cout << "Останнє замовлення: №" << list.tail->order.id << endl;
    cout << "Кількість замовлень: " << list.size << endl;
    cout << "-----------------------------------" << endl;
}

int main() {
    OrderList journal;
    journal.head = nullptr;
    journal.tail = nullptr;
    journal.size = 0;
    QNode* queue = nullptr;
    Master* masters = nullptr;
    Action* history = nullptr;
    int nextId = 101;
    if (!inputMasters(masters)) {
        clearMasters(masters);
        return 0;
    }
    int choice = -1;
    char input[100];
    do {
        cout << "\nМеню:" << endl;
        cout << "1. Додати замовлення" << endl;
        cout << "2. Журнал замовлень" << endl;
        cout << "3. Видати замовлення майстру" << endl;
        cout << "4. Завершити ремонт" << endl;
        cout << "5. Видалити замовлення" << endl;
        cout << "6. Скасувати останню дію" << endl;
        cout << "7. Звіт" << endl;
        cout << "8. Розвернути журнал" << endl;
        cout << "0. Вихід" << endl;
        cout << "Ваш вибір: ";
        if (!cin.getline(input, 100)) {
            if (cin.eof()) {
                break;
            }
            cin.clear();
            cin.ignore(2147483647, '\n');
            cout << "Помилка введення!" << endl;
            continue;
        }
        if (strlen(input) != 1 || input[0] < '0' || input[0] > '9') {
            cout << "Введіть коректний пункт меню!" << endl;
            continue;
        }
        choice = input[0] - '0';
        switch (choice) {
            case 1:
                addOrder(journal, queue, history, nextId);
                break;
            case 2:
                showOrders(journal, queue);
                break;
            case 3:
                assignOrder(queue, masters);
                break;
            case 4:
                completeRepair(journal, masters);
                break;
            case 5:
                deleteOrder(journal, queue, history);
                break;
            case 6:
                undoAction(journal, queue, history);
                break;
            case 7:
                report(journal, masters);
                break;
            case 8:
                reverseJournal(journal);
                break;
            case 0:
                break;
            default:
                cout << "Неправильний пункт меню!" << endl;
        }
    } while (choice != 0 && !cin.eof());
    clearQueue(queue);
    clearJournal(journal);
    clearMasters(masters);
    clearHistory(history);
    return 0;
}