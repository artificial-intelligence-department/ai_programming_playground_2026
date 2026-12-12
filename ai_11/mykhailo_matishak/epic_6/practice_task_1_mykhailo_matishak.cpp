/*Class Practice Work. Задача: сервісний центр, черга ремонтів
Автор: Матішак Михайло
Група: ШІ-11*/
#include <iostream>
#include <iomanip>
#include <cstring>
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

struct OrderNode {
    Order order;
    OrderNode *prev;
    OrderNode *next;
};

struct OrderList {
    OrderNode *head;
    OrderNode *tail;
    int size;
};

struct QNode {
    Order *order;
    QNode *next;
};

struct Master {
    char name[24];
    int done;
    Money revenue;
    Master *next;
};

struct Action {
    ActionType type;
    Order order;
    Action *next;
};

struct NumNode {
    int kop;
    NumNode *next;
};

const int MAX_KOP = 10000000;
const int LINE_SIZE = 1024;

int toKop(const Money &m) {
    return m.hrn * 100 + m.kop;
}

Money fromKop(int kop) {
    Money m;
    m.hrn = kop / 100;
    m.kop = kop % 100;
    return m;
}

Money operator+(const Money &a, const Money &b) {
    return fromKop(toKop(a) + toKop(b));
}

Money operator-(const Money &a, const Money &b) {
    return fromKop(toKop(a) - toKop(b));
}

Money operator*(const Money &a, int k) {
    return fromKop(toKop(a) * k);
}

bool operator<(const Money &a, const Money &b) {
    return toKop(a) < toKop(b);
}

ostream &operator<<(ostream &os, const Money &m) {
    os << m.hrn << "." << right << setfill('0') << setw(2) << m.kop << setfill(' ');
    return os;
}

const char *typeToText(DeviceType t) {
    if (t == DeviceType::PHONE) return "PHONE";
    if (t == DeviceType::LAPTOP) return "LAPTOP";
    return "TV";
}

const char *statusToText(Status s) {
    if (s == Status::WAITING) return "WAITING";
    if (s == Status::REPAIR) return "REPAIR";
    return "DONE";
}

ostream &operator<<(ostream &os, const Order &o) {
    os << "| " << right << setw(3) << o.id;
    os << " | " << left << setw(15) << o.client.name;
    os << " | " << setw(10) << o.client.phone;

    os << " | " << right << setfill('0') << setw(2) << o.date.day << "."
       << setw(2) << o.date.month << "." << o.date.year << setfill(' ');

    os << " | " << left << setw(6) << typeToText(o.type) << " | ";

    if (o.type == DeviceType::PHONE) {
        os << "IMEI " << right << setfill('0') << setw(6) << o.info.imei << setfill(' ') << "   ";
    } else if (o.type == DeviceType::LAPTOP) {
        os << "SN " << left << setw(11) << o.info.serial;
    } else {
        os << o.info.inches << " inch      ";
        if (o.info.inches < 100) {
            os << " ";
        }
    }

    os << " | " << right << setw(2) << o.priority;
    os << " | " << left << setw(7) << statusToText(o.status);
    os << " | " << right << setw(6) << o.price.hrn << "."
       << setfill('0') << setw(2) << o.price.kop << setfill(' ') << " |";
    return os;
}

bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

bool readLine(char *buf) {
    if (!cin.getline(buf, LINE_SIZE)) {
        if (cin.eof()) {
            return false;
        }
        cin.clear();
        cin.ignore(10000, '\n');
    }
    return true;
}

bool parseInt(const char *s, int &value) {
    int len = strlen(s);
    if (len == 0 || len > 6) {
        return false;
    }
    value = 0;
    for (int i = 0; i < len; i++) {
        if (!isDigit(s[i])) {
            return false;
        }
        value = value * 10 + (s[i] - '0');
    }
    return true;
}

bool isLatinWord(const char *s, int maxLen) {
    int len = strlen(s);
    if (len < 1 || len > maxLen) {
        return false;
    }
    for (int i = 0; i < len; i++) {
        if (!((s[i] >= 'a' && s[i] <= 'z') || (s[i] >= 'A' && s[i] <= 'Z'))) {
            return false;
        }
    }
    return true;
}

