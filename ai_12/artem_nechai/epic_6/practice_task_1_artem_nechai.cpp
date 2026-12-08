/*
Сервісний центр: черга ремонтів
Нечай Артем
ШІ-12
*/
#include <iostream>
#include <cstring>
#include <cctype>
#include <iomanip>

using namespace std;

enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };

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
    char phoneNumber[11];
};

union DeviceInfo {
    int imei;
    char serial[12];
    int inches;
};

struct Order {
    int number;
    Client client;
    Date date;
    DeviceType deviceType;
    DeviceInfo deviceInfo;
    char description[81];
    int priority;
    Money money;
    Status status;
    char masterName[24];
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
    int numberCounter = 101;

    ~OrderList() {
        while (head != nullptr) {
            OrderNode* headNext = head->next;
            delete head;
            head = headNext;
        }
        tail = nullptr;
        size = 0;
    }
};

// Для черги
struct QNode {
    int orderNumber;
    int priority;
    QNode* next = nullptr;
};

struct QueueList {
    QNode* head = nullptr;
    QNode* tail = nullptr;
    int size = 0;

    int insert(QNode &qnode) {
        QNode* node = head;
        QNode* nodePrev = nullptr;
        int pos = 0;
        for (; pos < size; ++pos) {
            if (node == nullptr || node->priority < qnode.priority) {
                break;
            }
            nodePrev = node;
            node = node->next;
        }

        QNode* nodeNew = new QNode;
        *nodeNew = qnode;
        nodeNew->next = node;
        if (nodePrev != nullptr) nodePrev->next = nodeNew;
        if (pos == 0) head = nodeNew;
        if (pos == size) tail = nodeNew;
        ++size;

        return pos;
    }

    void popFront() {
        if (head == nullptr) return;
        QNode* headNext = head->next;
        delete head;
        --size;
        head = headNext;
        if (head == nullptr) tail = nullptr;
    }

    void deleteByNumber(int number) {
        QNode* node = head;
        QNode* nodePrev = nullptr;
        while (node != nullptr) {
            QNode* nodeNext = node->next;

            if (node->orderNumber == number) {
                if (nodePrev != nullptr) nodePrev->next = nodeNext;
                if (node == head) head = nodeNext;
                if (node == tail) tail = nodePrev;
                delete node;
                --size;
                return;
            }

            nodePrev = node;
            node = nodeNext;
        }
    }

    ~QueueList() {
        while (head != nullptr) {
            QNode* headNext = head->next;
            delete head;
            head = headNext;
        }
        tail = nullptr;
        size = 0;
    }
};

struct Master {
    char name[24];
    int repairs = 0;
    Money revenue{0,0};
    Master* next = nullptr;
};

enum class ActionType {
    ADD_ORDER,
    GIVE_MASTER,
    FINISH_REPAIR,
    DELETE_ORDER,
    REVERSE_LIST
};

struct AddActionData {
    int orderNumber;
};

struct GiveMasterActionData {
    int orderNumber;
    Master* master;
};

struct FinishRepairActionData {
    int orderNumber;
    Money money;
    char masterName[24];
};

struct DeleteActionData {
    Order orderDeleted;
};

union ActionData {
    AddActionData addActionData;
    GiveMasterActionData giveMasterActionData;
    FinishRepairActionData finishRepairActionData;
    DeleteActionData deleteActionData;
};

struct ActionNode {
    ActionType type;
    ActionData data;
    ActionNode* next = nullptr;
};

struct ActionList {
    ActionNode* head = nullptr;
    ActionNode* tail = nullptr;
    int size = 0;

    void pushFront(ActionNode &actionNode) {
        ActionNode* nodeNew = new ActionNode;
        *nodeNew = actionNode;
        nodeNew->next = head;
        head = nodeNew;
        if (tail == nullptr) tail = nodeNew;
        ++size;
    }

    void popFront() {
        if (head == nullptr) return;
        ActionNode* headNext = head->next;
        delete head;
        --size;
        head = headNext;
        if (head == nullptr) tail = nullptr;
    }

    ~ActionList() {
        while (head != nullptr) {
            ActionNode* headNext = head->next;
            delete head;
            head = headNext;
        }
        tail = nullptr;
        size = 0;
    }
};


