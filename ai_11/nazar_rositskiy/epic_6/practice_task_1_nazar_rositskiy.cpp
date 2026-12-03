#include <iostream>
#include <cstring>
#include <cctype>
#include <iomanip>
#include <cstdio>

using namespace std;



enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionType { ADD, REMOVE };

struct Money {
    int hrn;
    int kop;
};

Money operator+(const Money& a, const Money& b) {
    int total = (a.hrn * 100 + a.kop) + (b.hrn * 100 + b.kop);
    return Money{total / 100, total % 100};
}

Money operator-(const Money& a, const Money& b) {
    int total = (a.hrn * 100 + a.kop) - (b.hrn * 100 + b.kop);
    if (total < 0) {
        total = 0;
    }
    return Money{total / 100, total % 100};
}

Money operator*(const Money& a, int k) {
    long long total = (a.hrn * 100LL + a.kop) * k;
    int h = static_cast<int>(total / 100);
    int c = static_cast<int>(total % 100);
    return Money{h, c};
}

bool operator<(const Money& a, const Money& b) {
    return (a.hrn * 100 + a.kop) < (b.hrn * 100 + b.kop);
}

ostream& operator<<(ostream& os, const Money& m) {
    os << m.hrn << '.' << (m.kop < 10 ? "0" : "") << m.kop;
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

struct Master {
    char name[24];
    int completed;
    Money revenue;
    Master* next;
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

ostream& operator<<(ostream& os, const Order& o) {
    char dateBuf[16];
    snprintf(dateBuf, sizeof(dateBuf), "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);

    const char* typeStr = "";
    char detBuf[24];
    if (o.type == DeviceType::PHONE) {
        typeStr = "PHONE";
        snprintf(detBuf, sizeof(detBuf), "IMEI %06d", o.info.imei);
    } else if (o.type == DeviceType::LAPTOP) {
        typeStr = "LAPTOP";
        snprintf(detBuf, sizeof(detBuf), "SN %s", o.info.serial);
    } else {
        typeStr = "TV";
        snprintf(detBuf, sizeof(detBuf), "%d inch", o.info.inches);
    }

    const char* statusStr = "";
    if (o.status == Status::WAITING) {
        statusStr = "WAITING";
    } else if (o.status == Status::REPAIR) {
        statusStr = "REPAIR";
    } else {
        statusStr = "DONE";
    }

    char priceBuf[16];
    snprintf(priceBuf, sizeof(priceBuf), "%d.%02d", o.price.hrn, o.price.kop);

    os << "| " << right << setw(3) << o.id
       << " | " << left << setw(15) << o.client.name
       << " | " << left << setw(10) << o.client.phone
       << " | " << left << setw(10) << dateBuf
       << " | " << left << setw(6) << typeStr
       << " | " << left << setw(14) << detBuf
       << " | " << right << setw(2) << o.priority
       << " | " << left << setw(7) << statusStr
       << " | " << right << setw(9) << priceBuf << " |";
    return os;
}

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

struct Action {
    ActionType type;
    Order order;
    Action* next;
};

struct RPNNode {
    long long kop;
    RPNNode* next;
};





OrderNode* appendOrder(OrderList& list, const Order& ord) {
    OrderNode* node = new OrderNode{ord, list.tail, nullptr};
    if (list.tail) {
        list.tail->next = node;
    } else {
        list.head = node;
    }
    list.tail = node;
    list.size++;
    return node;
}

void enqueueOrder(QNode*& qHead, int& qSize, Order* ord) {
    QNode* node = new QNode{ord, nullptr};
    if (!qHead || ord->priority > qHead->order->priority) {
        node->next = qHead;
        qHead = node;
    } else {
        QNode* curr = qHead;
        while (curr->next && curr->next->order->priority >= ord->priority) {
            curr = curr->next;
        }
        node->next = curr->next;
        curr->next = node;
    }
    qSize++;
}

Order* dequeueOrder(QNode*& qHead, int& qSize) {
    if (!qHead) {
        return nullptr;
    }
    QNode* tmp = qHead;
    Order* ord = tmp->order;
    qHead = qHead->next;
    delete tmp;
    qSize--;
    return ord;
}

void pushAction(Action*& top, ActionType type, const Order& ord) {
    top = new Action{type, ord, top};
}

bool popAction(Action*& top, Action& out) {
    if (!top) {
        return false;
    }
    Action* tmp = top;
    out = *top;
    top = top->next;
    delete tmp;
    return true;
}

Master* createMastersRing(char names[][24], int n) {
    Master* head = nullptr;
    Master* tail = nullptr;
    for (int i = 0; i < n; i++) {
        Master* m = new Master;
        strcpy(m->name, names[i]);
        m->completed = 0;
        m->revenue = Money{0, 0};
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

void freeMastersRing(Master*& current) {
    if (!current) {
        return;
    }
    Master* curr = current->next;
    while (curr != current) {
        Master* tmp = curr;
        curr = curr->next;
        delete tmp;
    }
    delete current;
    current = nullptr;
}

OrderNode* findById(const OrderList& list, int id) {
    OrderNode* curr = list.head;
    while (curr != nullptr) {
        if (curr->data.id == id) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

Master* findMasterByName(Master* ringStart, const char* name) {
    if (!ringStart) {
        return nullptr;
    }
    Master* curr = ringStart;
    do {
        if (strcmp(curr->name, name) == 0) {
            return curr;
        }
        curr = curr->next;
    } while (curr != ringStart);
    return nullptr;
}

void removeOrderNode(OrderList& list, OrderNode* node) {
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
    list.size--;
}

bool removeFromQueue(QNode*& qHead, int& qSize, const Order* target) {
    QNode* curr = qHead;
    QNode* prev = nullptr;
    while (curr != nullptr) {
        if (curr->order == target) {
            if (prev) {
                prev->next = curr->next;
            } else {
                qHead = curr->next;
            }
            delete curr;
            qSize--;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

void pushRPN(RPNNode*& top, long long kop) {
    top = new RPNNode{kop, top};
}

bool popRPN(RPNNode*& top, long long& kop) {
    if (!top) {
        return false;
    }
    RPNNode* tmp = top;
    kop = top->kop;
    top = top->next;
    delete tmp;
    return true;
}

void clearRPN(RPNNode*& top) {
    long long dummy;
    while (popRPN(top, dummy)) {
    }
}




bool evalRPN(const char* expr, Money& res) {
    RPNNode* top = nullptr;
    int count = 0;
    int i = 0;

    while (expr[i] != '\0') {
        while (expr[i] == ' ') {
            i++;
        }
        if (expr[i] == '\0') {
            break;
        }

        if ((expr[i] == '+' || expr[i] == '-' || expr[i] == '*') &&
            (expr[i + 1] == ' ' || expr[i + 1] == '\0')) {
            char op = expr[i++];

            if (count < 2) {
                cout << "Помилка: не вистачає чисел для операції." << endl;
                clearRPN(top);
                return false;
            }

            long long b = 0;
            long long a = 0;
            popRPN(top, b);
            popRPN(top, a);
            count -= 2;

            long long step = 0;
            if (op == '+') {
                step = a + b;
            } else if (op == '-') {
                step = a - b;
                if (step < 0) {
                    cout << "Помилка: проміжний результат від'ємний." << endl;
                    clearRPN(top);
                    return false;
                }
            } else if (op == '*') {
                if (b % 100 != 0 || b < 100 || b > 10000) {
                    cout << "Помилка: множник має бути цілим числом від 1 до 100." << endl;
                    clearRPN(top);
                    return false;
                }
                step = a * (b / 100);
            }

            if (step > 10000000) {
                cout << "Помилка: сума перевищує 100000.00 грн." << endl;
                clearRPN(top);
                return false;
            }

            pushRPN(top, step);
            count++;
        } else if (expr[i] >= '0' && expr[i] <= '9') {
            long long hrn = 0;
            int hrnDigits = 0;

            while (expr[i] >= '0' && expr[i] <= '9') {
                hrn = hrn * 10 + (expr[i++] - '0');
                hrnDigits++;
            }

            if (hrnDigits > 6) {
                cout << "Помилка: сума перевищує 100000.00 грн." << endl;
                clearRPN(top);
                return false;
            }

            long long kop = 0;
            if (expr[i] == '.') {
                i++;
                int kopDigits = 0;
                if (expr[i] >= '0' && expr[i] <= '9') {
                    kop += (expr[i++] - '0') * 10;
                    kopDigits++;
                }
                if (expr[i] >= '0' && expr[i] <= '9') {
                    kop += (expr[i++] - '0');
                    kopDigits++;
                }
                if (kopDigits == 0) {
                    cout << "Помилка: після крапки мають бути цифри." << endl;
                    clearRPN(top);
                    return false;
                }
            }

            if (expr[i] != ' ' && expr[i] != '\0') {
                cout << "Помилка: некоректний запис числа." << endl;
                clearRPN(top);
                return false;
            }

            long long val = hrn * 100 + kop;
            if (val > 10000000) {
                cout << "Помилка: сума перевищує 100000.00 грн." << endl;
                clearRPN(top);
                return false;
            }

            pushRPN(top, val);
            count++;
        } else {
            cout << "Помилка: невідомий символ у виразі." << endl;
            clearRPN(top);
            return false;
        }
    }

    if (count == 0) {
        cout << "Помилка: порожній вираз." << endl;
        return false;
    }
    if (count > 1) {
        cout << "Помилка: не вистачає знаків операцій." << endl;
        clearRPN(top);
        return false;
    }

    long long total = 0;
    popRPN(top, total);
    if (total == 0) {
        cout << "Помилка: вартість не може дорівнювати 0.00 грн." << endl;
        return false;
    }

    int h = static_cast<int>(total / 100);
    int k = static_cast<int>(total % 100);
    res = Money{h, k};
    return true;
}

Money revenue(const OrderNode* p) {
    if (p == nullptr) {
        return Money{0, 0};
    }
    Money rest = revenue(p->next);
    if (p->data.status == Status::DONE) {
        return p->data.price + rest;
    }
    return rest;
}

void menu1(OrderList& list, QNode*& qHead, int& qSize, Action*& history, int& nextId) {
    char buf[256];
    Order ord;
    ord.status = Status::WAITING;
    ord.masterName[0] = '\0';

    cout << "Ім'я клієнта: ";
    cin.getline(buf, sizeof(buf));
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: ім'я має бути від 1 до 15 символів." << endl;
        return;
    }
    int len = static_cast<int>(strlen(buf));
    if (len < 1 || len > 15) {
        cout << "Помилка: ім'я має бути від 1 до 15 символів." << endl;
        return;
    }
    for (int i = 0; i < len; i++) {
        char c = buf[i];
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))) {
            cout << "Помилка: ім'я має містити лише латинські літери." << endl;
            return;
        }
    }
    strcpy(ord.client.name, buf);

    cout << "Телефон (10 цифр): ";
    cin.getline(buf, sizeof(buf));
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: телефон має мати 10 цифр і починатися з 0." << endl;
        return;
    }
    if (strlen(buf) != 10 || buf[0] != '0') {
        cout << "Помилка: телефон має мати 10 цифр і починатися з 0." << endl;
        return;
    }
    for (int i = 0; i < 10; i++) {
        if (buf[i] < '0' || buf[i] > '9') {
            cout << "Помилка: телефон має містити лише цифри." << endl;
            return;
        }
    }
    strcpy(ord.client.phone, buf);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    cin.getline(buf, sizeof(buf));
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: формат дати має бути ДД.ММ.РРРР." << endl;
        return;
    }
    if (strlen(buf) != 10 || buf[2] != '.' || buf[5] != '.') {
        cout << "Помилка: формат дати має бути ДД.ММ.РРРР." << endl;
        return;
    }
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) {
            continue;
        }
        if (buf[i] < '0' || buf[i] > '9') {
            cout << "Помилка: дата має містити лише цифри та крапки." << endl;
            return;
        }
    }
    int d = (buf[0] - '0') * 10 + (buf[1] - '0');
    int m = (buf[3] - '0') * 10 + (buf[4] - '0');
    int y = (buf[6] - '0') * 1000 + (buf[7] - '0') * 100 + (buf[8] - '0') * 10 + (buf[9] - '0');

    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0)) {
        daysInMonth[2] = 29;
    }
    if (y < 2000 || y > 2099 || m < 1 || m > 12 || d < 1 || d > daysInMonth[m]) {
        cout << "Помилка: неіснуюча дата." << endl;
        return;
    }
    ord.date = Date{d, m, y};

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    cin.getline(buf, sizeof(buf));
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: оберіть 1, 2 або 3." << endl;
        return;
    }
    if (strlen(buf) != 1 || buf[0] < '1' || buf[0] > '3') {
        cout << "Помилка: оберіть 1, 2 або 3." << endl;
        return;
    }
    ord.type = static_cast<DeviceType>(buf[0] - '0');

    if (ord.type == DeviceType::PHONE) {
        cout << "Останні 6 цифр IMEI: ";
        cin.getline(buf, sizeof(buf));
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка: потрібно рівно 6 цифр." << endl;
            return;
        }
        if (strlen(buf) != 6) {
            cout << "Помилка: потрібно рівно 6 цифр." << endl;
            return;
        }
        int imei = 0;
        for (int i = 0; i < 6; i++) {
            if (buf[i] < '0' || buf[i] > '9') {
                cout << "Помилка: IMEI має містити лише цифри." << endl;
                return;
            }
            imei = imei * 10 + (buf[i] - '0');
        }
        ord.info.imei = imei;
    } else if (ord.type == DeviceType::LAPTOP) {
        cout << "Серійний номер: ";
        cin.getline(buf, sizeof(buf));
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка: серійний номер має бути від 1 до 11 символів." << endl;
            return;
        }
        int sLen = static_cast<int>(strlen(buf));
        if (sLen < 1 || sLen > 11) {
            cout << "Помилка: серійний номер має бути від 1 до 11 символів." << endl;
            return;
        }
        for (int i = 0; i < sLen; i++) {
            char c = buf[i];
            if (!((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))) {
                cout << "Помилка: лише великі латинські літери та цифри." << endl;
                return;
            }
        }
        strcpy(ord.info.serial, buf);
    } else {
        cout << "Діагональ екрана (дюйми): ";
        cin.getline(buf, sizeof(buf));
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка: діагональ має бути від 19 до 100 дюймів." << endl;
            return;
        }
        int tLen = static_cast<int>(strlen(buf));
        if (tLen < 2 || tLen > 3) {
            cout << "Помилка: діагональ має бути від 19 до 100 дюймів." << endl;
            return;
        }
        int inches = 0;
        for (int i = 0; i < tLen; i++) {
            if (buf[i] < '0' || buf[i] > '9') {
                cout << "Помилка: введіть ціле число." << endl;
                return;
            }
            inches = inches * 10 + (buf[i] - '0');
        }
        if (inches < 19 || inches > 100) {
            cout << "Помилка: діагональ має бути від 19 до 100 дюймів." << endl;
            return;
        }
        ord.info.inches = inches;
    }

    cout << "Опис несправності: ";
    cin.getline(buf, sizeof(buf));
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: опис має бути від 1 до 80 символів." << endl;
        return;
    }
    int pLen = static_cast<int>(strlen(buf));
    if (pLen < 1 || pLen > 80) {
        cout << "Помилка: опис має бути від 1 до 80 символів." << endl;
        return;
    }
    strcpy(ord.problem, buf);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    cin.getline(buf, sizeof(buf));
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl;
        return;
    }
    if (strlen(buf) != 1 || buf[0] < '1' || buf[0] > '3') {
        cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl;
        return;
    }
    ord.priority = buf[0] - '0';

    cout << "Вартість (обернений польський запис): ";
    cin.getline(buf, sizeof(buf));
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: занадто довгий вираз." << endl;
        return;
    }
    if (!evalRPN(buf, ord.price)) {
        return;
    }

    ord.id = nextId++;
    OrderNode* node = appendOrder(list, ord);
    enqueueOrder(qHead, qSize, &node->data);
    pushAction(history, ActionType::ADD, ord);

    cout << "Замовлення №" << ord.id << " додано: вартість " << ord.price
         << " грн, у черзі на ремонт: " << qSize << "." << endl;
}

