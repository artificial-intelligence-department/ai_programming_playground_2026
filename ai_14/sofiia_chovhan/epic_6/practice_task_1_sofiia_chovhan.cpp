/*Class Practice Task
Sofiia Chovhan AI 14*/
#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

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
    Money revenue;
    Master* next;
};

struct Action {
    ActionType type;
    Order order;
    Action* next;
};

constexpr int MAX_INT = static_cast<int>(~0u >> 1);
constexpr long long MAX_KOPECKS = 100LL * MAX_INT + 99;
constexpr Money ZERO{0, 0};
constexpr Money PRICE_LIMIT{100000, 0};

// Позначка переповнення для підсумку, який виходить за межі Money.
constexpr Money MONEY_OVERFLOW{0, 100};

bool isOverflow(const Money& money) {
    return money.kop == MONEY_OVERFLOW.kop;
}

long long toKopecks(const Money& money) {
    return 100LL * money.hrn + money.kop;
}

Money fromKopecks(long long total) {
    if (total < -MAX_KOPECKS || total > MAX_KOPECKS) {
        return MONEY_OVERFLOW;
    }
    return {static_cast<int>(total / 100), static_cast<int>(total % 100)};
}

Money operator+(const Money& a, const Money& b) {
    if (isOverflow(a) || isOverflow(b)) {
        return MONEY_OVERFLOW;
    }
    return fromKopecks(toKopecks(a) + toKopecks(b));
}

Money operator-(const Money& a, const Money& b) {
    if (isOverflow(a) || isOverflow(b)) {
        return MONEY_OVERFLOW;
    }
    return fromKopecks(toKopecks(a) - toKopecks(b));
}

Money operator*(const Money& money, int multiplier) {
    if (isOverflow(money)) {
        return MONEY_OVERFLOW;
    }

    const long long total = toKopecks(money);
    const long long factor = multiplier;
    const long long magnitude = factor < 0 ? -factor : factor;

    if (magnitude != 0 &&
        (total < -MAX_KOPECKS / magnitude || total > MAX_KOPECKS / magnitude)) {
        return MONEY_OVERFLOW;
    }

    return fromKopecks(total * factor);
}

bool operator<(const Money& a, const Money& b) {
    return toKopecks(a) < toKopecks(b);
}

void formatMoney(char (&buffer)[32], const Money& money) {
    const long long total = toKopecks(money);
    const long long magnitude = total < 0 ? -total : total;

    std::snprintf(buffer, sizeof buffer, "%s%lld.%02lld",
                  total < 0 ? "-" : "", magnitude / 100, magnitude % 100);
}

std::ostream& operator<<(std::ostream& out, const Money& money) {
    if (isOverflow(money)) {
        return out << "переповнення Money";
    }

    char buffer[32];
    formatMoney(buffer, money);
    return out << buffer;
}

void printRevenue(std::ostream& out, const Money& money) {
    out << money;
    if (!isOverflow(money)) {
        out << " грн";
    }
    out << '\n';
}

struct InputLine {
    char* text = new char[128];
    std::streamsize capacity = 128;

    InputLine() = default;
    InputLine(const InputLine&) = delete;
    InputLine& operator=(const InputLine&) = delete;

    ~InputLine() {
        delete[] text;
    }
};

bool readLine(const char* prompt, InputLine& line) {
    std::cout << prompt;
    std::streamsize used = 0;

    for (;;) {
        std::cin.getline(line.text + used, line.capacity - used);
        if (std::cin.bad()) {
            return false;
        }

        used += std::cin.gcount();
        if (!std::cin.fail()) {
            if (!std::cin.eof()) {
                --used;  // gcount враховує вилучений символ нового рядка.
            }
            break;
        }

        if (std::cin.eof()) {
            // За точного заповнення буфера наступне getline може одразу зустріти EOF.
            if (used == 0) {
                return false;
            }
            break;
        }

        const std::streamsize newCapacity = line.capacity * 2;
        char* larger = new char[static_cast<std::size_t>(newCapacity)];
        std::memcpy(larger, line.text, static_cast<std::size_t>(used));
        delete[] line.text;
        line.text = larger;
        line.capacity = newCapacity;
        std::cin.clear();
    }

    if (used > 0 && line.text[used - 1] == '\r') {
        --used;
    }

    // Вбудований нуль зробив би частину вводу невидимою для C-рядка.
    if (std::memchr(line.text, '\0', static_cast<std::size_t>(used))) {
        used = 0;
    }

    line.text[used] = '\0';
    return true;
}