struct NumberNode {
    long long value;
    NumberNode* next = nullptr;
};

struct NumberList {
    NumberNode* head = nullptr;
    NumberNode* tail = nullptr;
    int size = 0;

    void insert(long long value) {
        NumberNode* nodeNew = new NumberNode;
        nodeNew->value = value;
        
        if (tail == nullptr) tail = nodeNew;
        nodeNew->next = head;
        head = nodeNew;
        ++size;
    }

    void popFront() {
        if (head == nullptr) return;
        NumberNode* headNext = head->next;
        delete head;
        --size;
        head = headNext;
        if (head == nullptr) tail = nullptr;
    }

    ~NumberList() {
        while (head != nullptr) {
            NumberNode* headNext = head->next;
            delete head;
            head = headNext;
        }
        tail = nullptr;
        size = 0;
    }
};



Money operator+(const Money &a, const Money &b) {
    int hrn = a.hrn + b.hrn;
    int kop = a.kop + b.kop;
    if (kop >= 100) { hrn += kop / 100; kop = kop % 100; }
    return Money{hrn, kop};
}


Money operator-(const Money &a, const Money &b) {
    int hrn = a.hrn - b.hrn;
    int kop = a.kop - b.kop;
    if (kop < 0) { --hrn; kop += 100; }
    return Money{hrn, kop};
}


Money operator*(const Money &a, int k) {
    int hrn = a.hrn * k;
    int kop = a.kop * k;
    if (kop >= 100) { hrn += kop / 100; kop = kop % 100; }
    return Money{hrn, kop};
}


bool operator<(const Money &a, const Money &b) {
    if (a.hrn < b.hrn) return true;
    else if (a.hrn > b.hrn) return false;
    return a.kop < b.kop;
}


ostream& operator<<(ostream& os, const Money &a) {
    os << a.hrn << '.' << setfill('0') << setw(2) << a.kop;
    return os;
}

ostream& operator<<(ostream& os, Order order) {
    os << setfill(' ') << "| " << order.number << " | " << left << setw(15) << 
        order.client.name << " | " << order.client.phoneNumber << " | " << setfill('0') << right << setw(2) 
        << order.date.day << "." << right << setw(2) << order.date.month << "." << order.date.year << setfill(' ') << " | ";
    if (order.deviceType == DeviceType::LAPTOP) os << "LAPTOP | SN " << left << setw(12) << order.deviceInfo.serial;
    else if (order.deviceType == DeviceType::PHONE) os << "PHONE  | IMEI " << left << setw(10) << order.deviceInfo.imei;
    else if (order.deviceType == DeviceType::TV) os << "TV     | " << left << setw(11) << order.deviceInfo.inches << "inch";
    os << " |  " << order.priority << " | ";
    if (order.status == Status::DONE) os << "DONE   ";
    else if (order.status == Status::REPAIR) os << "REPAIR ";
    else if (order.status == Status::WAITING) os << "WAITING";
    os << " | " << right << setw(6) << order.money << " |\n";
    return os;
}



void pushBack(OrderList &list, Order &order) {
    OrderNode* nodeNew = new OrderNode;
    nodeNew->order = order;

    nodeNew->prev = list.tail;
    if (list.tail != nullptr) list.tail->next = nodeNew;
    if (list.head == nullptr) list.head = nodeNew;
    list.tail = nodeNew;
    ++list.size;
}


OrderNode* findByNumber(const OrderList &list, int number) {
    OrderNode* node = list.head;
    while (node != nullptr && node->order.number != number) {
        node = node->next;
    }
    return node;
}


void deleteByNumber(OrderList &list, int number) {
    OrderNode* node = findByNumber(list, number);
    if (node == nullptr) return;

    OrderNode* node_next = node->next;
    OrderNode* node_prev = node->prev;
    if (node_next != nullptr) node_next->prev = node_prev;
    if (node_prev != nullptr) node_prev->next = node_next;
    if (list.head == node) list.head = node_next;
    if (list.tail == node) list.tail = node_prev;
    
    delete node;
    --list.size;
}

