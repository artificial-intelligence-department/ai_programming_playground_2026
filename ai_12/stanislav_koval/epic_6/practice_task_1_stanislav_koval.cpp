#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>
#include <string>

using namespace std;

bool countMasters(int& n) {
    char line[256];
    cout << "Кількість майстрів: ";
     if (!cin.getline(line, sizeof(line))) {
        cout << "Не вдалося зчитати кількість майстрів.\n";
        return false;
    }
    int i = 0;
    while (isspace(static_cast<unsigned char>(line[i]))) {
        i++;
    }

    n = 0;
    while (line[i] >= '0' && line[i] <= '9' && n <= 5) {
        n = n * 10 + (line[i] - '0');
        i++;
    }

    while (isspace(static_cast<unsigned char>(line[i]))) {
        i++;
    }

    if (n < 1 || n > 5 || line[i] != '\0') {
        cout << "Помилка: введіть ціле число від 1 до 5.\n";
        return false;
    }

    return true;
}

bool isLatin(char ch) {
    return (ch >= 'A' && ch <= 'Z' || ch >= 'a' && ch <= 'z');
}

bool namesWorker(int n, char names[][24]) {
    char line[256];
    cout << "Імена майстрів через пробіл: ";

    if (!cin.getline(line, sizeof(line))) {
        cout << "Не вдалося зчитати імена майстрів.\n";
        return false;
    }

    char* word = strtok(line, " ");

    for (int i = 0; i < n; i++) {
        if (word == nullptr) {
            cout << "Помилка: введено замало імен.\n";
            return false;
        }

        if (strlen(word) > 23) {
            cout << "Помилка: ім'я має містити до 23 літер.\n";
            return false;
        }

        for (int j = 0; word[j] != '\0'; j++) {
            if (!isLatin(word[j])) {
                cout << "Помилка: дозволені лише латинські літери.\n";
                return false;
            }
        }

        for (int j = 0; j < i; j++) {
            if (strcmp(names[j], word) == 0) {
                cout << "Помилка: імена не повинні повторюватися.\n";
                return false;
            }
        }

        strcpy(names[i], word);
        word = strtok(nullptr, " ");
    }

    if (word != nullptr) {
        cout << "Помилка: введено забагато імен.\n";
        return false;
    }

    return true;
}

enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionType { ADD, REMOVE };

struct Money {
    int hrn;
    int kop;
};


long long cents(const Money& value) {
    return 100 * value.hrn + value.kop;
}

Money fromCents(long long value) {
    return {static_cast<int>(value / 100), static_cast<int>(value % 100)};
}

Money operator+(const Money& a, const Money& b) {
    return fromCents(cents(a) + cents(b));
}

Money operator-(const Money& a, const Money& b) {
    return fromCents(cents(a) - cents(b));
}

Money operator*(const Money& value, int count) {
    return fromCents(cents(value) * count);
}

bool operator<(const Money& a, const Money& b) {
    return cents(a) < cents(b);
}

ostream& operator<<(ostream& os, const Money& value) {
    long long total = cents(value);
    if (total < 0) {
        os << '-';
        total = -total;
    }
    char oldFill = os.fill('0');
    os << total / 100 << '.' << right << setw(2) << total % 100;
    os.fill(oldFill);
    return os;
}

struct Date { int day, month, year; };
struct Client { char name[16]; char phone[11]; };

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

struct RepairQueue {
    QNode* head = nullptr;
    int size = 0;
};

struct Master {
    char name[24];
    int completed;
    Money income;
    Master* next;
};

struct Action {
    ActionType type;
    Order order;
    Action* next;
};

struct ValueNode {
    Money value;
    ValueNode* next;
};

bool space(char ch) {
    return isspace(static_cast<unsigned char>(ch)) != 0;
}

bool digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool validName(const char* name) {
    if (name[0] == '\0' || strlen(name) > 15) {
        return false;
    }
    for (int i = 0; name[i]; i++) {
        if (!isLatin(name[i])) {
            return false;
        }
    }
    return true;
}

bool readLine(const char* prompt, char* line, int capacity) {
    cout << prompt;
    if (cin.getline(line, capacity)) {
        int length = static_cast<int>(cin.gcount()) - (cin.eof() ? 0 : 1);
        if (length > 0 && line[length - 1] == '\r') {
            line[--length] = '\0';
        }
        return strlen(line) == static_cast<unsigned>(length);
    }

    if (!cin.eof() && !cin.bad()) {
        do {
            cin.clear();
            cin.getline(line, capacity);
        } while (cin.fail() && !cin.eof() && !cin.bad());
    }
    return false;
}

