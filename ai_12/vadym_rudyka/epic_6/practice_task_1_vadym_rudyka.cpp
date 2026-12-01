#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

const int LINE = 1024; // розмір буфера для одного рядка вводу
const int MAX_HRN = 100000;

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

// Журнал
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

// Пріоритетна черга
struct QNode {
    Order *order;
    QNode *next;
};

struct Queue {
    QNode *head;
    int size;
};

// Майстри
struct Master {
    char name[24];
    int done;
    Money revenue;
    Master *next;
};

// стек дій
struct Action {
    ActionType type;
    Order order;
    Action *next;
};

// стек чисел для зворотного польського запису
struct NumNode {
    Money value;
    NumNode *next;
};

// перевантаження опертаторів
Money operator+(const Money &a, const Money &b) {
    Money r;
    r.kop = a.kop + b.kop;
    r.hrn = a.hrn + b.hrn + r.kop / 100;
    r.kop %= 100;

    return r;
}

Money operator-(const Money &a, const Money &b) {
    Money r = {a.hrn - b.hrn, a.kop - b.kop};

    if (r.kop < 0) {
        r.kop += 100;
        r.hrn--;
    }

    return r;
}

Money operator*(const Money &a, int n) {
    int kop = a.kop * n;
    Money r = {a.hrn * n + kop / 100, kop % 100};

    return r;
}

bool operator<(const Money &a, const Money &b) {
    if (a.hrn != b.hrn)
        return a.hrn < b.hrn;

    return a.kop < b.kop;
}

ostream &operator<<(ostream &os, const Money &m) {
    int width = os.width(0);        

    int digits = 1;
    for (int t = m.hrn; t >= 10; t /= 10) digits++;

    for (int i = digits + 3; i < width; i++) os << ' ';   

    return os << m.hrn << '.' << (m.kop < 10 ? "0" : "") << m.kop;
}

const char *typeName(DeviceType type) {
    if (type == DeviceType::PHONE) return "PHONE";

    if (type == DeviceType::LAPTOP) return "LAPTOP";

    return "TV";
}

const char *statusName(Status status) {
    if (status == Status::WAITING) return "WAITING";

    if (status == Status::REPAIR) return "REPAIR";

    return "DONE";
}

// рядок таблиці журналу
ostream &operator<<(ostream &os, const Order &o) {
    os << "| " << right << setw(3) << o.id
       << " | " << left << setw(15) << o.client.name
       << " | " << setw(10) << o.client.phone
       << " | " << setfill('0') << setw(2) << o.date.day
       << '.' << setw(2) << o.date.month
       << '.' << setw(4) << o.date.year << setfill(' ')
       << " | " << setw(6) << typeName(o.type) << " | ";

    if (o.type == DeviceType::PHONE)
        os << "IMEI " << setfill('0') << setw(6) << o.info.imei << setfill(' ') << "   ";
    else if (o.type == DeviceType::LAPTOP)
        os << "SN " << setw(11) << o.info.serial;
    else
        os << o.info.inches << " inch" << (o.info.inches >= 100 ? "      " : "       ");

    os << " | " << right << setw(2) << o.priority
       << " | " << left << setw(7) << statusName(o.status)
       << " | " << right << setw(9) << o.price << " |";

    return os;
}

//////////////////////////////// ввід і перевірки
bool readLine(char *buf) {
    cin.getline(buf, LINE);

    if (cin.eof() && buf[0] == '\0')
        return false;

    if (cin.fail() && !cin.eof()) {         
        cin.clear();
        char c;

        while (cin.get(c) && c != '\n') {}   
        buf[0] = '\0';                       
    }

    return true;
}

bool prompt(const char *text, char *buf) {
    cout << text;

    return readLine(buf);
}

bool allDigits(const char *s) {
    if (*s == '\0') return false;

    for (*s; *s; s++)
        if (!isdigit((unsigned char)*s)) return false;

    return true;
}