void reverse(OrderList &list) {
    OrderNode* node = list.head;
    
    while (node != nullptr) {
        OrderNode* nodeNext = node->next;

        node->next = node->prev;
        node->prev = nodeNext;

        if (nodeNext == nullptr) break;
        node = nodeNext;
    }

    list.tail = list.head;
    list.head = node;
}


void masterClear(Master* master, int count) {
    for (int i = 0; i < count; ++i) {
        Master* masterNext = master->next;
        delete master;
        master = masterNext;
    }
}


bool isNameValid(const char* arr, int size) {
    for (int i = 0; i < size; ++i) {
        if (isalpha((unsigned char)*(arr+i)) == false) return false;
    }
    return true;
}


bool isNameUnique(Master* master, int count, const char* name) {
    for (int i = 0; i < count; ++i) {
        if (strcmp(name, master->name) == 0) return false;
        master = master->next;
    }
    return true;
}


bool isNumberValid(char* arr, int size, int digitsCount) {
    if (size != digitsCount) return false;
    for (int i = 0; i < size; ++i)
        if (isdigit((unsigned char)*(arr+i)) == false) return false;
    return true;
}


int ctoi(const char* c, int size) {
    int value = 0;
    int multiplier = 1;
    for (int i = 0; i < size; ++i) {
        value += (*(c+size-1-i) - '0') * multiplier;
        multiplier *= 10;
    }
    return value; 
}

int toDay(char* arr) { return ctoi(arr, 2); }
int toMonth(char* arr) { return ctoi(arr+3, 2); }
int toYear(char* arr) { return ctoi(arr+6, 4); }


bool isDateValid(char* arr, int size) {
    if (size != 10) return false;
    
    for (int i = 0; i < 2; ++i) if (isdigit((unsigned char)*(arr+i)) == false) return false;
    if (*(arr+2) != '.') return false;
    for (int i = 3; i < 5; ++i) if (isdigit((unsigned char)*(arr+i)) == false) return false;
    if (*(arr+5) != '.') return false;
    for (int i = 6; i < 10; ++i) if (isdigit((unsigned char)*(arr+i)) == false) return false;

    int day = toDay(arr);
    int month = toMonth(arr);
    int year = toYear(arr);

    if (month < 1 || month > 12 || day < 1 || year < 2000 || year > 2099) return false;

    // лютий
    if (month == 2) {
        // високосний
        if (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)) {
            if (day > 29) return false;
        } else if (day > 28) return false;
    } else if (month == 4 || month == 6 || month == 9 || month == 11) {
        if (day > 30) return false;
    } else if (day > 31) return false;

    return true;
}


bool isNumberError() {
    if (cin.fail()) {
        cin.clear();
        cin.ignore(256, '\n');
        cout << "Помилка: введено не число\n";
        return true;
    }
    return false;
}


bool isSerialNumberValid(char* arr, int size) {
    if (size == 0 || size > 11) return false;
    for (int i = 0; i < size; ++i) {
        unsigned char c = *(arr+i);
        if (isupper(c) == false && isdigit(c) == false) return false;
    }
    return true;
}


bool isBadResult(long long v) {
    if (v < 0LL) {
        cout << "Помилка: від'ємний проміжний результат\n";
        return true;
    } else if (v > 10000000LL) {
        cout << "Помилка: число або проміжний результат понад 100000.00 грн\n";
        return true;
    }
    return false;
}


bool isMoneyInputValid(const char* arr, int size) {
    int pointCount = 0;
    int digitCount = 0;
    int digitAfterPointCount = 0;
    for (int i = 0; i < size; ++i) {
        char c = *(arr+i);
        if (c == '.') {
            if (++pointCount > 1) return false;
        } else if (isdigit((unsigned char)c)) {
            if (++digitCount > 6) return false;
            if (pointCount == 1 && ++digitAfterPointCount > 2) return false;
        } else { return false; }
    }
    return true;
}