void menu2(const OrderList& list, int qSize) {
    if (list.size == 0) {
        cout << "Журнал порожній." << endl;
        return;
    }

    const char* border = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << border << endl;
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |" << endl;
    cout << border << endl;

    OrderNode* curr = list.head;
    while (curr != nullptr) {
        cout << curr->data << endl;
        curr = curr->next;
    }

    cout << border << endl;
    cout << "Усього замовлень: " << list.size << ", у черзі на ремонт: " << qSize << endl;
}

void menu3(QNode*& qHead, int& qSize, Master*& currentMaster) {
    if (!qHead) {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }

    Order* ord = dequeueOrder(qHead, qSize);
    ord->status = Status::REPAIR;
    strcpy(ord->masterName, currentMaster->name);

    cout << "Замовлення №" << ord->id << " (пріоритет " << ord->priority
         << ") передано майстру " << currentMaster->name << "." << endl;
    cout << "Несправність: " << ord->problem << endl;
    cout << "У черзі залишилось: " << qSize << endl;

    currentMaster = currentMaster->next;
}

void menu4(OrderList& list, Master* mastersRing) {
    char buf[64];
    cout << "Номер замовлення: ";
    cin.getline(buf, sizeof(buf));
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }

    int len = static_cast<int>(strlen(buf));
    if (len == 0 || len > 9) {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }

    int id = 0;
    for (int i = 0; i < len; i++) {
        if (buf[i] < '0' || buf[i] > '9') {
            cout << "Помилка: номер замовлення має бути цілим числом." << endl;
            return;
        }
        id = id * 10 + (buf[i] - '0');
    }

    OrderNode* node = findById(list, id);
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

    node->data.status = Status::DONE;
    Master* m = findMasterByName(mastersRing, node->data.masterName);
    if (m) {
        m->completed++;
        m->revenue = m->revenue + node->data.price;
        cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name
             << ": виконано " << m->completed << ", виручка " << m->revenue << " грн." << endl;
    }
}