bool isDigit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool isLatinLetter(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

bool isSpace(char ch) {
    return std::isspace(static_cast<unsigned char>(ch)) != 0;
}

const char* skipSpaces(const char* text) {
    while (isSpace(*text)) {
        ++text;
    }
    return text;
}

bool parseInt(const char* text, int& value) {
    text = skipSpaces(text);
    const bool negative = *text == '-';

    if (*text == '+' || negative) {
        ++text;
    }
    if (!isDigit(*text)) {
        return false;
    }

    const unsigned limit = static_cast<unsigned>(MAX_INT) + negative;
    unsigned magnitude = 0;

    while (isDigit(*text)) {
        const unsigned digit = static_cast<unsigned>(*text++ - '0');
        if (magnitude > (limit - digit) / 10) {
            return false;
        }
        magnitude = magnitude * 10 + digit;
    }

    if (*skipSpaces(text) != '\0') {
        return false;
    }

    if (negative && magnitude == limit) {
        value = -MAX_INT - 1;
    } else {
        value = static_cast<int>(magnitude);
        if (negative) {
            value = -value;
        }
    }
    return true;
}

bool inRange(int value, int minimum, int maximum) {
    return minimum <= value && value <= maximum;
}

bool parseDigits(const char* text, std::size_t count, int& value) {
    value = 0;
    for (std::size_t i = 0; i < count; ++i) {
        if (!isDigit(text[i])) {
            return false;
        }
        value = value * 10 + (text[i] - '0');
    }
    return true;
}

bool parseDate(const char* text, Date& date) {
    if (std::strlen(text) != 10 || text[2] != '.' || text[5] != '.' ||
        !parseDigits(text, 2, date.day) ||
        !parseDigits(text + 3, 2, date.month) ||
        !parseDigits(text + 6, 4, date.year) ||
        !inRange(date.month, 1, 12) || !inRange(date.year, 2000, 2099)) {
        return false;
    }

    const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    const bool leap =
        date.year % 4 == 0 && (date.year % 100 != 0 || date.year % 400 == 0);
    const int maxDay = daysInMonth[date.month - 1] + (date.month == 2 && leap);

    return inRange(date.day, 1, maxDay);
}

bool parseMasterNames(const char* text, int count, char (&names)[5][24]) {
    for (int i = 0; i < count; ++i) {
        const char* start = skipSpaces(text);
        text = start;

        while (isLatinLetter(*text)) {
            ++text;
        }

        const auto length = text - start;
        if (length < 1 || length > 23 || (*text != '\0' && !isSpace(*text))) {
            return false;
        }

        std::memcpy(names[i], start, static_cast<std::size_t>(length));
        names[i][length] = '\0';

        for (int j = 0; j < i; ++j) {
            if (std::strcmp(names[i], names[j]) == 0) {
                return false;
            }
        }
    }
    return *skipSpaces(text) == '\0';
}

struct MoneyNode {
    Money value;
    MoneyNode* next;
};

struct MoneyStack {
    MoneyNode* top = nullptr;

    MoneyStack() = default;
    MoneyStack(const MoneyStack&) = delete;
    MoneyStack& operator=(const MoneyStack&) = delete;

    void push(const Money& money) {
        top = new MoneyNode{money, top};
    }

    Money pop() {
        MoneyNode* node = top;
        const Money money = node->value;
        top = node->next;
        delete node;
        return money;
    }

    ~MoneyStack() {
        while (top) {
            pop();
        }
    }
};

bool parseMoneyToken(const char* first, const char* last, Money& money) {
    const char* current = first;
    while (current != last && isDigit(*current)) {
        ++current;
    }

    const auto digits = current - first;
    if (digits < 1 || digits > 6 ||
        !parseDigits(first, static_cast<std::size_t>(digits), money.hrn)) {
        return false;
    }

    money.kop = 0;
    if (current == last) {
        return true;
    }
    if (*current++ != '.') {
        return false;
    }

    const auto fraction = last - current;
    if ((fraction != 1 && fraction != 2) ||
        !parseDigits(current, static_cast<std::size_t>(fraction), money.kop)) {
        return false;
    }

    if (fraction == 1) {
        money.kop *= 10;
    }
    return true;
}

bool evalRPN(const char* expr, Money& res) {
    MoneyStack stack;
    const char* first = skipSpaces(expr);

    while (*first != '\0') {
        const char* last = first;
        while (*last != '\0' && !isSpace(*last)) {
            ++last;
        }

        const char op = *first;
        if (last - first == 1 && (op == '+' || op == '-' || op == '*')) {
            if (!stack.top || !stack.top->next) {
                return false;
            }

            const Money right = stack.pop();
            Money& left = stack.top->value;

            switch (op) {
                case '+':
                    left = left + right;
                    break;
                case '-':
                    left = left - right;
                    break;
                case '*':
                    if (right.kop != 0 || !inRange(right.hrn, 1, 100)) {
                        return false;
                    }
                    left = left * right.hrn;
                    break;
            }

            if (isOverflow(left) || left < ZERO || PRICE_LIMIT < left) {
                return false;
            }
        } else {
            Money money{};
            if (!parseMoneyToken(first, last, money) || PRICE_LIMIT < money) {
                return false;
            }
            stack.push(money);
        }

        first = skipSpaces(last);
    }

    if (!stack.top || stack.top->next || !(ZERO < stack.top->value)) {
        return false;
    }
    res = stack.top->value;
    return true;
}

bool inputError(const char* message) {
    std::cout << message << '\n';
    return false;
}

bool readDeviceInfo(InputLine& line, Order& order) {
    int value;

    switch (order.type) {
        case DeviceType::PHONE:
            if (!readLine("Останні 6 цифр IMEI: ", line)) {
                return false;
            }
            if (std::strlen(line.text) != 6 || !parseDigits(line.text, 6, value)) {
                return inputError("Некоректний IMEI. Потрібно рівно 6 цифр.");
            }
            order.info.imei = value;
            return true;

        case DeviceType::LAPTOP: {
            if (!readLine("Серійний номер: ", line)) {
                return false;
            }
            const std::size_t length = std::strlen(line.text);
            if (length < 1 || length > 11 ||
                std::strspn(line.text, "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789") != length) {
                return inputError(
                    "Некоректний серійний номер. Введіть від 1 до 11 "
                    "великих латинських літер або цифр.");
            }
            for (std::size_t i = 0; i <= length; ++i) {
                order.info.serial[i] = line.text[i];
            }
            return true;
        }

        case DeviceType::TV:
            if (!readLine("Діагональ у дюймах (19–100): ", line)) {
                return false;
            }
            if (!parseInt(line.text, value) || !inRange(value, 19, 100)) {
                return inputError(
                    "Некоректна діагональ. Введіть ціле число від 19 до 100.");
            }
            order.info.inches = value;
            return true;
    }
    return false;
}

bool readOrder(InputLine& line, Order& order) {
    if (!readLine("Ім'я клієнта: ", line)) {
        return false;
    }
    const std::size_t nameLength = std::strlen(line.text);
    if (nameLength < 1 || nameLength > 15 ||
        std::strspn(line.text, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz") != nameLength) {
        return inputError(
            "Некоректне ім'я клієнта. Введіть від 1 до 15 латинських літер.");
    }
    std::strcpy(order.client.name, line.text);

    if (!readLine("Телефон (10 цифр): ", line)) {
        return false;
    }
    if (std::strlen(line.text) != 10 || line.text[0] != '0' ||
        std::strspn(line.text, "0123456789") != 10) {
        return inputError("Некоректний телефон. Потрібно 10 цифр, перша з яких 0.");
    }
    std::strcpy(order.client.phone, line.text);

    if (!readLine("Дата прийому (ДД.ММ.РРРР): ", line)) {
        return false;
    }
    if (!parseDate(line.text, order.date)) {
        return inputError(
            "Некоректна дата. Введіть реальну дату у форматі ДД.ММ.РРРР "
            "з роком 2000–2099.");
    }

    if (!readLine("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ", line)) {
        return false;
    }
    int type;
    if (!parseInt(line.text, type) || !inRange(type, 1, 3)) {
        return inputError("Некоректний тип пристрою. Введіть число від 1 до 3.");
    }
    order.type = static_cast<DeviceType>(type);
    if (!readDeviceInfo(line, order)) {
        return false;
    }

    if (!readLine("Опис несправності: ", line)) {
        return false;
    }
    const std::size_t problemLength = std::strlen(line.text);
    if (problemLength < 1 || problemLength >= sizeof order.problem) {
        return inputError("Некоректний опис несправності. Потрібно від 1 до 80 байтів.");
    }
    std::strcpy(order.problem, line.text);

    if (!readLine("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ", line)) {
        return false;
    }
    if (!parseInt(line.text, order.priority) || !inRange(order.priority, 1, 3)) {
        return inputError("Некоректний пріоритет. Введіть число від 1 до 3.");
    }

    if (!readLine("Вартість (обернений польський запис): ", line)) {
        return false;
    }
    if (!evalRPN(line.text, order.price)) {
        return inputError("Некоректний вираз вартості.");
    }

    order.status = Status::WAITING;
    return true;
}

void printCell(std::ostream& out, const char* text, int width, bool right = false) {
    // setw рахує байти, тому додаємо байти продовження символів UTF-8.
    for (const char* p = text; *p; ++p) {
        if ((static_cast<unsigned char>(*p) & 0xC0) == 0x80) {
            ++width;
        }
    }

    const auto alignment = out.flags() & std::ios_base::adjustfield;
    out << (right ? std::right : std::left) << std::setw(width) << text << " | ";
    out.setf(alignment, std::ios_base::adjustfield);
}

void printColumns(std::ostream& out, const char* id, const char* date,
                  const char* name, const char* phone, const char* type,
                  const char* details, const char* priority, const char* price,
                  const char* status, const char* master, const char* problem) {
    printCell(out, id, 10, true);
    printCell(out, date, 10);
    printCell(out, name, 15);
    printCell(out, phone, 10);
    printCell(out, type, 9);
    printCell(out, details, 14);
    printCell(out, priority, 9, true);
    printCell(out, price, 9, true);
    printCell(out, status, 9);
    printCell(out, master, 23);
    out << problem;
}

void printTableHeader() {
    printColumns(std::cout, "№", "Дата", "Клієнт", "Телефон", "Пристрій",
                 "Деталі", "Пріоритет", "Вартість", "Статус", "Майстер",
                 "Опис несправності");
    std::cout << '\n';
}

const char* statusName(Status status) {
    switch (status) {
        case Status::WAITING: return "очікує";
        case Status::REPAIR: return "у ремонті";
        case Status::DONE: return "завершено";
    }
    return "";
}

std::ostream& operator<<(std::ostream& out, const Order& order) {
    char id[16];
    char date[32];
    char details[16];
    char priority[16];
    char price[32];
    const char* device = "";

    std::snprintf(id, sizeof id, "%d", order.id);
    std::snprintf(date, sizeof date, "%02d.%02d.%04d",
                  order.date.day, order.date.month, order.date.year);
    std::snprintf(priority, sizeof priority, "%d", order.priority);
    formatMoney(price, order.price);

    switch (order.type) {
        case DeviceType::PHONE:
            device = "телефон";
            std::snprintf(details, sizeof details, "IMEI %06d", order.info.imei);
            break;
        case DeviceType::LAPTOP:
            device = "ноутбук";
            std::snprintf(details, sizeof details, "SN %s", order.info.serial);
            break;
        case DeviceType::TV:
            device = "телевізор";
            std::snprintf(details, sizeof details, "%d inch", order.info.inches);
            break;
    }

    printColumns(out, id, date, order.client.name, order.client.phone, device,
                 details, priority, price, statusName(order.status),
                 order.master[0] ? order.master : "—", order.problem);
    return out;
}

OrderNode* findById(const OrderList& list, int id) {
    for (OrderNode* node = list.head; node; node = node->next) {
        if (node->order.id == id) {
            return node;
        }
    }
    return nullptr;
}

void appendOrder(OrderList& list, OrderNode* node) {
    node->prev = list.tail;
    if (list.tail) {
        list.tail->next = node;
    } else {
        list.head = node;
    }
    list.tail = node;
    ++list.size;
}

void eraseOrder(OrderList& list, OrderNode* node) {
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

    --list.size;
    delete node;
}

void enqueue(RepairQueue& queue, QNode* queued) {
    QNode** position = &queue.head;
    // Новий або відновлений запис стає після всіх рівних за пріоритетом.
    while (*position && (*position)->order->priority >= queued->order->priority) {
        position = &(*position)->next;
    }
    queued->next = *position;
    *position = queued;
    ++queue.size;
}

void eraseQueueNode(RepairQueue& queue, QNode** position) {
    QNode* removed = *position;
    *position = removed->next;
    --queue.size;
    delete removed;
}

void eraseFromQueue(RepairQueue& queue, const Order* order) {
    QNode** position = &queue.head;
    while (*position && (*position)->order != order) {
        position = &(*position)->next;
    }
    if (*position) {
        eraseQueueNode(queue, position);
    }
}

void appendMaster(Master*& first, Master*& tail, const char* name) {
    Master* node = new Master{};
    std::strcpy(node->name, name);

    if (tail) {
        tail->next = node;
    } else {
        first = node;
    }

    node->next = first;
    tail = node;
}

Master& takeNextMaster(Master*& next) {
    Master& master = *next;
    next = master.next;
    return master;
}

Master* findMaster(Master& first, const char* name) {
    Master* current = &first;
    do {
        if (std::strcmp(current->name, name) == 0) {
            return current;
        }
        current = current->next;
    } while (current != &first);

    return nullptr;
}

void printMasters(const Master& first) {
    std::cout << "Майстри, починаючи з наступного в черзі:\n";
    const Master* master = &first;

    do {
        std::cout << master->name << " | завершено: " << master->completed
                  << " | виручка: ";
        printRevenue(std::cout, master->revenue);
        master = master->next;
    } while (master != &first);
}

void clearMasters(Master*& first) {
    if (!first) {
        return;
    }

    Master* current = first->next;
    // Розмикаємо кільце, щоб останнім звільнити перший вузол.
    first->next = nullptr;

    do {
        Master* next = current->next;
        delete current;
        current = next;
    } while (current);

    first = nullptr;
}

void pushAction(Action*& top, Action* action) {
    action->next = top;
    top = action;
}

void popAction(Action*& top) {
    Action* removed = top;
    top = removed->next;
    delete removed;
}

struct ServiceCenter {
    OrderList journal;
    RepairQueue queue;
    Master* nextMaster = nullptr;
    Action* history = nullptr;
    long long nextId = 101;

    ServiceCenter() = default;
    ServiceCenter(const ServiceCenter&) = delete;
    ServiceCenter& operator=(const ServiceCenter&) = delete;

    ~ServiceCenter() {
        close();
    }

    void close() {
        while (queue.head) {
            eraseQueueNode(queue, &queue.head);
        }
        while (journal.head) {
            eraseOrder(journal, journal.head);
        }
        while (history) {
            popAction(history);
        }
        clearMasters(nextMaster);
    }
};

bool readMasters(ServiceCenter& center, InputLine& line) {
    int count;
    if (!readLine("Кількість майстрів (від 1 до 5): ", line)) {
        return false;
    }
    if (!parseInt(line.text, count) || !inRange(count, 1, 5)) {
        return inputError(
            "Некоректна кількість майстрів. Введіть ціле число від 1 до 5.");
    }
    if (!readLine("Імена майстрів через пробіл: ", line)) {
        return false;
    }

    char names[5][24];
    if (!parseMasterNames(line.text, count, names)) {
        return inputError(
            "Некоректні імена майстрів. Введіть потрібну кількість різних імен "
            "з латинських літер, до 23 символів кожне.");
    }

    Master* tail = nullptr;
    for (int i = 0; i < count; ++i) {
        appendMaster(center.nextMaster, tail, names[i]);
    }
    return true;
}

void appendWaiting(ServiceCenter& center, const Order& order) {
    OrderNode* node = new OrderNode{order, nullptr, nullptr};
    QNode* queued;

    try {
        queued = new QNode{&node->order, nullptr};
    } catch (...) {
        delete node;
        throw;
    }

    appendOrder(center.journal, node);
    enqueue(center.queue, queued);
}

void removeWaiting(ServiceCenter& center, OrderNode* node) {
    // Черга посилається на замовлення, яке належить вузлу журналу.
    eraseFromQueue(center.queue, &node->order);
    eraseOrder(center.journal, node);
}

void addOrder(ServiceCenter& center, InputLine& line) {
    Order order{};
    if (!readOrder(line, order)) {
        return;
    }
    if (center.nextId > MAX_INT) {
        std::cout << "Вичерпано номери замовлень.\n";
        return;
    }

    order.id = static_cast<int>(center.nextId);
    Action* action = new Action{ActionType::ADD, order, nullptr};

    try {
        appendWaiting(center, order);
    } catch (...) {
        delete action;
        throw;
    }

    pushAction(center.history, action);
    ++center.nextId;

    std::cout << "Замовлення №" << order.id << " додано: вартість " << order.price
              << " грн, у черзі на ремонт: " << center.queue.size << ".\n";
}

void printJournal(const ServiceCenter& center) {
    if (!center.journal.head) {
        std::cout << "Журнал замовлень порожній.\n";
    } else {
        printTableHeader();
        for (const OrderNode* node = center.journal.head; node; node = node->next) {
            std::cout << node->order << '\n';
        }
    }

    std::cout << "Замовлень у журналі: " << center.journal.size
              << ", у черзі на ремонт: " << center.queue.size << ".\n";
}

void assignOrder(ServiceCenter& center) {
    if (!center.queue.head) {
        std::cout << "Черга на ремонт порожня.\n";
        return;
    }

    Order& order = *center.queue.head->order;
    eraseQueueNode(center.queue, &center.queue.head);
    const Master& master = takeNextMaster(center.nextMaster);

    order.status = Status::REPAIR;
    std::strcpy(order.master, master.name);

    std::cout << "Замовлення №" << order.id << " (пріоритет " << order.priority
              << ") видано майстру " << master.name << ".\n"
              << "Опис несправності: " << order.problem << '\n'
              << "Залишилося у черзі: " << center.queue.size << ".\n";
}

OrderNode* readOrderById(const OrderList& journal, InputLine& line) {
    if (!readLine("Номер замовлення: ", line)) {
        return nullptr;
    }

    int id;
    if (!parseInt(line.text, id)) {
        std::cout << "Некоректний номер замовлення. Введіть ціле число.\n";
        return nullptr;
    }

    OrderNode* node = findById(journal, id);
    if (!node) {
        std::cout << "Замовлення №" << id << " не знайдено.\n";
    }
    return node;
}

void finishRepair(ServiceCenter& center, InputLine& line) {
    OrderNode* node = readOrderById(center.journal, line);
    if (!node) {
        return;
    }

    Order& order = node->order;
    if (order.status == Status::WAITING) {
        std::cout << "Замовлення №" << order.id << " ще не передано майстру.\n";
        return;
    }
    if (order.status == Status::DONE) {
        std::cout << "Замовлення №" << order.id << " вже завершено.\n";
        return;
    }

    Master* master = findMaster(*center.nextMaster, order.master);
    if (!master) {
        std::cout << "Майстра для замовлення №" << order.id << " не знайдено.\n";
        return;
    }

    order.status = Status::DONE;
    ++master->completed;
    master->revenue = master->revenue + order.price;

    std::cout << "Ремонт замовлення №" << order.id << " завершено. Майстер "
              << master->name << ", вартість " << order.price << " грн.\n";
}

void deleteOrder(ServiceCenter& center, InputLine& line) {
    OrderNode* node = readOrderById(center.journal, line);
    if (!node) {
        return;
    }
    if (node->order.status != Status::WAITING) {
        std::cout << "Видалити можна лише замовлення, яке очікує ремонту.\n";
        return;
    }

    pushAction(center.history, new Action{ActionType::REMOVE, node->order, nullptr});
    const int id = node->order.id;
    removeWaiting(center, node);

    std::cout << "Замовлення №" << id << " видалено. У черзі на ремонт: "
              << center.queue.size << ".\n";
}

void undo(ServiceCenter& center) {
    const Action* action = center.history;
    if (!action) {
        std::cout << "Стек дій порожній.\n";
        return;
    }

    const int id = action->order.id;
    if (action->type == ActionType::REMOVE) {
        appendWaiting(center, action->order);
        std::cout << "Замовлення №" << id << " відновлено. У черзі на ремонт: "
                  << center.queue.size << ".\n";
    } else {
        OrderNode* node = findById(center.journal, id);
        if (node && node->order.status == Status::WAITING) {
            removeWaiting(center, node);
            std::cout << "Додавання замовлення №" << id
                      << " скасовано. У черзі на ремонт: " << center.queue.size << ".\n";
        } else {
            std::cout << "Додавання замовлення №" << id
                      << " можна скасувати лише поки воно очікує ремонту.\n";
        }
    }

    popAction(center.history);
}

bool comesBefore(const Order& a, const Order& b) {
    if (b.price < a.price) {
        return true;
    }
    if (a.price < b.price) {
        return false;
    }
    return a.id < b.id;
}

void sortOrders(Order** orders, int size) {
    for (int i = 1; i < size; ++i) {
        Order* order = orders[i];
        int position = i;

        while (position > 0 && comesBefore(*order, *orders[position - 1])) {
            orders[position] = orders[position - 1];
            --position;
        }
        orders[position] = order;
    }
}

Money revenue(const OrderNode* p) {
    if (!p) {
        return ZERO;
    }

    const Money rest = revenue(p->next);
    if (p->order.status == Status::DONE) {
        return p->order.price + rest;
    }
    return rest;
}

void report(const ServiceCenter& center) {
    std::cout << "Звіт\n";
    const int size = center.journal.size;

    if (size == 0) {
        std::cout << "Журнал замовлень порожній.\n";
    } else {
        Order** orders = new Order*[size];
        int index = 0;

        for (OrderNode* node = center.journal.head; node; node = node->next) {
            orders[index++] = &node->order;
        }

        sortOrders(orders, size);
        printTableHeader();
        for (int i = 0; i < size; ++i) {
            std::cout << *orders[i] << '\n';
        }

        const Money difference = orders[0]->price - orders[size - 1]->price;
        delete[] orders;

        std::cout << "Різниця між найдорожчим і найдешевшим замовленням: "
                  << difference << " грн.\n";
    }

    std::cout << "Виручка за завершеними ремонтами: ";
    printRevenue(std::cout, revenue(center.journal.head));
    printMasters(*center.nextMaster);
}

void reverseJournal(OrderList& list) {
    if (!list.head) {
        std::cout << "Журнал замовлень порожній.\n";
        return;
    }

    for (OrderNode* node = list.head; node; node = node->prev) {
        OrderNode* oldPrev = node->prev;
        node->prev = node->next;
        node->next = oldPrev;
    }

    OrderNode* oldHead = list.head;
    list.head = list.tail;
    list.tail = oldHead;

    std::cout << "Журнал розвернуто. Перше замовлення №" << list.head->order.id
              << ", останнє №" << list.tail->order.id << ".\n";
}

void printMenu() {
    std::cout << "\n1. Додати замовлення\n"
                 "2. Журнал замовлень\n"
                 "3. Видати замовлення майстру\n"
                 "4. Завершити ремонт\n"
                 "5. Видалити замовлення\n"
                 "6. Скасувати останню дію\n"
                 "7. Звіт\n"
                 "8. Розвернути журнал\n"
                 "0. Вийти\n";
}

int main() {
    try {
        ServiceCenter center;
        InputLine line;
        if (!readMasters(center, line)) {
            return 0;
        }

        while (std::cin && !std::cin.eof()) {
            printMenu();
            if (!readLine("Ваш вибір: ", line)) {
                break;
            }

            int choice;
            if (!parseInt(line.text, choice)) {
                std::cout << "Некоректний пункт меню.\n";
                continue;
            }

            switch (choice) {
                case 0:
                    center.close();
                    return 0;
                case 1:
                    addOrder(center, line);
                    break;
                case 2:
                    printJournal(center);
                    break;
                case 3:
                    assignOrder(center);
                    break;
                case 4:
                    finishRepair(center, line);
                    break;
                case 5:
                    deleteOrder(center, line);
                    break;
                case 6:
                    undo(center);
                    break;
                case 7:
                    report(center);
                    break;
                case 8:
                    reverseJournal(center.journal);
                    break;
                default:
                    std::cout << "Некоректний пункт меню.\n";
                    break;
            }
        }
    } catch (...) {
        std::cerr << "Не вдалося продовжити роботу програми.\n";
        return 1;
    }
    return 0;
}