bool evalRPN(const char *expr, Money &res) {
    const char* el = expr;
    long long v = 0;
    long long v1, v2;
    NumberList numberList;
    while (true) {
        const char* el0 = el;

        while (*el != ' ' && *el != '\n' && *el != '\0') {
            ++el;
        }

        int len = el - el0;
        if (len == 0) { ++el; continue; }

        bool isOperation = false;
        if (len == 1) {
            if (*el0 == '+') {
                if (numberList.size >= 2) {
                    v2 = numberList.head->value; numberList.popFront();
                    v1 = numberList.head->value; numberList.popFront();
                    v = v1 + v2; 
                    if (isBadResult(v)) return false;
                    numberList.insert(v);
                    isOperation = true;
                } else {
                    cout << "Помилка: нестача чисел для операції +\n";
                    return false;
                }
            }
            else if (*el0 == '-') {
                if (numberList.size >= 2) {
                    v2 = numberList.head->value; numberList.popFront();
                    v1 = numberList.head->value; numberList.popFront();
                    v = v1 - v2; 
                    if (isBadResult(v)) return false;
                    numberList.insert(v);
                    isOperation = true;
                } else {
                    cout << "Помилка: нестача чисел для операції -\n";
                    return false;
                }
            }
            else if (*el0 == '*') {
                if (numberList.size >= 2) {
                    v2 = numberList.head->value; numberList.popFront();
                    if (v2 % 100 == 0) {
                        v2 /= 100;
                    } else {
                        cout << "Помилка: неправильний множник\n";
                        return false;
                    } 
                    v1 = numberList.head->value; numberList.popFront();
                    v = v1 * v2;
                    if (isBadResult(v)) return false;
                    numberList.insert(v);
                    isOperation = true;
                } else {
                    cout << "Помилка: нестача чисел для операції *\n";
                    return false;
                }
            }
        }

        if (isOperation == false) {
            if (isMoneyInputValid(el0, len)) {
                const char* elPoint = el0;
                for (int i = 0; i < len; ++i) {
                    if (*elPoint == '.') break;
                    else ++elPoint;
                }
                if (elPoint == el-1) {
                    cout << "Помилка: наявна крапка, але цифри після неї відсутні\n";
                    return false;
                }
                v = 100LL * ctoi(el0, elPoint-el0) + 1LL * ctoi(elPoint+1, el-elPoint-1);
                if (isBadResult(v)) return false;
                numberList.insert(v);
            } else {
                cout << "Помилка: невідомий токен\n";
                return false;
            }
        }

        if (*el == '\0') {
            break;
        } else { ++el; }
    }
    if (numberList.size > 1) {
        cout << "Помилка: зайві числа в стеку\n";
        return false;
    }
    if (numberList.head == nullptr) {
        cout << "Помилка: числа відсутні\n";
        return false;
    }
    v = numberList.head->value;
    if (v == 0) {
        cout << "Помилка: кінцевий результат 0.00 грн\n";
        return false;
    }
    
    res.hrn = v / 100;
    res.kop = v % 100;
    return true;
}