void menu5(OrderList& list, QNode*& qHead, int& qSize, Action*& history) {
    char buf[64];
    cout << "Номер замовлення: ";
    cin.getline(buf, sizeof(buf));
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }

    int len = static_cast<int>(strlen(buf));
    if (len == 0 || len > 9) {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }

    int id = 0;
    for (int i = 0; i < len; i++) {
        if (buf[i] < '0' || buf[i] > '9') {
            cout << "Помилка: номер замовлення має бути цілим числом." << endl;
            return;
        }
        id = id * 10 + (buf[i] - '0');
    }

    OrderNode* node = findById(list, id);
    if (!node) {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }

    if (node->data.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }

    Order copy = node->data;
    removeFromQueue(qHead, qSize, &node->data);
    removeOrderNode(list, node);
    pushAction(history, ActionType::REMOVE, copy);

    cout << "Замовлення №" << copy.id << " видалено. У журналі: " << list.size
         << ", у черзі: " << qSize << "." << endl;
}

void menu6(OrderList& list, QNode*& qHead, int& qSize, Action*& history) {
    Action act;
    if (!popAction(history, act)) {
        cout << "Немає дій для скасування." << endl;
        return;
    }

    if (act.type == ActionType::ADD) {
        OrderNode* node = findById(list, act.order.id);
        if (node && node->data.status == Status::WAITING) {
            removeFromQueue(qHead, qSize, &node->data);
            removeOrderNode(list, node);
            cout << "Скасовано додавання замовлення №" << act.order.id
                 << ": його вилучено з журналу та черги." << endl;
        } else {
            cout << "Додавання замовлення №" << act.order.id
                 << " скасувати неможливо: його вже передано майстру." << endl;
        }
    } else {
        OrderNode* node = appendOrder(list, act.order);
        enqueueOrder(qHead, qSize, &node->data);
        cout << "Скасовано видалення замовлення №" << act.order.id
             << ": його повернуто в кінець журналу і в чергу." << endl;
    }
}