bool isValidPhone(const char *s) {
    if (strlen(s) != 10 || s[0] != '0') {
        return false;
    }
    for (int i = 0; i < 10; i++) {
        if (!isDigit(s[i])) {
            return false;
        }
    }
    return true;
}

bool isLeapYear(int y) {
    return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
}

bool isDateFormat(const char *s) {
    if (strlen(s) != 10) {
        return false;
    }
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) {
            if (s[i] != '.') return false;
        } else {
            if (!isDigit(s[i])) return false;
        }
    }
    return true;
}

bool isRealDate(const Date &d) {
    if (d.year < 2000 || d.year > 2099) return false;
    if (d.month < 1 || d.month > 12) return false;

    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = daysInMonth[d.month - 1];
    if (d.month == 2 && isLeapYear(d.year)) {
        maxDay = 29;
    }
    return d.day >= 1 && d.day <= maxDay;
}

bool isValidSerial(const char *s) {
    int len = strlen(s);
    if (len < 1 || len > 11) {
        return false;
    }
    for (int i = 0; i < len; i++) {
        bool upper = s[i] >= 'A' && s[i] <= 'Z';
        bool digit = s[i] >= '0' && s[i] <= '9';
        if (!upper && !digit) {
            return false;
        }
    }
    return true;
}

void pushNum(NumNode *&top, int kop) {
    NumNode *p = new NumNode;
    p->kop = kop;
    p->next = top;
    top = p;
}

int popNum(NumNode *&top) {
    NumNode *p = top;
    int kop = p->kop;
    top = p->next;
    delete p;
    return kop;
}

int countNums(NumNode *top) {
    int count = 0;
    while (top != nullptr) {
        count++;
        top = top->next;
    }
    return count;
}

void freeNums(NumNode *&top) {
    while (top != nullptr) {
        popNum(top);
    }
}

bool parseNumber(const char *s, int &kop) {
    int i = 0;
    int hrn = 0;
    int digits = 0;
    while (isDigit(s[i])) {
        hrn = hrn * 10 + (s[i] - '0');
        digits++;
        i++;
    }
    if (digits < 1 || digits > 6) {
        return false;
    }

    int part = 0;
    if (s[i] == '.') {
        i++;
        int fracDigits = 0;
        while (isDigit(s[i])) {
            part = part * 10 + (s[i] - '0');
            fracDigits++;
            i++;
        }
        if (fracDigits < 1 || fracDigits > 2) {
            return false;
        }
        if (fracDigits == 1) {
            part = part * 10;
        }
    }
    if (s[i] != '\0') {
        return false;
    }
    kop = hrn * 100 + part;
    return true;
}

bool evalRPN(const char *expr, Money &res) {
    char copy[LINE_SIZE];
    strcpy(copy, expr);

    NumNode *top = nullptr;
    char *token = strtok(copy, " ");

    if (token == nullptr) {
        cout << "Помилка у виразі: порожній вираз." << endl;
        return false;
    }

    while (token != nullptr) {
        bool isOperation = strlen(token) == 1 &&
                           (token[0] == '+' || token[0] == '-' || token[0] == '*');

        if (isOperation) {
            if (countNums(top) < 2) {
                cout << "Помилка у виразі: для операції «" << token << "» бракує чисел." << endl;
                freeNums(top);
                return false;
            }
            int right = popNum(top);
            int left = popNum(top);
            int result = 0;

            if (token[0] == '+') {
                result = left + right;
            } else if (token[0] == '-') {
                result = left - right;
                if (result < 0) {
                    cout << "Помилка у виразі: проміжний результат від'ємний." << endl;
                    freeNums(top);
                    return false;
                }
            } else {
                if (right % 100 != 0 || right < 100 || right > 10000) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100." << endl;
                    freeNums(top);
                    return false;
                }
                result = left * (right / 100);
            }

            if (result > MAX_KOP) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                freeNums(top);
                return false;
            }
            pushNum(top, result);
        } else {
            int kop;
            if (!parseNumber(token, kop)) {
                cout << "Помилка у виразі: «" << token << "» не є числом або операцією." << endl;
                freeNums(top);
                return false;
            }
            if (kop > MAX_KOP) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                freeNums(top);
                return false;
            }
            pushNum(top, kop);
        }
        token = strtok(nullptr, " ");
    }

    int count = countNums(top);
    if (count != 1) {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << count << ", а має бути одне." << endl;
        freeNums(top);
        return false;
    }

    int kop = popNum(top);
    if (kop == 0) {
        cout << "Помилка у виразі: вартість не може дорівнювати 0.00 грн." << endl;
        return false;
    }
    res = fromKop(kop);
    return true;
}