void menu_add_order(OrderList &orderList, QueueList &queueList, ActionList &actionList) {
    Order order;
    cout << "Ім'я клієнта: ";
    char input_buff[256];
    cin.getline(input_buff, sizeof(input_buff));
    int len = strlen(input_buff);

    if (isNameValid(input_buff, len) == false || len == 0 || len > 15) {
        cout << "Помилка: ім'я має складатися лише з літер і кількість символів до 15\n";
        return;
    }
    strcpy(order.client.name, input_buff);


    cout << "Телефон (10 цифр): ";
    cin.getline(input_buff, sizeof(input_buff));
    if (isNumberValid(input_buff, strlen(input_buff), 10) == false || input_buff[0] != '0') {
        cout << "Помилка: номер має складатися з 10 цифр і починатися з 0\n";
        return;
    }
    strcpy(order.client.phoneNumber, input_buff);


    cout << "Дата прийому (ДД.ММ.РРРР): ";
    cin.getline(input_buff, sizeof(input_buff));

    if (isDateValid(input_buff, strlen(input_buff)) == false) {
        cout << "Помилка: введений формат дати не підтримується\n";
        return;
    }
    order.date = Date{toDay(input_buff), toMonth(input_buff), toYear(input_buff)};


    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    int v;
    cin >> v;
    if (isNumberError()) { return; }
    else if (v < 1 || v > 3) {
        cout << "Помилка: число має бути в діапазоні 1-3\n";
        return;
    }
    cin.ignore(256, '\n');
    if (v == 1) {
        cout << "Останні 6 цифр ІМЕІ: ";
        cin.getline(input_buff, sizeof(input_buff));
        if (isNumberValid(input_buff, strlen(input_buff), 6) == false) {
            cout << "Помилка: введено не 6 цифр\n";
            return;
        }
        order.deviceType = DeviceType::PHONE;
        order.deviceInfo.imei = ctoi(input_buff, 6);

    } else if (v == 2) {
        cout << "Серійний номер (1-11 літер і цифр): ";
        cin.getline(input_buff, sizeof(input_buff));
        if (isSerialNumberValid(input_buff, strlen(input_buff)) == false) {
            cout << "Помилка: серійний номер має складатися з 1-11 великих літер і цифр\n";
            return;
        }
        order.deviceType = DeviceType::LAPTOP;
        strcpy(order.deviceInfo.serial, input_buff);
    
    } else if (v == 3) {
        cout << "Діагональ (19-100) дюймів: ";
        cin >> v;
        if (isNumberError()) { return; }
        else if (v < 19 || v > 100) {
            cout << "Помилка: діагональ має бути в діапазоні 19-100 дюймів\n";
            return;
        }
        cin.ignore(256, '\n');
        order.deviceType = DeviceType::TV;
        order.deviceInfo.inches = v;
    }
    

    cout << "Опис несправності: ";
    cin.getline(input_buff, sizeof(input_buff));
    len = strlen(input_buff);
    if (len == 0 || len > 80) {
        cout << "Помилка: опис має складатися з 1-80 символів\n";
        return;
    }
    strcpy(order.description, input_buff);


    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    cin >> v;
    if (isNumberError()) { return; }
    else if (v < 1 || v > 3) {
        cout << "Помилка: число має бути в діапазоні 1-3\n";
        return;
    }
    cin.ignore(256, '\n');
    order.priority = v;


    cout << "Вартість (обернений польський запис): ";
    cin.getline(input_buff, sizeof(input_buff));
    
    order.money = Money{0,0};
    if (evalRPN(input_buff, order.money) == false) return;
    int number = orderList.numberCounter++;
    order.number = number;
    order.status = Status::WAITING;
    pushBack(orderList, order);

    QNode qnode{number, order.priority};
    int pos = queueList.insert(qnode);
    
    ActionNode actionNode;
    actionNode.type = ActionType::ADD_ORDER;
    actionNode.data.addActionData.orderNumber = number;
    actionList.pushFront(actionNode);

    cout << "Замовлення №" << number << " додано: вартість " << order.money << " грн, у черзі на ремонт: " << pos+1 << ".\n";
}





void menu_show_orders(OrderList &orderList, QueueList &queueList) {
    if (orderList.size == 0) {
        cout << "Список пустий.\n";
        return;
    }
    cout << "+-----+-----------------+------------+------------+--------+-----------------+----+---------+-----------+\n"
         << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі          | Пр | Статус  |  Вартість |\n"
         << "+-----+-----------------+------------+------------+--------+-----------------+----+---------+-----------+\n";

    OrderNode* node = orderList.head;
    while (node != nullptr) {
        cout << node->order;
        node = node->next;
    }

    cout << "+-----+-----------------+------------+------------+--------+-----------------+----+---------+-----------+\n";
    cout << "Усього замовлень: " << orderList.size << ", у черзі на ремонт: " << queueList.size << '\n';
}





void menu_give_order_master(OrderList &orderList, QueueList &queueList, Master *&currMaster, ActionList &actionList) {
    QNode* node = queueList.head;
    if (node == nullptr) {
        cout << "Помилка: немає замовлень для видачі\n";
        return;
    }
    OrderNode* orderNode = findByNumber(orderList, node->orderNumber);
    if (orderNode == nullptr) {
        cout << "Помилка: замовлення не знайдено\n";
        return;
    }
    Order* order = &orderNode->order;
    strcpy(order->masterName, currMaster->name);
    order->status = Status::REPAIR;
    queueList.popFront();

    ActionNode actionNode;
    actionNode.type = ActionType::GIVE_MASTER;

    ActionData actionData;
    actionData.giveMasterActionData.master = currMaster;
    actionData.giveMasterActionData.orderNumber = order->number;

    actionNode.data = actionData;
    actionList.pushFront(actionNode);

    currMaster = currMaster->next;

    cout << "Замовлення №" << order->number << " (пріоритет " << order->priority << ") передано майстру " << order->masterName << ".\n"
        "Несправність: " << order->description << "\nУ черзі залишилось: " << queueList.size << "\n";
}