// Слово з латинських літер і правильної довжнии
bool isWord(const char *s, int maxLen) {
    int len = strlen(s);

    if (len < 1 || len > maxLen) return false;

    for (int i = 0; i < len; i++)
        if (!isalpha((unsigned char)s[i])) return false;

    return true;
}

// перетворення рядка на ціле число
bool parseInt(const char *s, int &value) {
    if (!allDigits(s) || strlen(s) > 9) return false;
    value = 0;

    for (; *s; s++)
        value = value * 10 + (*s - '0');

    return true;
}

bool isPhone(const char *s) {
    return strlen(s) == 10 && allDigits(s) && s[0] == '0';
}

bool isSerial(const char *s) {
    int len = strlen(s);

    if (len < 1 || len > 11) return false;

    for (int i = 0; i < len; i++) {
        unsigned char c = s[i];

        if (!isupper(c) && !isdigit(c)) return false;
    }

    return true;
}

bool parseDate(const char *s, Date &d) {
    bool format = strlen(s) == 10;

    for (int i = 0; format && i < 10; i++) {
        if (i == 2 || i == 5)
            format = s[i] == '.';
        else
            format = isdigit((unsigned char)s[i]) != 0;
    }

    if (!format) {
        cout << "Помилка: дата має бути у форматі ДД.ММ.РРРР.\n";

        return false;
    }

    d.day = (s[0] - '0') * 10 + (s[1] - '0');
    d.month = (s[3] - '0') * 10 + (s[4] - '0');
    d.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');

    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (d.year % 4 == 0) days[1] = 29;

    if (d.year < 2000 || d.year > 2099 || d.month < 1 || d.month > 12 ||
        d.day < 1 || d.day > days[d.month - 1]) {
        cout << "Помилка: некоректна дата.\n";

        return false;
    }

    return true;
}

////////////////////////////////////////////// ОБЕРНЕНИЙ ПОЛЬСЬКИЙ ЗАПИС

void pushNum(NumNode *&top, const Money &value) {
    top = new NumNode{value, top};
}

Money popNum(NumNode *&top) {
    NumNode *node = top;
    Money value = node->value;
    top = node->next;
    delete node;

    return value;
}

void clearNums(NumNode *&top) {
    while (top)
        popNum(top);
}

// обробка грошей
bool parseMoney(const char *s, Money &m) {
    int i = 0, digits = 0;
    m = {0, 0};

    while (isdigit((unsigned char)s[i]) && digits < 6) {
        m.hrn = m.hrn * 10 + (s[i] - '0');
        i++;
        digits++;
    }

    if (digits == 0) return false;

    if (s[i] == '.') {
        i++;

        if (!isdigit((unsigned char)s[i])) return false;
        m.kop = (s[i] - '0') * 10;
        i++;

        if (isdigit((unsigned char)s[i])) {
            m.kop += s[i] - '0';
            i++;
        }
    }

    return s[i] == '\0';
}