bool parseInt(const char* line, int& value) {
    while (space(*line)) {
        line++;
    }
    bool negative = *line == '-';
    if (*line == '+' || *line == '-') {
        line++;
    }
    if (!digit(*line)) {
        return false;
    }
    const long long maxInt = static_cast<unsigned>(-1) / 2;
    const long long limit = maxInt + (negative ? 1 : 0);
    long long number = 0;
    while (digit(*line)) {
        number = number * 10 + (*line - '0');
        if (number > limit) {
            return false;
        }
        line++;
    }
    while (space(*line)) {
        line++;
    }
    if (*line != '\0') {
        return false;
    }
    value = static_cast<int>(negative ? -number : number);
    return true;
}

bool readInt(const char* prompt, int& value) {
    char line[256];
    return readLine(prompt, line, sizeof(line)) && parseInt(line, value);
}

bool exactDigits(const char* line, unsigned length) {
    if (strlen(line) != length) {
        return false;
    }
    for (unsigned i = 0; i < length; i++) {
        if (!digit(line[i])) {
            return false;
        }
    }
    return true;
}

bool parseDate(const char* line, Date& date) {
    if (strlen(line) != 10 || line[2] != '.' || line[5] != '.') {
        return false;
    }
    for (int i = 0; i < 10; i++) {
        if (i != 2 && i != 5 && !digit(line[i])) {
            return false;
        }
    }
    date.day = 10 * (line[0] - '0') + (line[1] - '0');
    date.month = 10 * (line[3] - '0') + (line[4] - '0');
    date.year = 0;
    for (int i = 6; i < 10; i++) {
        date.year = date.year * 10 + (line[i] - '0');
    }
    if (date.year < 2000 || date.year > 2099 ||
        date.month < 1 || date.month > 12) {
        return false;
    }
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (date.year % 4 == 0) {
        days[1]++;
    }
    return date.day >= 1 && date.day <= days[date.month - 1];
}

bool validSerial(const char* serial) {
    unsigned length = strlen(serial);
    if (length == 0 || length > 11) {
        return false;
    }
    for (unsigned i = 0; i < length; i++) {
        char ch = serial[i];
        if (!digit(ch) && !(ch >= 'A' && ch <= 'Z')) {
            return false;
        }
    }
    return true;
}

bool error(const char* message) {
    cout << "Помилка: " << message << '\n';
    return false;
}

Master* makeMasterRing(const char names[][24], int count) {
    Master* first = nullptr;
    Master* last = nullptr;
    for (int i = 0; i < count; i++) {
        Master* node = new Master{};
        strcpy(node->name, names[i]);
        if (last != nullptr) {
            last->next = node;
        } else {
            first = node;
        }
        last = node;
    }
    last->next = first;
    return first;
}

Master* findMaster(Master* first, const char* name) {
    Master* node = first;
    do {
        if (strcmp(node->name, name) == 0) {
            return node;
        }
        node = node->next;
    } while (node != first);
    return nullptr;
}

void clearMasters(Master* first) {
    Master* node = first->next;
    while (node != first) {
        Master* next = node->next;
        delete node;
        node = next;
    }
    delete first;
}

OrderNode* appendOrder(OrderList& list, const Order& order) {
    OrderNode* node = new OrderNode{order, list.tail, nullptr};
    if (list.tail != nullptr) {
        list.tail->next = node;
    } else {
        list.head = node;
    }
    list.tail = node;
    list.size++;
    return node;
}

OrderNode* findById(const OrderList& list, int id) {
    for (OrderNode* node = list.head; node != nullptr; node = node->next) {
        if (node->order.id == id) {
            return node;
        }
    }
    return nullptr;
}

void eraseOrder(OrderList& list, OrderNode* node) {
    if (node->prev != nullptr) {
        node->prev->next = node->next;
    } else {
        list.head = node->next;
    }
    if (node->next != nullptr) {
        node->next->prev = node->prev;
    } else {
        list.tail = node->prev;
    }
    delete node;
    list.size--;
}