Master* findMaster(Master* master, const char* name) {
    Master* master0 = master;
    while (strcmp(master->name, name) != 0) {
        master = master->next;
        if (master == master0) break;
    }
    return master;
}





void menu_finish_repair(OrderList &orderList, Master* master, ActionList &actionList) {
    cout << "Номер замовлення: ";
    int v;
    cin >> v;
    if (isNumberError()) { return; }
    cin.ignore(256, '\n');
    OrderNode* orderNode = findByNumber(orderList, v);

    if (orderNode == nullptr) {
        cout << "Помилка: замовлення не знайдено\n";
        return;
    }
    if (orderNode->order.status != Status::REPAIR) {
        cout << "Помилка: замовлення не на ремонті\n";
        return;
    }
    orderNode->order.status = Status::DONE;
    master = findMaster(master, orderNode->order.masterName);
    if (master == nullptr) {
        cout << "Помилка: майстера не знайдено\n";
        return;
    }
    master->revenue = master->revenue + orderNode->order.money;

    ActionNode actionNode;
    actionNode.type = ActionType::FINISH_REPAIR;

    ActionData actionData;
    strcpy(actionData.finishRepairActionData.masterName, orderNode->order.masterName);
    actionData.finishRepairActionData.money = orderNode->order.money;
    actionData.finishRepairActionData.orderNumber = v;

    actionNode.data = actionData;
    actionList.pushFront(actionNode);

    cout << "Ремонт замовлення №" << v << " завершено. Майстер " << orderNode->order.masterName 
        << ": виконано " << ++master->repairs << ", виручка " << orderNode->order.money << " грн.\n";
}





void menu_delete_order(OrderList &orderList, QueueList &queueList, ActionList &actionList) {
    cout << "Номер замовлення: ";
    int v;
    cin >> v;
    if (isNumberError()) { return; }
    cin.ignore(256, '\n');
    int orderNumber = v;

    OrderNode* orderNode = findByNumber(orderList, orderNumber);
    if (orderNode == nullptr) {
        cout << "Помилка: замовлення не знайдено\n";
        return;
    }
    if (orderNode->order.status != Status::WAITING) {
        cout << "Помилка: замовлення не в черзі\n";
        return;
    }
    
    ActionNode actionNode;
    actionNode.type = ActionType::DELETE_ORDER;

    ActionData actionData;
    actionData.deleteActionData.orderDeleted = orderNode->order;
    
    actionNode.data = actionData;
    actionList.pushFront(actionNode);

    deleteByNumber(orderList, orderNumber);
    queueList.deleteByNumber(orderNumber);
    cout << "Замовлення №" << orderNumber << " видалено. У журналі: " << orderList.size << ", у черзі: " << queueList.size << ".\n";
}