bool evalRPN(const char *expr, Money &res) {
    const Money limit = {MAX_HRN, 0};
    NumNode *top = nullptr;
    int count = 0;
    int i = 0;

    while (true) {
        while (isspace((unsigned char)expr[i])) i++;

        if (expr[i] == '\0') break;
        // виділяємо наступний токен
        char token[LINE];
        int len = 0;

        while (expr[i] && !isspace((unsigned char)expr[i]) && len < LINE - 1)
            token[len++] = expr[i++];
        token[len] = '\0';

        Money value;

        if (strcmp(token, "+") == 0 || strcmp(token, "-") == 0 || strcmp(token, "*") == 0) {
            if (count < 2) {
                cout << "Помилка у виразі: для операції «" << token << "» бракує чисел.\n";
                clearNums(top);
                return false;
            }

            Money b = popNum(top);
            Money a = popNum(top);
            count -= 2;

            if (token[0] == '+') {
                value = a + b;
            } else if (token[0] == '-') {
                if (a < b) {
                    cout << "Помилка у виразі: проміжний результат від'ємний.\n";
                    clearNums(top);

                    return false;
                }

                value = a - b;
            } else {
                if (b.kop != 0 || b.hrn < 1 || b.hrn > 100) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                    clearNums(top);

                    return false;
                }

                value = a * b.hrn;
            }
        } else if (!parseMoney(token, value)) {
            cout << "Помилка у виразі: «" << token << "» не є числом або операцією.\n";
            clearNums(top);

            return false;
        }

        // межа після кожного кроку
        if (limit < value) {
            cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
            clearNums(top);

            return false;
        }

        pushNum(top, value);
        count++;
    }

    if (count == 0) {
        cout << "Помилка у виразі: порожній вираз.\n";

        return false;
    }

    if (count > 1) {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << count << ", а має бути одне.\n";
        clearNums(top);

        return false;
    }

    res = popNum(top);

    if (res.hrn == 0 && res.kop == 0) {
        cout << "Помилка у виразі: кінцевий результат 0.00.\n";

        return false;
    }

    return true;
}

// Двозв'язний список /////////////////////////////////////////

OrderNode *pushBack(OrderList &list, const Order &order) {
    OrderNode *node = new OrderNode{order, list.tail, nullptr};

    if (list.tail)
        list.tail->next = node;
    else
        list.head = node;

    list.tail = node;
    list.size++;

    return node;
}

OrderNode *findById(const OrderList &list, int id) {
    for (OrderNode *p = list.head; p; p = p->next)
        if (p->order.id == id) return p;

    return nullptr;
}

void removeNode(OrderList &list, OrderNode *node) {
    if (node->prev)
        node->prev->next = node->next;
    else
        list.head = node->next;

    if (node->next)
        node->next->prev = node->prev;
    else
        list.tail = node->prev;

    list.size--;
    delete node;
}

void reverseList(OrderList &list) {
    OrderNode *p = list.head;

    while (p) {
        OrderNode *next = p->next;
        p->next = p->prev;
        p->prev = next;
        p = next;
    }

    OrderNode *temp = list.head;
    list.head = list.tail;
    list.tail = temp;
}

void clearList(OrderList &list) {
    while (list.head)
        removeNode(list, list.head);
}

// Виручка за завершеними ремонтами
Money revenue(const OrderNode *p) {
    if (!p) return Money{0, 0};
    Money rest = revenue(p->next);

    if (p->order.status == Status::DONE)
        return p->order.price + rest;

    return rest;
}

// ПРІОРИТЕТНА ЧЕРГА!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

void enqueue(Queue &q, Order *order) {
    QNode **link = &q.head;

    while (*link && (*link)->order->priority >= order->priority)
        link = &(*link)->next;

    *link = new QNode{order, *link};
    q.size++;
}

Order *dequeue(Queue &q) {
    if (!q.head) return nullptr;
    QNode *node = q.head;
    Order *order = node->order;
    q.head = node->next;
    delete node;
    q.size--;

    return order;
}

void removeFromQueue(Queue &q, const Order *order) {
    QNode **link = &q.head;

    while (*link && (*link)->order != order)
        link = &(*link)->next;

    if (*link) {
        QNode *node = *link;
        *link = node->next;
        delete node;
        q.size--;
    }
}

void clearQueue(Queue &q) {
    while (q.head)
        dequeue(q);
}

// Кільце майстрів 

Master *findMaster(Master *first, const char *name) {
    if (!first) return nullptr;
    Master *p = first;

    do {
        if (strcmp(p->name, name) == 0) return p;
        p = p->next;
    } while (p != first);

    return nullptr;
}

void addMaster(Master *&first, Master *&last, const char *name) {
    Master *m = new Master{};
    strcpy(m->name, name);

    if (!first)
        first = m;
    else
        last->next = m;

    last = m;
    last->next = first;
}