void initList(OrderList &list) {
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

OrderNode *pushBack(OrderList &list, const Order &o) {
    OrderNode *p = new OrderNode;
    p->order = o;
    p->next = nullptr;
    p->prev = list.tail;
    if (list.tail != nullptr) {
        list.tail->next = p;
    } else {
        list.head = p;
    }
    list.tail = p;
    list.size++;
    return p;
}

OrderNode *findById(const OrderList &list, int id) {
    OrderNode *p = list.head;
    while (p != nullptr) {
        if (p->order.id == id) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

void removeNode(OrderList &list, OrderNode *p) {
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

void reverseList(OrderList &list) {
    OrderNode *p = list.head;
    while (p != nullptr) {
        OrderNode *next = p->next;
        p->next = p->prev;
        p->prev = next;
        p = next;
    }
    OrderNode *temp = list.head;
    list.head = list.tail;
    list.tail = temp;
}

void freeList(OrderList &list) {
    while (list.head != nullptr) {
        OrderNode *next = list.head->next;
        delete list.head;
        list.head = next;
    }
    list.tail = nullptr;
    list.size = 0;
}

void queuePush(QNode *&head, Order *o) {
    QNode *q = new QNode;
    q->order = o;
    q->next = nullptr;

    if (head == nullptr || head->order->priority < o->priority) {
        q->next = head;
        head = q;
        return;
    }
    QNode *cur = head;
    while (cur->next != nullptr && cur->next->order->priority >= o->priority) {
        cur = cur->next;
    }
    q->next = cur->next;
    cur->next = q;
}

Order *queuePop(QNode *&head) {
    QNode *q = head;
    Order *o = q->order;
    head = q->next;
    delete q;
    return o;
}

void queueRemove(QNode *&head, Order *o) {
    QNode *prev = nullptr;
    QNode *cur = head;
    while (cur != nullptr && cur->order != o) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr) {
        return;
    }
    if (prev == nullptr) {
        head = cur->next;
    } else {
        prev->next = cur->next;
    }
    delete cur;
}

int queueSize(QNode *head) {
    int count = 0;
    while (head != nullptr) {
        count++;
        head = head->next;
    }
    return count;
}

void freeQueue(QNode *&head) {
    while (head != nullptr) {
        queuePop(head);
    }
}

void pushAction(Action *&top, ActionType type, const Order &o) {
    Action *a = new Action;
    a->type = type;
    a->order = o;
    a->next = top;
    top = a;
}

void freeActions(Action *&top) {
    while (top != nullptr) {
        Action *next = top->next;
        delete top;
        top = next;
    }
}

void addMaster(Master *&last, const char *name) {
    Master *m = new Master;
    strcpy(m->name, name);
    m->done = 0;
    m->revenue = fromKop(0);

    if (last == nullptr) {
        m->next = m;
    } else {
        m->next = last->next;
        last->next = m;
    }
    last = m;
}

Master *findMaster(Master *start, const char *name) {
    Master *m = start;
    do {
        if (strcmp(m->name, name) == 0) {
            return m;
        }
        m = m->next;
    } while (m != start);
    return nullptr;
}

void freeMasters(Master *&start) {
    if (start == nullptr) {
        return;
    }
    Master *last = start;
    while (last->next != start) {
        last = last->next;
    }
    last->next = nullptr;

    while (start != nullptr) {
        Master *next = start->next;
        delete start;
        start = next;
    }
}

bool readMasters(Master *&nextMaster) {
    char line[LINE_SIZE];

    cout << "Кількість майстрів (від 1 до 5): ";
    int n;
    if (!readLine(line) || !parseInt(line, n) || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5." << endl;
        return false;
    }

    cout << "Імена майстрів через пробіл: ";
    if (!readLine(line)) {
        line[0] = '\0';
    }

    char names[5][24];
    int count = 0;
    bool ok = true;
    char *token = strtok(line, " ");
    while (token != nullptr) {
        if (count >= n || !isLatinWord(token, 23)) {
            ok = false;
            break;
        }
        strcpy(names[count], token);
        count++;
        token = strtok(nullptr, " ");
    }
    if (!ok || count != n) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів." << endl;
        return false;
    }

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(names[i], names[j]) == 0) {
                cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
                return false;
            }
        }
    }

    Master *last = nullptr;
    for (int i = 0; i < n; i++) {
        addMaster(last, names[i]);
    }
    nextMaster = last->next;
    return true;
}