void menu_cancel_last_action(OrderList &orderList, QueueList &queueList, Master *&currMaster, ActionList &actionList) {
    if (actionList.size == 0) {
        cout << "Нема що скасовувати\n";
        return;
    }

    ActionType actionType = actionList.head->type;
    ActionData data = actionList.head->data;
    actionList.popFront();
    if (actionType == ActionType::ADD_ORDER) {
        deleteByNumber(orderList, data.addActionData.orderNumber);
        queueList.deleteByNumber(data.addActionData.orderNumber);

        cout << "Скасовано замовлення №" << data.addActionData.orderNumber << "\n";
    } 
    else if (actionType == ActionType::GIVE_MASTER) {
        OrderNode* node = findByNumber(orderList, data.giveMasterActionData.orderNumber);
        if (node == nullptr) {
            cout << "Помилка: при спробі скасувати видачу замовлення не знайдено замовлення\n";
            return;
        }
        node->order.status = Status::WAITING;
        // Це щоб не залишалось скасоване ім'я майстра
        node->order.masterName[0] = '\0';
        currMaster = data.giveMasterActionData.master;
        QNode qnode{node->order.number, node->order.priority};
        queueList.insert(qnode);

        cout << "Скасовано надання замовлення №" << data.giveMasterActionData.orderNumber << " майстру: " << currMaster->name << '\n';
    } 
    else if (actionType == ActionType::FINISH_REPAIR) {
        OrderNode* node = findByNumber(orderList, data.finishRepairActionData.orderNumber);
        if (node == nullptr) {
            cout << "Помилка: при спробі скасувати завершиння ремонту не знайдено замовлення\n";
            return;
        }
        node->order.status = Status::REPAIR;
        Master* master = findMaster(currMaster, data.finishRepairActionData.masterName);
        if (master == nullptr) {
            cout << "Скасування невдалось, майстра не знайдено\n";
            return;
        }
        master->revenue = master->revenue - data.finishRepairActionData.money;
        --master->repairs;

        cout << "Скасовано завершення замовлення №" << data.finishRepairActionData.orderNumber 
            << " майстром: " << master->name << " , виручка: " << master->revenue << " грн\n";
    }
    else if (actionType == ActionType::DELETE_ORDER) {
        Order order = data.deleteActionData.orderDeleted;
        pushBack(orderList, order);
        if (order.status == Status::WAITING) {
            QNode qnode{order.number, order.priority};
            queueList.insert(qnode);
        }

        cout << "Скасовано видалення замовлення №" << order.number << " клієнта: " 
            << order.client.name << " з номером: " << order.client.phoneNumber << '\n';
    } 
    else if (actionType == ActionType::REVERSE_LIST) {
        reverse(orderList);
        cout << "Скасовано розворот журналу\n";
    }
}


void sortBubble(Order** orderArray, int size) {
    for (int i = 0; i < size; ++i) {
        for (int j = size-i-1; j > 0; --j) {
            if (orderArray[j-1]->money < orderArray[j]->money) {
                Order* t = orderArray[j];
                orderArray[j] = orderArray[j-1];
                orderArray[j-1] = t;
            }
        }
    }
}


Money revenue(OrderNode* node) {
    if (node == nullptr) return Money{0,0};
    if (node->order.status == Status::DONE)
        return node->order.money + revenue(node->next);
    return revenue(node->next);
}





void menu_report(OrderList &orderList, Master* master, int masterCount) {
    int size = orderList.size;
    if (size == 0) {
        cout << "Замовлень немає.\n";
        return;
    }
    cout << "Замовлення за вартістю:\n";
    Order **orderArray = new Order*[size];
    OrderNode* node = orderList.head;
    for (int i = 0; i < size; ++i) {
        orderArray[i] = &node->order;
        node = node->next;
    }

    sortBubble(orderArray, size);

    for (int i = 0; i < size; ++i) {
        Order order = *orderArray[i];
        cout << "  №" << order.number << right << setfill(' ') << setw(9) << order.money << "  ";
        if (order.status == Status::DONE) cout << "DONE   ";
        else if (order.status == Status::REPAIR) cout << "REPAIR ";
        else if (order.status == Status::WAITING) cout << "WAITING";
        cout << '\n';
    }

    Money diffMinMax = orderArray[0]->money - orderArray[size-1]->money;
    cout << "Різниця між найдорожчим і найдешевшим: " << diffMinMax << " грн\n";
    cout << "Виручка за завершеними ремонтами: " << revenue(orderList.head) << '\n';
    cout << "Майстри, починаючи з наступного в черзі:\n";

    for (int i = 0; i < masterCount; ++i) {
        cout << "  " << setfill(' ') << left << setw(24) << master->name << "виконано: " << master->repairs << " виручка: " << master->revenue << " грн\n";
        master = master->next;
    }

    delete[] orderArray;
}





void menu_reverse_list(OrderList &orderList, ActionList &actionList) {
    if (orderList.size == 0) {
        cout << "Журнал пустий.\n";
        return;
    }
    reverse(orderList);

    ActionNode actionNode;
    actionNode.type = ActionType::REVERSE_LIST;
    actionList.pushFront(actionNode);

    cout << "Журнал розвернуто: тепер першим іде замовлення №" << orderList.head->order.number 
        << ", останнім №" << orderList.tail->order.number << ".\n";
}