void clearMasters(Master *&first) {
    if (!first) return;
    Master *p = first->next;

    while (p != first) {
        Master *next = p->next;
        delete p;
        p = next;
    }

    delete first;
    first = nullptr;
}

bool readMasters(Master *&first) {
    char line[LINE];
    int n;

    if (!prompt("Кількість майстрів (від 1 до 5): ", line)) return false;

    if (!parseInt(line, n) || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5.\n";

        return false;
    }

    if (!prompt("Імена майстрів через пробіл: ", line)) return false;

    Master *last = nullptr;
    int count = 0;
    bool valid = true;
    bool repeated = false;

    for (char *name = strtok(line, " \t"); name; name = strtok(nullptr, " \t")) {
        count++;

        if (count > n || !isWord(name, 23)) {
            valid = false;
            break;
        }

        if (findMaster(first, name))
            repeated = true;

        addMaster(first, last, name);
    }

    if (!valid || count != n) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів.\n";
        return false;
    }

    if (repeated) {
        cout << "Помилка: імена майстрів не повинні повторюватися.\n";

        return false;
    }

    return true;
}

////////////////////////////////////////////// Стек дій 

void pushAction(Action *&top, ActionType type, const Order &order) {
    top = new Action{type, order, top};
}

void popAction(Action *&top) {
    if (!top) return;
    Action *a = top;
    top = a->next;
    delete a;
}

void clearActions(Action *&top) {
    while (top)
        popAction(top);
}

// ------------------------- Пункти меню ---------------------------

// Заповнює поле union до типу пристрою
bool readDeviceInfo(Order &o) {
    char line[LINE];

    if (o.type == DeviceType::PHONE) {
        if (!prompt("Останні 6 цифр IMEI: ", line)) return false;
        if (strlen(line) != 6 || !parseInt(line, o.info.imei)) {
            cout << "Помилка: потрібно рівно 6 цифр.\n";
            return false;
        }
    } else if (o.type == DeviceType::LAPTOP) {
        if (!prompt("Серійний номер: ", line)) return false;
        if (!isSerial(line)) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр.\n";
            return false;
        }
        strcpy(o.info.serial, line);
    } else {
        int inches;
        if (!prompt("Діагональ у дюймах: ", line)) return false;
        if (!parseInt(line, inches) || inches < 19 || inches > 100) {
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100.\n";
            return false;
        }
        o.info.inches = inches;
    }

    return true;
}

// Зчитує всі поля замовлення
bool readOrder(Order &o) {
    char line[LINE];
    int number;

    if (!prompt("Ім'я клієнта: ", line)) return false;

    if (!isWord(line, 15)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";

        return false;
    }

    strcpy(o.client.name, line);

    if (!prompt("Телефон (10 цифр): ", line)) return false;

    if (!isPhone(line)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";

        return false;
    }

    strcpy(o.client.phone, line);

    if (!prompt("Дата прийому (ДД.ММ.РРРР): ", line)) return false;

    if (!parseDate(line, o.date)) return false;

    if (!prompt("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ", line)) return false;

    if (!parseInt(line, number) || number < 1 || number > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";

        return false;
    }

    o.type = static_cast<DeviceType>(number);

    if (!readDeviceInfo(o)) return false;

    if (!prompt("Опис несправності: ", line)) return false;

    if (strlen(line) < 1 || strlen(line) > 80) {
        cout << "Помилка: опис має містити від 1 до 80 байтів.\n";

        return false;
    }

    strcpy(o.problem, line);

    if (!prompt("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ", line)) return false;

    if (!parseInt(line, number) || number < 1 || number > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";

        return false;
    }

    o.priority = number;

    if (!prompt("Вартість (обернений польський запис): ", line)) return false;

    return evalRPN(line, o.price);
}