void reverseList(OrderList& list) {
    for (OrderNode* node = list.head; node != nullptr; node = node->prev) {
        OrderNode* next = node->next;
        node->next = node->prev;
        node->prev = next;
    }
    OrderNode* oldHead = list.head;
    list.head = list.tail;
    list.tail = oldHead;
}

void enqueue(RepairQueue& queue, Order* order) {
    QNode** link = &queue.head;
    while (*link != nullptr && (*link)->order->priority >= order->priority) {
        link = &(*link)->next;
    }
    *link = new QNode{order, *link};
    queue.size++;
}

Order* dequeue(RepairQueue& queue) {
    if (queue.head == nullptr) {
        return nullptr;
    }
    QNode* first = queue.head;
    Order* order = first->order;
    queue.head = first->next;
    delete first;
    queue.size--;
    return order;
}

void removeFromQueue(RepairQueue& queue, const Order* order) {
    QNode** link = &queue.head;
    while (*link != nullptr && (*link)->order != order) {
        link = &(*link)->next;
    }
    if (*link != nullptr) {
        QNode* node = *link;
        *link = node->next;
        delete node;
        queue.size--;
    }
}

void remember(Action*& history, ActionType type, const Order& order) {
    history = new Action{type, order, history};
}

Action popAction(Action*& history) {
    Action* first = history;
    Action action = *first;
    history = first->next;
    delete first;
    return action;
}

Money popValue(ValueNode*& stack) {
    ValueNode* first = stack;
    Money value = first->value;
    stack = first->next;
    delete first;
    return value;
}

bool parseMoney(const char* token, Money& value) {
    int whole = 0;
    int fraction = 0;
    int wholeDigits = 0;
    int fractionDigits = 0;

    while (digit(*token)) {
        if (++wholeDigits > 6) {
            return false;
        }
        whole = whole * 10 + (*token++ - '0');
    }
    if (wholeDigits == 0) {
        return false;
    }
    if (*token == '.') {
        token++;
        while (digit(*token)) {
            if (++fractionDigits > 2) {
                return false;
            }
            fraction = fraction * 10 + (*token++ - '0');
        }
        if (fractionDigits == 0) {
            return false;
        }
    }
    if (*token != '\0') {
        return false;
    }
    value = {whole, fractionDigits == 1 ? fraction * 10 : fraction};
    return true;
}

bool evalRPN(const char* expr, Money& res) {
    const Money maximum{100000, 0};
    ValueNode* stack = nullptr;
    int count = 0;
    bool valid = true;

    while (*expr != '\0') {
        while (space(*expr)) {
            expr++;
        }
        const char* start = expr;
        while (*expr != '\0' && !space(*expr)) {
            expr++;
        }
        int length = static_cast<int>(expr - start);
        if (length == 0) {
            break;
        }

        char op = *start;
        Money value{};
        if (length == 1 && (op == '+' || op == '-' || op == '*')) {
            if (count < 2) {
                cout << "Помилка у виразі: для операції «" << op << "» бракує чисел.\n";
                valid = false;
                break;
            }
            Money right = popValue(stack);
            Money left = popValue(stack);
            count -= 2;

            if (op == '+') {
                value = left + right;
            } else if (op == '-') {
                value = left - right;
            } else {
                if (right.kop != 0 || right.hrn < 1 || right.hrn > 100) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                    valid = false;
                    break;
                }
                value = left * right.hrn;
            }
        } else {
            char token[10];
            if (length < static_cast<int>(sizeof(token))) {
                memcpy(token, start, length);
                token[length] = '\0';
            }
            if (length >= static_cast<int>(sizeof(token)) || !parseMoney(token, value)) {
                cout << "Помилка у виразі: «";
                cout.write(start, length);
                cout << "» не є числом або операцією.\n";
                valid = false;
                break;
            }
        }

        if (value < Money{0, 0}) {
            cout << "Помилка у виразі: проміжний результат від'ємний.\n";
            valid = false;
            break;
        }
        if (maximum < value) {
            cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
            valid = false;
            break;
        }
        stack = new ValueNode{value, stack};
        count++;
    }

    if (valid) {
        if (count == 0) {
            cout << "Помилка у виразі: порожній вираз.\n";
            valid = false;
        } else if (count != 1) {
            cout << "Помилка у виразі: у стеку залишилось чисел: " << count
                 << ", а має бути одне.\n";
            valid = false;
        } else if (cents(stack->value) == 0) {
            cout << "Помилка у виразі: кінцева вартість має бути більшою за нуль.\n";
            valid = false;
        } else {
            res = stack->value;
        }
    }
    while (stack != nullptr) {
        popValue(stack);
    }
    return valid;
}