void menu7(const OrderList& list, const Master* ringStart) {
    if (list.size == 0) {
        cout << "Журнал порожній." << endl;
        return;
    }

    Order** arr = new Order*[list.size];
    OrderNode* curr = list.head;
    for (int i = 0; i < list.size; i++) {
        arr[i] = &curr->data;
        curr = curr->next;
    }


    for (int i = 0; i < list.size - 1; i++) {
        int best = i;
        for (int j = i + 1; j < list.size; j++) {
            bool higherPrice = arr[best]->price < arr[j]->price;
            bool samePriceLowerId = !(arr[j]->price < arr[best]->price) &&
                                    !(arr[best]->price < arr[j]->price) &&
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

    cout << "Замовлення за вартістю:" << endl;
    for (int i = 0; i < list.size; i++) {
        const char* statusStr = "";
        if (arr[i]->status == Status::WAITING) {
            statusStr = "WAITING";
        } else if (arr[i]->status == Status::REPAIR) {
            statusStr = "REPAIR";
        } else {
            statusStr = "DONE";
        }

        char priceBuf[16];
        snprintf(priceBuf, sizeof(priceBuf), "%d.%02d", arr[i]->price.hrn, arr[i]->price.kop);

        cout << "  №" << left << setw(5) << arr[i]->id
             << " " << right << setw(9) << priceBuf << " грн  "
             << statusStr << endl;
    }

    Money diff = arr[0]->price - arr[list.size - 1]->price;
    delete[] arr;

    cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн" << endl;
    cout << "Виручка за завершеними ремонтами: " << revenue(list.head) << " грн" << endl;

    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    if (ringStart) {
        const Master* m = ringStart;
        do {
            cout << "  " << left << setw(12) << m->name
                 << " виконано: " << m->completed
                 << ", виручка: " << m->revenue << " грн" << endl;
            m = m->next;
        } while (m != ringStart);
    }
}

void menu8(OrderList& list) {
    if (list.size == 0) {
        cout << "Журнал порожній." << endl;
        return;
    }

    OrderNode* curr = list.head;
    OrderNode* temp = nullptr;
    while (curr != nullptr) {
        temp = curr->prev;
        curr->prev = curr->next;
        curr->next = temp;
        curr = curr->prev;
    }

    temp = list.head;
    list.head = list.tail;
    list.tail = temp;

    cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head->data.id
         << ", останнім №" << list.tail->data.id << "." << endl;
}


int menu() {
    char buf[64];
    while (true) {
        cout << endl;
        cout << "1   Додати замовлення" << endl;
        cout << "2   Журнал замовлень" << endl;
        cout << "3   Видати замовлення майстру" << endl;
        cout << "4   Завершити ремонт" << endl;
        cout << "5   Видалити замовлення" << endl;
        cout << "6   Скасувати останню дію" << endl;
        cout << "7   Звіт" << endl;
        cout << "8   Розвернути журнал" << endl;
        cout << "0   Вийти" << endl;

        cin.getline(buf, sizeof(buf));
        if (cin.eof()) {
            return 0;
        }
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка: введіть номер пункту меню." << endl;
            continue;
        }

        int len = static_cast<int>(strlen(buf));
        if (len != 1 || buf[0] < '0' || buf[0] > '9') {
            cout << "Помилка: введіть номер пункту меню." << endl;
            continue;
        }

        int answer = buf[0] - '0';
        if (answer < 0 || answer > 8) {
            cout << "Помилка: пункту " << answer << " немає в меню." << endl;
            continue;
        }

        return answer;
    }
}

int main() {
    int answer = 0;
    bool exitFlag = false;
    char buf[256];

    cout << "Кількість майстрів (від 1 до 5): ";
    cin.getline(buf, sizeof(buf));
    if (cin.fail() || strlen(buf) != 1 || buf[0] < '1' || buf[0] > '5') {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5 без пробілів." << endl;
        return 0;
    }
    int n = buf[0] - '0';

    cout << "Імена майстрів через пробіл: ";
    cin.getline(buf, sizeof(buf));
    if (cin.fail()) {
        cout << "Помилка: занадто довгий ввід (понад 255 символів)." << endl;
        return 0;
    }

    char names[5][24];
    int count = 0;
    int i = 0;
    while (buf[i] != '\0') {
        while (buf[i] == ' ') {
            i++;
        }
        if (buf[i] == '\0') {
            break;
        }

        int start = i;
        while (buf[i] != '\0' && buf[i] != ' ') {
            char c = buf[i];
            if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))) {
                cout << "Помилка: ім'я має складатися лише з латинських літер." << endl;
                return 0;
            }
            i++;
        }

        int wLen = i - start;
        if (wLen > 23 || count >= n) {
            cout << "Помилка: кількість імен має дорівнювати " << n
                 << ", кожне ім'я з латинських літер, до 23 символів." << endl;
            return 0;
        }

        for (int k = 0; k < wLen; k++) {
            names[count][k] = buf[start + k];
        }
        names[count][wLen] = '\0';
        count++;
    }

    if (count != n) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів." << endl;
        return 0;
    }

    for (int a = 0; a < n; a++) {
        for (int b = a + 1; b < n; b++) {
            if (strcmp(names[a], names[b]) == 0) {
                cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
                return 0;
            }
        }
    }

    OrderList journal{nullptr, nullptr, 0};
    QNode* queueHead = nullptr;
    int queueSize = 0;
    Action* historyTop = nullptr;
    int nextOrderId = 101;

    Master* currentMaster = createMastersRing(names, n);

    do {
        answer = menu();
        switch (answer) {
            case 0:
                exitFlag = true;
                break;
            case 1:
                menu1(journal, queueHead, queueSize, historyTop, nextOrderId);
                break;
            case 2:
                menu2(journal, queueSize);
                break;
            case 3:
                menu3(queueHead, queueSize, currentMaster);
                break;
            case 4:
                menu4(journal, currentMaster);
                break;
            case 5:
                menu5(journal, queueHead, queueSize, historyTop);
                break;
            case 6:
                menu6(journal, queueHead, queueSize, historyTop);
                break;
            case 7:
                menu7(journal, currentMaster);
                break;
            case 8:
                menu8(journal);
                break;
            default:
                break;
        }
    } while (!exitFlag);

    while (journal.head) {
        OrderNode* t = journal.head;
        journal.head = journal.head->next;
        delete t;
    }
    while (queueHead) {
        QNode* t = queueHead;
        queueHead = queueHead->next;
        delete t;
    }
    while (historyTop) {
        Action* t = historyTop;
        historyTop = historyTop->next;
        delete t;
    }
    freeMastersRing(currentMaster);
}