// Пункт 1
void addOrder(OrderList &journal, Queue &queue, Action *&history, int &nextId) {
    Order o = {};

    if (!readOrder(o)) return;

    o.id = nextId++;
    o.status = Status::WAITING;

    OrderNode *node = pushBack(journal, o);
    enqueue(queue, &node->order);
    pushAction(history, ActionType::ADD, o);

    cout << "Замовлення №" << o.id << " додано: вартість " << o.price
         << " грн, у черзі на ремонт: " << queue.size << ".\n";
}

// Пункт 2
void showJournal(const OrderList &journal, const Queue &queue) {
    if (journal.size == 0) {
        cout << "Журнал порожній.\n";

        return;
    }

    const char *border = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";

    cout << border << '\n';
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n";
    cout << border << '\n';

    for (OrderNode *p = journal.head; p; p = p->next) cout << p->order << '\n';

    cout << border << '\n';
    cout << "Усього замовлень: " << journal.size
         << ", у черзі на ремонт: " << queue.size << '\n';
}

// Пункт 3
void assignOrder(Queue &queue, Master *&turn) {
    Order *o = dequeue(queue);

    if (!o) {
        cout << "Черга на ремонт порожня.\n";
        return;
    }

    o->status = Status::REPAIR;
    strcpy(o->master, turn->name);
    turn = turn->next;

    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority
         << ") передано майстру " << o->master << ".\n";

    cout << "Несправність: " << o->problem << '\n';
    cout << "У черзі залишилось: " << queue.size << '\n';
}

// запитує номер і шукає замовлення
OrderNode *askOrder(const OrderList &journal) {
    char line[LINE];
    int id;

    if (!prompt("Номер замовлення: ", line)) return nullptr;

    if (!parseInt(line, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";

        return nullptr;
    }

    OrderNode *node = findById(journal, id);

    if (!node)
        cout << "Замовлення №" << id << " не знайдено.\n";

    return node;
}

// Пункт 4
void finishRepair(OrderList &journal, Master *masters) {
    OrderNode *node = askOrder(journal);

    if (!node) return;

    Order &o = node->order;

    if (o.status == Status::WAITING) {
        cout << "Замовлення №" << o.id << " ще не передано майстру.\n";

        return;
    }

    if (o.status == Status::DONE) {
        cout << "Замовлення №" << o.id << " уже завершено.\n";

        return;
    }

    Master *m = findMaster(masters, o.master);
    o.status = Status::DONE;
    m->done++;
    m->revenue = m->revenue + o.price;

    cout << "Ремонт замовлення №" << o.id << " завершено. Майстер " << m->name
         << ": виконано " << m->done << ", виручка " << m->revenue << " грн.\n";
}

// Пункт 5
void deleteOrder(OrderList &journal, Queue &queue, Action *&history) {
    OrderNode *node = askOrder(journal);

    if (!node) return;

    if (node->order.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";

        return;
    }

    int id = node->order.id;
    pushAction(history, ActionType::REMOVE, node->order);
    removeFromQueue(queue, &node->order);
    removeNode(journal, node);

    cout << "Замовлення №" << id << " видалено. У журналі: " << journal.size
         << ", у черзі: " << queue.size << ".\n";
}

// Пункт 6
void undoAction(OrderList &journal, Queue &queue, Action *&history) {
    if (!history) {
        cout << "Немає дій для скасування.\n";

        return;
    }

    int id = history->order.id;

    if (history->type == ActionType::ADD) {
        OrderNode *node = findById(journal, id);

        if (node && node->order.status == Status::WAITING) {
            removeFromQueue(queue, &node->order);
            removeNode(journal, node);

            cout << "Скасовано додавання замовлення №" << id
                 << ": його вилучено з журналу і черги.\n";
        } else {
            cout << "Додавання замовлення №" << id
                 << " скасувати неможливо: його вже передано майстру.\n";
        }
    } else {
        OrderNode *node = pushBack(journal, history->order);
        enqueue(queue, &node->order);

        cout << "Скасовано видалення замовлення №" << id
             << ": його повернуто в кінець журналу і в чергу.\n";
    }

    popAction(history);
}

bool goesBefore(const Order &a, const Order &b) {
    if (b.price < a.price) return true;

    if (a.price < b.price) return false;

    return a.id < b.id;
}

// Сортування вибором
void sortOrders(Order **arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int best = i;

        for (int j = i + 1; j < n; j++)
            if (goesBefore(*arr[j], *arr[best]))
                best = j;

        if (best != i) {
            Order *temp = arr[i];
            arr[i] = arr[best];
            arr[best] = temp;
        }
    }
}