bool readDevice(Order& order) {
    int type;
    char line[256];
    if (!readInt("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ", type) ||
        type < 1 || type > 3) {
        return error("тип пристрою має бути 1, 2 або 3.");
    }
    order.type = static_cast<DeviceType>(type);

    switch (order.type) {
        case DeviceType::PHONE:
            if (!readLine("Останні 6 цифр IMEI: ", line, sizeof(line)) ||
                !exactDigits(line, 6)) {
                return error("потрібно рівно 6 цифр.");
            }
            parseInt(line, order.info.imei);
            break;
        case DeviceType::LAPTOP:
            if (!readLine("Серійний номер: ", line, sizeof(line)) || !validSerial(line)) {
                return error("серійний номер має містити 1–11 великих латинських літер або цифр.");
            }
            order.info.serial[0] = '\0';
            strcpy(order.info.serial, line);
            break;
        case DeviceType::TV:
            order.info.inches = 0;
            if (!readInt("Діагональ (дюйми): ", order.info.inches) ||
                order.info.inches < 19 || order.info.inches > 100) {
                return error("діагональ має бути від 19 до 100 дюймів.");
            }
            break;
    }
    return true;
}

bool readOrder(Order& order) {
    char line[256];
    if (!readLine("Ім'я клієнта: ", line, sizeof(line)) || !validName(line)) {
        return error("ім'я має містити від 1 до 15 латинських літер.");
    }
    strcpy(order.client.name, line);

    if (!readLine("Телефон (10 цифр): ", line, sizeof(line)) ||
        !exactDigits(line, 10) || line[0] != '0') {
        return error("телефон має складатися з 10 цифр і починатися з 0.");
    }
    strcpy(order.client.phone, line);

    if (!readLine("Дата прийому (ДД.ММ.РРРР): ", line, sizeof(line)) ||
        !parseDate(line, order.date)) {
        return error("некоректна дата.");
    }
    if (!readDevice(order)) {
        return false;
    }
    if (!readLine("Опис несправності: ", line, sizeof(line)) ||
        line[0] == '\0' || strlen(line) > 80) {
        return error("опис має містити від 1 до 80 байтів.");
    }
    strcpy(order.problem, line);

    if (!readInt("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ", order.priority) ||
        order.priority < 1 || order.priority > 3) {
        return error("пріоритет має бути 1, 2 або 3.");
    }
    string expression;
    cout << "Вартість (обернений польський запис): ";
    if (!getline(cin, expression)) {
        return error("не вдалося прочитати вираз вартості.");
    }
    if (expression.find('\0') != string::npos) {
        return error("невідомий токен у виразі вартості.");
    }
    if (!expression.empty() && expression.back() == '\r') {
        expression.pop_back();
    }
    return evalRPN(expression.c_str(), order.price);
}

const char* statusName(Status status) {
    switch (status) {
        case Status::WAITING: return "WAITING";
        case Status::REPAIR: return "REPAIR";
        case Status::DONE: return "DONE";
    }
    return "";
}

ostream& operator<<(ostream& os, const Order& order) {
    char date[16], details[24], price[24];
    const char* type = "";
    snprintf(date, sizeof(date), "%02d.%02d.%04d",
             order.date.day, order.date.month, order.date.year);
    snprintf(price, sizeof(price), "%d.%02d", order.price.hrn, order.price.kop);
    switch (order.type) {
        case DeviceType::PHONE:
            type = "PHONE";
            snprintf(details, sizeof(details), "IMEI %06d", order.info.imei);
            break;
        case DeviceType::LAPTOP:
            type = "LAPTOP";
            snprintf(details, sizeof(details), "SN %s", order.info.serial);
            break;
        case DeviceType::TV:
            type = "TV";
            snprintf(details, sizeof(details), "%d inch", order.info.inches);
            break;
    }
    return os << "| " << right << setw(3) << order.id
              << " | " << left << setw(15) << order.client.name
              << " | " << setw(10) << order.client.phone
              << " | " << setw(10) << date
              << " | " << setw(6) << type
              << " | " << setw(14) << details
              << " | " << right << setw(2) << order.priority
              << " | " << left << setw(7) << statusName(order.status)
              << " | " << right << setw(9) << price << " |\n";
}