void addOrder(OrderList &list, QNode *&queue, Action *&actions, int &nextId) {
    char line[LINE_SIZE];
    Order o;

    cout << "Ім'я клієнта: ";
    if (!readLine(line)) return;
    if (!isLatinWord(line, 15)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
        return;
    }
    strcpy(o.client.name, line);

    cout << "Телефон (10 цифр): ";
    if (!readLine(line)) return;
    if (!isValidPhone(line)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
        return;
    }
    strcpy(o.client.phone, line);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if (!readLine(line)) return;
    if (!isDateFormat(line)) {
        cout << "Помилка: дата має бути у форматі ДД.ММ.РРРР." << endl;
        return;
    }
    o.date.day = (line[0] - '0') * 10 + (line[1] - '0');
    o.date.month = (line[3] - '0') * 10 + (line[4] - '0');
    o.date.year = (line[6] - '0') * 1000 + (line[7] - '0') * 100 + (line[8] - '0') * 10 + (line[9] - '0');
    if (!isRealDate(o.date)) {
        cout << "Помилка: некоректна дата." << endl;
        return;
    }

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    if (!readLine(line)) return;
    if (strcmp(line, "1") != 0 && strcmp(line, "2") != 0 && strcmp(line, "3") != 0) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3." << endl;
        return;
    }
    o.type = (DeviceType)(line[0] - '0');

    if (o.type == DeviceType::PHONE) {
        cout << "Останні 6 цифр IMEI: ";
        if (!readLine(line)) return;
        int imei;
        if (strlen(line) != 6 || !parseInt(line, imei)) {
            cout << "Помилка: потрібно рівно 6 цифр." << endl;
            return;
        }
        o.info.imei = imei;
    } else if (o.type == DeviceType::LAPTOP) {
        cout << "Серійний номер: ";
        if (!readLine(line)) return;
        if (!isValidSerial(line)) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр." << endl;
            return;
        }
        strcpy(o.info.serial, line);
    } else {
        cout << "Діагональ (дюймів): ";
        if (!readLine(line)) return;
        int inches;
        if (!parseInt(line, inches) || inches < 19 || inches > 100) {
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100." << endl;
            return;
        }
        o.info.inches = inches;
    }

    cout << "Опис несправності: ";
    if (!readLine(line)) return;
    int len = strlen(line);
    if (len < 1 || len > 80) {
        cout << "Помилка: опис має містити від 1 до 80 символів." << endl;
        return;
    }
    strcpy(o.problem, line);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if (!readLine(line)) return;
    if (strcmp(line, "1") != 0 && strcmp(line, "2") != 0 && strcmp(line, "3") != 0) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl;
        return;
    }
    o.priority = line[0] - '0';

    cout << "Вартість (обернений польський запис): ";
    if (!readLine(line)) return;
    if (!evalRPN(line, o.price)) {
        return;
    }

    o.id = nextId;
    nextId++;
    o.status = Status::WAITING;
    o.master[0] = '\0';

    OrderNode *node = pushBack(list, o);
    queuePush(queue, &node->order);
    pushAction(actions, ActionType::ADD, o);

    cout << "Замовлення №" << o.id << " додано: вартість " << o.price
         << " грн, у черзі на ремонт: " << queueSize(queue) << "." << endl;
}