// Пункт 7
void showReport(const OrderList &journal, Master *turn) {
    if (journal.size == 0) {
        cout << "Журнал порожній.\n";

        return;
    }

    int n = journal.size;
    Order **arr = new Order *[n];
    int i = 0;

    for (OrderNode *p = journal.head; p; p = p->next)
        arr[i++] = &p->order;

    sortOrders(arr, n);

    cout << "Замовлення за вартістю:\n";

    for (i = 0; i < n; i++) {
        cout << "  №" << arr[i]->id << right << setw(11) << arr[i]->price
             << " грн  " << statusName(arr[i]->status) << '\n';
    }

    cout << "Різниця між найдорожчим і найдешевшим: "
         << arr[0]->price - arr[n - 1]->price << " грн\n";
    delete[] arr;

    cout << "Виручка за завершеними ремонтами: " << revenue(journal.head) << " грн\n";

    cout << "Майстри, починаючи з наступного в черзі:\n";
    Master *m = turn;

    do {
        cout << "  " << left << setw(12) << m->name << " виконано: " << m->done
             << ", виручка: " << m->revenue << " грн\n";
        m = m->next;
    } while (m != turn);
}

// Пункт 8
void reverseJournal(OrderList &journal) {
    if (journal.size == 0) {
        cout << "Журнал порожній.\n";

        return;
    }

    reverseList(journal);

    cout << "Журнал розвернуто: тепер першим іде замовлення №" << journal.head->order.id
         << ", останнім №" << journal.tail->order.id << ".\n";
}

void showMenu() {
    cout << "\n1. Додати замовлення\n"
            "2. Журнал замовлень\n"
            "3. Видати замовлення майстру\n"
            "4. Завершити ремонт\n"
            "5. Видалити замовлення\n"
            "6. Скасувати останню дію\n"
            "7. Звіт\n"
            "8. Розвернути журнал\n"
            "0. Вийти\n";
}

// Мейн

int main() {
    Master *masters = nullptr;

    if (!readMasters(masters)) {
        clearMasters(masters);

        return 0;
    }

    OrderList journal = {nullptr, nullptr, 0};
    Queue queue = {nullptr, 0};
    Action *history = nullptr;
    Master *turn = masters; 
    int nextId = 101;
    char line[LINE];

    while (true) {
        showMenu();

        if (!prompt("Ваш вибір: ", line)) break;

        int choice;

        if (!parseInt(line, choice)) {
            cout << "Помилка: введіть номер пункту меню.\n";
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
            case 1: addOrder(journal, queue, history, nextId); break;
            case 2: showJournal(journal, queue); break;
            case 3: assignOrder(queue, turn); break;
            case 4: finishRepair(journal, masters); break;
            case 5: deleteOrder(journal, queue, history); break;
            case 6: undoAction(journal, queue, history); break;
            case 7: showReport(journal, turn); break;
            case 8: reverseJournal(journal); break;
            default: cout << "Помилка: пункту " << choice << " немає в меню.\n";
        }
    }

    clearQueue(queue);
    clearList(journal);
    clearActions(history);
    clearMasters(masters);

    return 0;
}