Money revenue(const OrderNode* node) {
    if (node == nullptr) {
        return {0, 0};
    }
    Money rest = revenue(node->next);
    if (node->order.status == Status::DONE) {
        return node->order.price + rest;
    }
    return rest;
}

void addOrder(OrderList& list, RepairQueue& queue, Action*& history, long long& nextId) {
    Order order{};
    if (!readOrder(order)) {
        return;
    }
    if (nextId > static_cast<unsigned>(-1) / 2) {
        error("номери замовлень вичерпано.");
        return;
    }

    order.id = static_cast<int>(nextId++);
    order.status = Status::WAITING;
    OrderNode* node = appendOrder(list, order);
    enqueue(queue, &node->order);
    remember(history, ActionType::ADD, order);
    cout << "Замовлення №" << order.id << " додано: вартість " << order.price
         << " грн, у черзі на ремонт: " << queue.size << ".\n";
}

void showJournal(const OrderList& list, const RepairQueue& queue) {
    if (list.head == nullptr) {
        cout << "Журнал порожній.\n";
    } else {
        const char border[] =
            "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
        cout << border
             << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n"
             << border;
        for (const OrderNode* node = list.head; node != nullptr; node = node->next) {
            cout << node->order;
        }
        cout << border;
    }
    cout << "Усього замовлень: " << list.size << ", у черзі на ремонт: " << queue.size << '\n';
}

void assignOrder(RepairQueue& queue, Master*& nextMaster) {
    Order* order = dequeue(queue);
    if (order == nullptr) {
        cout << "Черга на ремонт порожня.\n";
        return;
    }
    order->status = Status::REPAIR;
    strcpy(order->master, nextMaster->name);
    nextMaster = nextMaster->next;

    cout << "Замовлення №" << order->id << " (пріоритет " << order->priority
         << ") передано майстру " << order->master << ".\n"
         << "Несправність: " << order->problem << '\n'
         << "У черзі залишилось: " << queue.size << '\n';
}

OrderNode* findRequestedOrder(const OrderList& list) {
    int id;
    if (!readInt("Номер замовлення: ", id)) {
        error("номер замовлення має бути цілим числом.");
        return nullptr;
    }
    OrderNode* node = findById(list, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено.\n";
    }
    return node;
}

void completeOrder(const OrderList& list, Master* nextMaster) {
    OrderNode* node = findRequestedOrder(list);
    if (node == nullptr) {
        return;
    }
    Order& order = node->order;
    if (order.status == Status::WAITING) {
        cout << "Замовлення №" << order.id << " ще не передано майстру.\n";
        return;
    }
    if (order.status == Status::DONE) {
        cout << "Замовлення №" << order.id << " уже завершено.\n";
        return;
    }

    Master* master = findMaster(nextMaster, order.master);
    order.status = Status::DONE;
    master->completed++;
    master->income = master->income + order.price;
    cout << "Ремонт замовлення №" << order.id << " завершено. Майстер "
         << master->name << ": виконано " << master->completed
         << ", виручка " << master->income << " грн.\n";
}

void deleteOrder(OrderList& list, RepairQueue& queue, Action*& history) {
    OrderNode* node = findRequestedOrder(list);
    if (node == nullptr) {
        return;
    }
    if (node->order.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return;
    }

    int id = node->order.id;
    remember(history, ActionType::REMOVE, node->order);
    removeFromQueue(queue, &node->order);
    eraseOrder(list, node);
    cout << "Замовлення №" << id << " видалено. У журналі: "
         << list.size << ", у черзі: " << queue.size << ".\n";
}

void undo(OrderList& list, RepairQueue& queue, Action*& history) {
    if (history == nullptr) {
        cout << "Немає дій для скасування.\n";
        return;
    }
    Action action = popAction(history);
    int id = action.order.id;
    if (action.type == ActionType::REMOVE) {
        OrderNode* node = appendOrder(list, action.order);
        enqueue(queue, &node->order);
        cout << "Скасовано видалення замовлення №" << id
             << ": його повернуто в кінець журналу і в чергу.\n";
        return;
    }

    OrderNode* node = findById(list, id);
    if (node == nullptr || node->order.status != Status::WAITING) {
        cout << "Додавання замовлення №" << id
             << " скасувати неможливо: його вже передано майстру.\n";
        return;
    }
    removeFromQueue(queue, &node->order);
    eraseOrder(list, node);
    cout << "Скасовано додавання замовлення №" << id << ".\n";
}

