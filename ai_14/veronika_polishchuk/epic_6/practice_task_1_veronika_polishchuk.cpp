//Практична робота Поліщук Вероніка

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionType { ADD, REMOVE };

struct Money { int hrn; int kop; };
struct Date { int day, month, year; };
struct Client { char name[16]; char phone[11]; };
union DeviceInfo { int imei; char serial[12]; int inches; };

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

struct OrderNode { Order order; OrderNode *prev, *next; };
struct OrderList { OrderNode *head, *tail; int size; };
struct QNode { Order *order; QNode *next; };
struct Master { char name[24]; int completed; Money revenue; Master *next; };
struct Action { ActionType type; Order order; Action *next; };
struct Number { Money value; Number *next; };

struct Center {
    OrderList journal{};
    QNode *queue = nullptr;
    Master *nextMaster = nullptr;
    Action *history = nullptr;
    int nextId = 101;
};

long long cents(const Money &m) {
    return 100LL * m.hrn + m.kop;
}

Money fromCents(long long value) {
    return {static_cast<int>(value / 100), static_cast<int>(value % 100)};
}

Money operator+(const Money &a, const Money &b) {
    return fromCents(cents(a) + cents(b));
}

Money operator-(const Money &a, const Money &b) {
    return fromCents(cents(a) - cents(b));
}

Money operator*(const Money &m, int count) {
    return fromCents(cents(m) * count);
}

bool operator<(const Money &a, const Money &b) {
    return cents(a) < cents(b);
}

ostream &operator<<(ostream &os, const Money &m) {
    long long value = cents(m);
    if (value < 0) {
        os << '-';
        value = -value;
    }
    char fill = os.fill('0');
    os << value / 100 << '.' << right << setw(2) << value % 100;
    os.fill(fill);
    return os;
}

const char *statusName(Status status) {
    if (status == Status::DONE) return "DONE";
    if (status == Status::REPAIR) return "REPAIR";
    return "WAITING";
}