void printJournal(const OrderList &list, QNode *queue) {
    if (list.head == nullptr) {
        cout << "Журнал порожній." << endl;
        return;
    }
    const char *border = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << border << endl;
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |" << endl;
    cout << border << endl;
    for (OrderNode *p = list.head; p != nullptr; p = p->next) {
        cout << p->order << endl;
    }
    cout << border << endl;
    cout << "Усього замовлень: " << list.size << ", у черзі на ремонт: " << queueSize(queue) << endl;
}

void giveToMaster(QNode *&queue, Master *&nextMaster) {
    if (queue == nullptr) {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }
    Order *o = queuePop(queue);
    o->status = Status::REPAIR;
    strcpy(o->master, nextMaster->name);

    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority
         << ") передано майстру " << nextMaster->name << "." << endl;
    cout << "Несправність: " << o->problem << endl;
    cout << "У черзі залишилось: " << queueSize(queue) << endl;

    nextMaster = nextMaster->next;
}

OrderNode *readOrderId(const OrderList &list) {
    char line[LINE_SIZE];
    cout << "Номер замовлення: ";
    if (!readLine(line)) return nullptr;

    int id;
    if (!parseInt(line, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return nullptr;
    }
    OrderNode *p = findById(list, id);
    if (p == nullptr) {
        cout << "Замовлення №" << id << " не знайдено." << endl;
    }
    return p;
}

void finishRepair(OrderList &list, Master *masters) {
    OrderNode *p = readOrderId(list);
    if (p == nullptr) {
        return;
    }
    Order &o = p->order;
    if (o.status == Status::WAITING) {
        cout << "Замовлення №" << o.id << " ще не передано майстру." << endl;
        return;
    }
    if (o.status == Status::DONE) {
        cout << "Замовлення №" << o.id << " уже завершено." << endl;
        return;
    }

    o.status = Status::DONE;
    Master *m = findMaster(masters, o.master);
    m->done++;
    m->revenue = m->revenue + o.price;

    cout << "Ремонт замовлення №" << o.id << " завершено. Майстер " << m->name
         << ": виконано " << m->done << ", виручка " << m->revenue << " грн." << endl;
}

void deleteOrder(OrderList &list, QNode *&queue, Action *&actions) {
    OrderNode *p = readOrderId(list);
    if (p == nullptr) {
        return;
    }
    if (p->order.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }

    int id = p->order.id;
    pushAction(actions, ActionType::REMOVE, p->order);
    queueRemove(queue, &p->order);
    removeNode(list, p);

    cout << "Замовлення №" << id << " видалено. У журналі: " << list.size
         << ", у черзі: " << queueSize(queue) << "." << endl;
}

void undoAction(OrderList &list, QNode *&queue, Action *&actions) {
    if (actions == nullptr) {
        cout << "Немає дій для скасування." << endl;
        return;
    }
    Action *a = actions;
    actions = actions->next;

    if (a->type == ActionType::ADD) {
        OrderNode *p = findById(list, a->order.id);
        if (p == nullptr || p->order.status != Status::WAITING) {
            cout << "Додавання замовлення №" << a->order.id
                 << " скасувати неможливо: його вже передано майстру." << endl;
        } else {
            queueRemove(queue, &p->order);
            removeNode(list, p);
            cout << "Скасовано додавання замовлення №" << a->order.id
                 << ": його вилучено з журналу і черги." << endl;
        }
    } else {
        OrderNode *p = pushBack(list, a->order);
        queuePush(queue, &p->order);
        cout << "Скасовано видалення замовлення №" << a->order.id
             << ": його повернуто в кінець журналу і в чергу." << endl;
    }
    delete a;
}

Money revenue(const OrderNode *p) {
    if (p == nullptr) {
        return fromKop(0);
    }
    Money rest = revenue(p->next);
    if (p->order.status == Status::DONE) {
        return p->order.price + rest;
    }
    return rest;
}

bool comesBefore(const Order *a, const Order *b) {
    if (b->price < a->price) return true;
    if (a->price < b->price) return false;
    return a->id < b->id;
}

void printReport(const OrderList &list, Master *nextMaster) {
    if (list.head == nullptr) {
        cout << "Журнал порожній." << endl;
        return;
    }

    int n = list.size;
    Order **arr = new Order *[n];
    int i = 0;
    for (OrderNode *p = list.head; p != nullptr; p = p->next) {
        arr[i] = &p->order;
        i++;
    }

    for (int pass = 0; pass < n - 1; pass++) {
        for (int j = 0; j < n - 1 - pass; j++) {
            if (comesBefore(arr[j + 1], arr[j])) {
                Order *temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    cout << "Замовлення за вартістю:" << endl;
    for (int k = 0; k < n; k++) {
        cout << "  №" << arr[k]->id << right << setw(8) << arr[k]->price.hrn << "."
             << setfill('0') << setw(2) << arr[k]->price.kop << setfill(' ') << " грн  "
             << statusToText(arr[k]->status) << endl;
    }

    Money diff = arr[0]->price - arr[n - 1]->price;
    delete[] arr;

    cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн" << endl;
    cout << "Виручка за завершеними ремонтами: " << revenue(list.head) << " грн" << endl;

    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    Master *m = nextMaster;
    do {
        cout << "  " << left << setw(13) << m->name << "виконано: " << m->done
             << ", виручка: " << m->revenue << " грн" << endl;
        m = m->next;
    } while (m != nextMaster);
}

void reverseJournal(OrderList &list) {
    if (list.head == nullptr) {
        cout << "Журнал порожній." << endl;
        return;
    }
    reverseList(list);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head->order.id
         << ", останнім №" << list.tail->order.id << "." << endl;
}

void printMenu() {
    cout << endl;
    cout << "1 - Додати замовлення" << endl;
    cout << "2 - Журнал замовлень" << endl;
    cout << "3 - Видати замовлення майстру" << endl;
    cout << "4 - Завершити ремонт" << endl;
    cout << "5 - Видалити замовлення" << endl;
    cout << "6 - Скасувати останню дію" << endl;
    cout << "7 - Звіт" << endl;
    cout << "8 - Розвернути журнал" << endl;
    cout << "0 - Вийти" << endl;
    cout << "Ваш вибір: ";
}

int main() {
    Master *nextMaster = nullptr;
    if (!readMasters(nextMaster)) {
        return 0;
    }

    OrderList list;
    initList(list);
    QNode *queue = nullptr;
    Action *actions = nullptr;
    int nextId = 101;

    char line[LINE_SIZE];
    while (true) {
        printMenu();
        if (!readLine(line)) {
            break;
        }

        int choice;
        if (!parseInt(line, choice)) {
            cout << "Помилка: введіть номер пункту меню." << endl;
            continue;
        }
        if (choice == 0) {
            break;
        }

        if (choice == 1) {
            addOrder(list, queue, actions, nextId);
        } else if (choice == 2) {
            printJournal(list, queue);
        } else if (choice == 3) {
            giveToMaster(queue, nextMaster);
        } else if (choice == 4) {
            finishRepair(list, nextMaster);
        } else if (choice == 5) {
            deleteOrder(list, queue, actions);
        } else if (choice == 6) {
            undoAction(list, queue, actions);
        } else if (choice == 7) {
            printReport(list, nextMaster);
        } else if (choice == 8) {
            reverseJournal(list);
        } else {
            cout << "Помилка: пункту " << choice << " немає в меню." << endl;
        }
    }

    freeQueue(queue);
    freeList(list);
    freeActions(actions);
    freeMasters(nextMaster);
    return 0;
}