bool comesBefore(const Order& a, const Order& b) {
    if (b.price < a.price) {
        return true;
    }
    return !(a.price < b.price) && a.id < b.id;
}

void sortOrders(Order** orders, int size) {
    for (int i = 1; i < size; i++) {
        Order* current = orders[i];
        int j = i;
        while (j > 0 && comesBefore(*current, *orders[j - 1])) {
            orders[j] = orders[j - 1];
            j--;
        }
        orders[j] = current;
    }
}

void showReport(const OrderList& list, const Master* nextMaster) {
    if (list.size == 0) {
        cout << "Журнал порожній.\n";
    } else {
        Order** orders = new Order*[list.size];
        int i = 0;
        for (OrderNode* node = list.head; node != nullptr; node = node->next) {
            orders[i++] = &node->order;
        }
        sortOrders(orders, list.size);

        cout << "Замовлення за вартістю:\n";
        for (int j = 0; j < list.size; j++) {
            const Order& order = *orders[j];
            cout << "  №" << order.id << "  " << order.price
                 << " грн  " << statusName(order.status) << '\n';
        }
        Money difference = orders[0]->price - orders[list.size - 1]->price;
        delete[] orders;
        cout << "Різниця між найдорожчим і найдешевшим: " << difference << " грн\n";
    }

    cout << "Виручка за завершеними ремонтами: " << revenue(list.head) << " грн\n"
         << "Майстри, починаючи з наступного в черзі:\n";
    const Master* master = nextMaster;
    do {
        cout << "  " << left << setw(23) << master->name << right
             << " виконано: " << master->completed << ", виручка: "
             << master->income << " грн\n";
        master = master->next;
    } while (master != nextMaster);
}

void reverseJournal(OrderList& list) {
    if (list.head == nullptr) {
        cout << "Журнал порожній.\n";
        return;
    }
    reverseList(list);
    cout << "Журнал розвернуто: тепер першим іде замовлення №"
         << list.head->order.id << ", останнім №" << list.tail->order.id << ".\n";
}

void clearData(OrderList& list, RepairQueue& queue, Action*& history, Master* masters) {
    while (queue.head != nullptr) {
        dequeue(queue);
    }
    while (list.head != nullptr) {
        eraseOrder(list, list.head);
    }
    while (history != nullptr) {
        popAction(history);
    }
    clearMasters(masters);
}

int main() {
    int n;
    if (!countMasters(n)) return 1;

    char names[5][24];
    if(!namesWorker(n, names)) return 1;

    Master* nextMaster = makeMasterRing(names, n);
    OrderList list;
    RepairQueue queue;
    Action* history = nullptr;
    long long nextId = 101;

    int choice=0;
    do {
        cout << "=== МЕНЮ ===" << endl;
        cout << "1. Додати замовлення" << endl;
        cout << "2. Журнал замовлень" << endl;
        cout << "3. Видати замовлення майстру" << endl;
        cout << "4. Завершити ремонт" << endl;
        cout << "5. Видалити замовлення" << endl;
        cout << "6. Скасувати останню дію" << endl;
        cout << "7. Звіт" << endl;
        cout << "8. Розвернути журнал" << endl;
        cout << "0. Вихід" << endl;

        input:
            cout << "Виберіть опцію: ";
            if (!(cin >> choice)) {
                if (cin.eof() || cin.bad()) {
                    break;
                }
                cin.clear();
                cin.ignore(1000, '\n');
                choice = -1;
            } else {
                cin.ignore(1000, '\n');
            }

        switch (choice) {
            case 1:
                addOrder(list, queue, history, nextId);
                break;
            case 2:
                showJournal(list, queue);
                break;
            case 3:
                assignOrder(queue, nextMaster);
                break;
            case 4:
                completeOrder(list, nextMaster);
                break;
            case 5:
                deleteOrder(list, queue, history);
                break;
            case 6:
                undo(list, queue, history);
                break;
            case 7:
                showReport(list, nextMaster);
                break;
            case 8:
                reverseJournal(list);
                break;
            case 0:
                cout << "Вихід з програми." << endl;
                break;
            default:
                cout << "Невірний вибір. Спробуйте ще раз." << endl;
                goto input;
        }
    } while (choice != 0);

    clearData(list, queue, history, nextMaster);
    return 0;
}