int main() {
    // Ввід майстрів
    cout << "Кількість майстрів (від 1 до 5): ";
    int n;
    cin >> n; // 1-5
    if (cin.fail() || n < 1 || n > 5) {
        cout << "Некоректний ввід\n";
        return 0;
    }

    cin.ignore(256, '\n');
    cout << "Імена майстрів через пробіл: ";   

    char input_buff[256];
    cin.getline(input_buff, sizeof(input_buff));

    if (cin.fail()) {
        cin.clear();
        cin.ignore(256, '\n');
        cout << "Помилка: ввід завеликий.\n";
        return 0;
    }

    bool is_input_okay = true;

    char* el = input_buff;
    Master* master;
    Master* masterStart = nullptr;
    master = nullptr;

    int masterCount = 0;
    //                 <= для того чи нема мастера хоча б на 1 більше
    while (masterCount <= n) {
        if (masterCount == n) { is_input_okay = false; break; }
        char* el0 = el;

        while (*el != '\0' && *el != ' ' && *el != '\n') {
            ++el;
        }
        
        int word_size = el - el0;
        if (word_size == 0) {
            if (*el == '\0') { break; }
            else {++el; continue; }
        }

        if (isNameValid(el0, word_size) == false || word_size > 23) {
            cout << "Помилка: некоректний ввід імені майстра, або завеликий(>23 символів).\n";
            masterClear(masterStart, masterCount);
            return 0;
        }

        // Перевірка одного й того імені
        char name[24];
        for (int i = 0; i < word_size; ++i) 
            name[i] = *(el0+i);
        name[word_size] = '\0';
        if (isNameUnique(masterStart, masterCount, name) == false) {
            cout << "Помилка: повторювані імена.\n";
            masterClear(masterStart, masterCount);
            return 0;
        }

        Master* masterNew = new Master;
        strncpy(masterNew->name, el0, word_size);
        masterNew->name[word_size] = '\0';

        if (master == nullptr) masterStart = masterNew;
        else master->next = masterNew;

        master = masterNew;
        master->next = masterStart;
        ++masterCount;

        if (*el == '\0') {
            if (masterCount != n) is_input_okay = false;
            break;
        } else { ++el; }
    }

    if (is_input_okay == false) {
        cout << "Помилка: кількість введених майстрів (" << masterCount << ") не відповідає зазначеній (" << n << ").\n";
        masterClear(masterStart, masterCount);
        return 0;
    }

    OrderList orderList;
    QueueList queueList;
    ActionList actionList;
    

    bool menu = true;
    while (menu) {
        cout << 
        "1 - Додати замовлення\n"
        "2 - Журнал замовлень\n"
        "3 - Видати замовлення майстру\n"
        "4 - Завершити ремонт\n"
        "5 - Видалити замовлення\n"
        "6 - Скасувати останню дію\n"
        "7 - Звіт\n"
        "8 - Розвернути журнал\n"
        "0 - Вийти\n"
        "Ваш вибір: ";

        int v;
        cin >> v;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(256, '\n');
            cout << "Помилка: введіть номер пункту меню.\n";
            continue;
        }
        else if (v < 0 || v > 8) {
            cout << "Помилка: пункту " << v << " немає в меню.\n";
            continue;
        }
        cin.ignore(256, '\n');

        if (v == 1) {
            menu_add_order(orderList, queueList, actionList);
        } 
        else if (v == 2) {
            menu_show_orders(orderList, queueList);
        }
        else if (v == 3) {
            menu_give_order_master(orderList, queueList, master, actionList);
        }
        else if (v == 4) {
            menu_finish_repair(orderList, master, actionList);
        }
        else if (v == 5) {
            menu_delete_order(orderList, queueList, actionList);
        }
        else if (v == 6) {
            menu_cancel_last_action(orderList, queueList, master, actionList);
        }
        else if (v == 7) {
            menu_report(orderList, master, masterCount);
        }
        else if (v == 8) {
            menu_reverse_list(orderList, actionList);
        }
        else {
            menu = false;
        }
    }

    masterClear(masterStart, masterCount);

    return 0;
}