ostream &operator<<(ostream &os, const Order &o) {
    char date[16], details[16]{}, price[16];
    const char *type = "";
    sprintf(date, "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);
    sprintf(price, "%d.%02d", o.price.hrn, o.price.kop);
    switch (o.type) {
        case DeviceType::PHONE:
            type = "PHONE";
            sprintf(details, "IMEI %06d", o.info.imei);
            break;
        case DeviceType::LAPTOP:
            type = "LAPTOP";
            sprintf(details, "SN %s", o.info.serial);
            break;
        case DeviceType::TV:
            type = "TV";
            sprintf(details, "%d inch", o.info.inches);
            break;
    }

    return os << "| " << right << setw(3) << o.id
              << " | " << left << setw(15) << o.client.name
              << " | " << setw(10) << o.client.phone
              << " | " << setw(10) << date
              << " | " << setw(6) << type
              << " | " << setw(14) << details
              << " | " << right << setw(2) << o.priority
              << " | " << left << setw(7) << statusName(o.status)
              << " | " << right << setw(9) << price << " |";
}

bool digit(char c) { return c >= '0' && c <= '9'; }
bool upper(char c) { return c >= 'A' && c <= 'Z'; }
bool letter(char c) { return upper(c) || (c >= 'a' && c <= 'z'); }

bool matches(const char *s, int min, int max, bool (*valid)(char)) {
    int length = strlen(s);
    if (length < min || length > max) return false;
    while (*s) {
        if (!valid(*s++)) return false;
    }
    return true;
}

bool integer(const char *s, int &result) {
    bool negative = *s == '-';
    if (negative || *s == '+') ++s;
    if (!digit(*s)) return false;

    long long value = 0;
    for (; digit(*s); ++s) {
        value = value * 10 + (*s - '0');
        if (value > 2147483647LL + negative) return false;
    }
    if (*s) return false;

    result = static_cast<int>(negative ? -value : value);
    return true;
}

bool readLine(const char *prompt, char *line, int capacity) {
    cout << prompt;
    if (cin.getline(line, capacity)) return true;
    if (!cin.eof()) {
        cin.clear();
        while (!cin.getline(line, capacity) && !cin.eof()) cin.clear();
    }
    return false;
}

char *readExpression() {
    cout << "Вартість (обернений польський запис): ";
    int capacity = 128, length = 0;
    char *line = new char[capacity];
    while (!cin.getline(line + length, capacity - length)) {
        if (cin.eof()) {
            delete[] line;
            return nullptr;
        }
        length = capacity - 1;
        capacity *= 2;
        char *larger = new char[capacity];
        memcpy(larger, line, length);
        delete[] line;
        line = larger;
        cin.clear();
    }
    return line;
}

bool parseDate(const char *s, Date &d) {
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.') return false;
    for (int i = 0; i < 10; ++i)
        if (i != 2 && i != 5 && !digit(s[i])) return false;

    sscanf(s, "%d.%d.%d", &d.day, &d.month, &d.year);
    if (d.year < 2000 || d.year > 2099 || d.month < 1 || d.month > 12) return false;

    const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int limit = days[d.month - 1] + (d.month == 2 && d.year % 4 == 0);
    return d.day >= 1 && d.day <= limit;
}

bool parseMoney(const char *s, int length, Money &value) {
    int i = 0, hrn = 0, kop = 0;
    while (i < length && digit(s[i]) && i < 6)
        hrn = hrn * 10 + (s[i++] - '0');

    if (i == 0) return false;
    if (i < length && s[i] == '.') {
        ++i;
        if (i == length || !digit(s[i])) return false;
        kop = (s[i++] - '0') * 10;
        if (i < length && digit(s[i])) kop += s[i++] - '0';
    }
    value = {hrn, kop};
    return i == length;
}

Money popNumber(Number *&top) {
    Number *p = top;
    Money value = p->value;
    top = p->next;
    delete p;
    return value;
}

bool evalRPN(const char *expr, Money &res) {
    Number *top = nullptr;
    int count = 0;
    const char *error = nullptr;
    const Money limit{100000, 0}, zero{};

    while (*expr) {
        while (isspace(static_cast<unsigned char>(*expr))) ++expr;
        if (!*expr) break;

        const char *token = expr;
        while (*expr && !isspace(static_cast<unsigned char>(*expr))) ++expr;
        int length = expr - token;
        char op = *token;
        Money value{};

        if (length == 1 && (op == '+' || op == '-' || op == '*')) {
            if (count < 2) {
                cout << "Помилка у виразі: для операції «" << op << "» бракує чисел.\n";
                error = "";
                break;
            }
            Money b = popNumber(top), a = popNumber(top);
            count -= 2;

            if (op == '*') {
                if (b.kop || b.hrn < 1 || b.hrn > 100) {
                    error = "множник має бути цілим числом від 1 до 100.";
                    break;
                }
                value = a * b.hrn;
            } else {
                value = op == '+' ? a + b : a - b;
            }
        } else if (!parseMoney(token, length, value)) {
            cout << "Помилка у виразі: «";
            cout.write(token, length) << "» не є числом або операцією.\n";
            error = "";
            break;
        }

        if (value < zero) {
            error = "проміжний результат від'ємний.";
            break;
        }
        if (limit < value) {
            error = "сума перевищує 100000.00 грн.";
            break;
        }
        top = new Number{value, top};
        ++count;
    }

    if (!error) {
        if (count == 0) error = "порожній вираз.";
        else if (count > 1) {
            cout << "Помилка у виразі: у стеку залишилось чисел: "
                 << count << ", а має бути одне.\n";
            error = "";
        } else if (!(zero < top->value)) {
            error = "кінцевий результат дорівнює 0.00.";
        } else {
            res = top->value;
        }
    }

    while (top) popNumber(top);
    if (error && *error) cout << "Помилка у виразі: " << error << '\n';
    return !error;
}

OrderNode *append(OrderList &list, const Order &order) {
    OrderNode *node = new OrderNode{order, list.tail, nullptr};
    if (list.tail) list.tail->next = node;
    else list.head = node;
    list.tail = node;
    ++list.size;
    return node;
}

OrderNode *findById(const OrderList &list, int id) {
    for (OrderNode *p = list.head; p; p = p->next)
        if (p->order.id == id) return p;
    return nullptr;
}

void erase(OrderList &list, OrderNode *node) {
    if (node->prev) node->prev->next = node->next;
    else list.head = node->next;
    if (node->next) node->next->prev = node->prev;
    else list.tail = node->prev;
    delete node;
    --list.size;
}

void reverse(OrderList &list) {
    OrderNode *p = list.head;
    while (p) {
        OrderNode *next = p->next;
        p->next = p->prev;
        p->prev = next;
        p = next;
    }
    OrderNode *head = list.head;
    list.head = list.tail;
    list.tail = head;
}

void enqueue(QNode *&head, Order &order) {
    QNode **link = &head;
    while (*link && (*link)->order->priority >= order.priority)
        link = &(*link)->next;
    *link = new QNode{&order, *link};
}

void removeQueueNode(QNode *&link) {
    QNode *node = link;
    link = node->next;
    delete node;
}

void dequeueOrder(QNode *&head, const Order &order) {
    QNode **link = &head;
    while ((*link)->order != &order) link = &(*link)->next;
    removeQueueNode(*link);
}

int queueSize(const QNode *head) {
    int size = 0;
    for (; head; head = head->next) ++size;
    return size;
}

void pushAction(Action *&top, ActionType type, const Order &order) {
    top = new Action{type, order, top};
}

Action popAction(Action *&top) {
    Action *node = top;
    Action action = *node;
    top = node->next;
    delete node;
    return action;
}

bool error(const char *message) {
    cout << "Помилка: " << message << '\n';
    return false;
}

bool readMasters(Master *&first) {
    char line[256];
    int count;
    if (!readLine("Кількість майстрів (від 1 до 5): ", line, sizeof line) ||
        !integer(line, count) || count < 1 || count > 5)
        return error("кількість майстрів має бути від 1 до 5.");

    char names[5][24];
    const char *message = "введіть потрібну кількість імен з латинських літер, до 23 символів.";
    if (!readLine("Імена майстрів через пробіл: ", line, sizeof line))
        return error(message);

    char *name = strtok(line, " ");
    for (int i = 0; i < count; ++i) {
        if (!name || !matches(name, 1, 23, letter)) return error(message);
        for (int j = 0; j < i; ++j)
            if (!strcmp(names[j], name)) return error("імена майстрів не повинні повторюватися.");
        strcpy(names[i], name);
        name = strtok(nullptr, " ");
    }
    if (name) return error(message);

    Master *last = nullptr;
    for (int i = 0; i < count; ++i) {
        Master *node = new Master{};
        strcpy(node->name, names[i]);
        if (last) last->next = node;
        else first = node;
        last = node;
    }
    last->next = first;
    return true;
}

bool readOrder(Order &o) {
    char line[256];
    if (!readLine("Ім'я клієнта: ", line, sizeof line) || !matches(line, 1, 15, letter))
        return error("ім'я має містити від 1 до 15 латинських літер.");
    strcpy(o.client.name, line);

    if (!readLine("Телефон (10 цифр): ", line, sizeof line) ||
        !matches(line, 10, 10, digit) || line[0] != '0')
        return error("телефон має складатися з 10 цифр і починатися з 0.");
    strcpy(o.client.phone, line);

    if (!readLine("Дата прийому (ДД.ММ.РРРР): ", line, sizeof line) || !parseDate(line, o.date))
        return error("некоректна дата.");

    int type;
    if (!readLine("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ", line, sizeof line) ||
        !integer(line, type) || type < 1 || type > 3)
        return error("тип пристрою має бути 1, 2 або 3.");

    o.type = static_cast<DeviceType>(type);
    switch (o.type) {
        case DeviceType::PHONE:
            if (!readLine("Останні 6 цифр IMEI: ", line, sizeof line) ||
                !matches(line, 6, 6, digit))
                return error("потрібно рівно 6 цифр.");
            integer(line, o.info.imei);
            break;

        case DeviceType::LAPTOP:
            if (!readLine("Серійний номер: ", line, sizeof line) ||
                !matches(line, 1, 11, [](char c) { return upper(c) || digit(c); }))
                return error("серійний номер має містити від 1 до 11 великих латинських літер або цифр.");
            // Спочатку активуємо масив усередині union.
            o.info.serial[0] = '\0';
            strcpy(o.info.serial, line);
            break;

        case DeviceType::TV: {
            int inches;
            if (!readLine("Діагональ (дюйми): ", line, sizeof line) ||
                !integer(line, inches) || inches < 19 || inches > 100)
                return error("діагональ має бути від 19 до 100 дюймів.");
            o.info.inches = inches;
            break;
        }
    }

    if (!readLine("Опис несправності: ", line, sizeof line) || !line[0] || strlen(line) > 80)
        return error("опис має містити від 1 до 80 байтів.");
    strcpy(o.problem, line);

    if (!readLine("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ", line, sizeof line) ||
        !integer(line, o.priority) || o.priority < 1 || o.priority > 3)
        return error("пріоритет має бути 1, 2 або 3.");

    char *expr = readExpression();
    if (!expr) return false;
    bool valid = evalRPN(expr, o.price);
    delete[] expr;
    return valid;
}

void addOrder(Center &c) {
    Order order{};
    if (!readOrder(order)) return;

    order.id = c.nextId++;
    order.status = Status::WAITING;
    enqueue(c.queue, append(c.journal, order)->order);
    pushAction(c.history, ActionType::ADD, order);

    cout << "Замовлення №" << order.id << " додано: вартість " << order.price
         << " грн, у черзі на ремонт: " << queueSize(c.queue) << ".\n";
}

void showJournal(const Center &c) {
    if (!c.journal.head) {
        cout << "Журнал порожній.\n";
        return;
    }
    const char *border =
        "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    cout << border
         << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n"
         << border;

    for (const OrderNode *p = c.journal.head; p; p = p->next) cout << p->order << '\n';

    cout << border << "Усього замовлень: " << c.journal.size
         << ", у черзі на ремонт: " << queueSize(c.queue) << '\n';
}

void assignOrder(Center &c) {
    if (!c.queue) {
        cout << "Черга на ремонт порожня.\n";
        return;
    }

    Order &order = *c.queue->order;
    removeQueueNode(c.queue);
    order.status = Status::REPAIR;
    strcpy(order.master, c.nextMaster->name);
    c.nextMaster = c.nextMaster->next;

    cout << "Замовлення №" << order.id << " (пріоритет " << order.priority
         << ") передано майстру " << order.master << ".\n"
         << "Несправність: " << order.problem << '\n'
         << "У черзі залишилось: " << queueSize(c.queue) << '\n';
}

OrderNode *askOrder(const OrderList &list) {
    char line[256];
    int id;
    if (!readLine("Номер замовлення: ", line, sizeof line) || !integer(line, id)) {
        error("номер замовлення має бути цілим числом.");
        return nullptr;
    }
    OrderNode *node = findById(list, id);
    if (!node) cout << "Замовлення №" << id << " не знайдено.\n";
    return node;
}

Master *findMaster(Master *first, const char *name) {
    Master *p = first;
    do {
        if (!strcmp(p->name, name)) return p;
        p = p->next;
    } while (p != first);
    return nullptr;
}

void completeOrder(Center &c) {
    OrderNode *node = askOrder(c.journal);
    if (!node) return;

    Order &o = node->order;
    if (o.status == Status::WAITING) {
        cout << "Замовлення №" << o.id << " ще не передано майстру.\n";
    } else if (o.status == Status::DONE) {
        cout << "Замовлення №" << o.id << " уже завершено.\n";
    } else {
        Master *master = findMaster(c.nextMaster, o.master);
        o.status = Status::DONE;
        ++master->completed;
        master->revenue = master->revenue + o.price;

        cout << "Ремонт замовлення №" << o.id << " завершено. Майстер "
             << master->name << ": виконано " << master->completed
             << ", виручка " << master->revenue << " грн.\n";
    }
}

void removeWaiting(Center &c, OrderNode *node) {
    dequeueOrder(c.queue, node->order);
    erase(c.journal, node);
}

void deleteOrder(Center &c) {
    OrderNode *node = askOrder(c.journal);
    if (!node) return;

    if (node->order.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return;
    }

    int id = node->order.id;
    pushAction(c.history, ActionType::REMOVE, node->order);
    removeWaiting(c, node);
    cout << "Замовлення №" << id << " видалено. У журналі: " << c.journal.size
         << ", у черзі: " << queueSize(c.queue) << ".\n";
}

void undo(Center &c) {
    if (!c.history) {
        cout << "Немає дій для скасування.\n";
        return;
    }

    Action action = popAction(c.history);
    int id = action.order.id;
    if (action.type == ActionType::REMOVE) {
        enqueue(c.queue, append(c.journal, action.order)->order);
        cout << "Скасовано видалення замовлення №" << id
             << ": його повернуто в кінець журналу і в чергу.\n";
        return;
    }

    OrderNode *node = findById(c.journal, id);
    if (node->order.status != Status::WAITING) {
        cout << "Додавання замовлення №" << id
             << " скасувати неможливо: його вже передано майстру.\n";
        return;
    }

    removeWaiting(c, node);
    cout << "Скасовано додавання замовлення №" << id << ".\n";
}

Money revenue(const OrderNode *p) {
    if (!p) return {};
    Money rest = revenue(p->next);
    if (p->order.status == Status::DONE) return p->order.price + rest;
    return rest;
}

bool comesBefore(const Order &a, const Order &b) {
    if (b.price < a.price) return true;
    if (a.price < b.price) return false;
    return a.id < b.id;
}

void sortOrders(Order **orders, int size) {
    for (int i = 1; i < size; ++i) {
        Order *order = orders[i];
        int j = i;
        while (j > 0 && comesBefore(*order, *orders[j - 1])) {
            orders[j] = orders[j - 1];
            --j;
        }
        orders[j] = order;
    }
}

void showReport(const Center &c) {
    if (!c.journal.head) {
        cout << "Журнал порожній.\n";
    } else {
        int size = c.journal.size;
        Order **orders = new Order *[size];
        OrderNode *p = c.journal.head;
        for (int i = 0; i < size; ++i, p = p->next) orders[i] = &p->order;

        sortOrders(orders, size);
        cout << "Замовлення за вартістю:\n";
        for (int i = 0; i < size; ++i) {
            const Order &o = *orders[i];
            char price[16];
            sprintf(price, "%d.%02d", o.price.hrn, o.price.kop);
            cout << "  №" << o.id << ' ' << right << setw(10) << price
                 << " грн  " << statusName(o.status) << '\n';
        }

        cout << "Різниця між найдорожчим і найдешевшим: "
             << (orders[0]->price - orders[size - 1]->price) << " грн\n";
        delete[] orders;
    }

    cout << "Виручка за завершеними ремонтами: " << revenue(c.journal.head) << " грн\n"
         << "Майстри, починаючи з наступного в черзі:\n";

    const Master *p = c.nextMaster;
    do {
        cout << "  " << left << setw(12) << p->name << " виконано: " << p->completed
             << ", виручка: " << p->revenue << " грн\n";
        p = p->next;
    } while (p != c.nextMaster);
}

void reverseJournal(OrderList &list) {
    if (!list.head) {
        cout << "Журнал порожній.\n";
        return;
    }
    reverse(list);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head->order.id
         << ", останнім №" << list.tail->order.id << ".\n";
}

void clear(Center &c) {
    while (c.queue) removeQueueNode(c.queue);
    while (c.journal.head) erase(c.journal, c.journal.head);
    while (c.history) popAction(c.history);

    Master *first = c.nextMaster;
    Master *p = first->next;
    while (p != first) {
        Master *next = p->next;
        delete p;
        p = next;
    }
    delete first;
    c.nextMaster = nullptr;
}

int main() {
    Center center;
    if (!readMasters(center.nextMaster)) return 0;

    const char *menu =
        "\n1. Додати замовлення\n"
        "2. Журнал замовлень\n"
        "3. Видати замовлення майстру\n"
        "4. Завершити ремонт\n"
        "5. Видалити замовлення\n"
        "6. Скасувати останню дію\n"
        "7. Звіт\n"
        "8. Розвернути журнал\n"
        "0. Вийти\n"
        "Ваш вибір: ";

    char line[256];
    int choice;
    while (!cin.eof()) {
        if (!readLine(menu, line, sizeof line) || !integer(line, choice)) {
            if (!cin.eof()) error("введіть номер пункту меню.");
            continue;
        }
        if (choice == 0) break;

        switch (choice) {
            case 1: addOrder(center); break;
            case 2: showJournal(center); break;
            case 3: assignOrder(center); break;
            case 4: completeOrder(center); break;
            case 5: deleteOrder(center); break;
            case 6: undo(center); break;
            case 7: showReport(center); break;
            case 8: reverseJournal(center.journal); break;
            default:
                cout << "Помилка: пункту " << choice << " немає в меню.\n";
        }
    }
    clear(center);
}