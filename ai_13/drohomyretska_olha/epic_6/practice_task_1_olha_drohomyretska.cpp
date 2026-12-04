/* 
Сервісний центр: черга ремонтів
Дрогомирецька Ольга
Ші-13
*/
#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

// Моделі даних сервісного центру
enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionType { ADD, REMOVE };

union DeviceInfo {
    // Поле Order::type визначає, які з цих даних можна читати.
    int imei;
    char serial[12];
    int inches;
};

struct Order {
    struct Client {
        char name[16];
        char phone[11];
    };

    struct Date {
        int day;
        int month;
        int year;
    };

    struct Money {
        int hrn;
        int kop;
        int billionsHrn = 0;  // Старші розряди сукупної виручки.
    };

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

using Money = Order::Money;

struct OrderNode {
    Order order;
    OrderNode *prev;
    OrderNode *next;
};

struct OrderList {
    OrderNode *head = nullptr;
    OrderNode *tail = nullptr;
    int size = 0;
};

// Пам'ять замовлення належить журналу. Черга зберігає адресу того самого запису.
struct QNode {
    Order *order;
    QNode *next;
};

struct RepairQueue {
    QNode *head = nullptr;
    int size = 0;
};

struct Master {
    char name[24];
    int completed;
    Money earnings;
    Master *next;
};

// Копія в історії дозволяє відновити замовлення після звільнення вузла журналу.
struct Action {
    ActionType type;
    Order order;
    Action *next;
};

struct NumberNode {
    Money value;
    NumberNode *next;
};

constexpr long long HRN_PER_BILLION = 1'000'000'000LL;
constexpr Money MAX_PRICE{100000, 0};
constexpr int MAX_INT = static_cast<int>(~0u >> 1);

// Спільна одиниця для всіх операцій — цілі копійки. Це дає точні грошові суми.
long long toKop(const Money &amount) {
    return (amount.billionsHrn * HRN_PER_BILLION + amount.hrn) * 100 + amount.kop;
}

Money fromKop(long long kop) {
    return {
        static_cast<int>(kop / 100 % HRN_PER_BILLION),
        static_cast<int>(kop % 100),
        static_cast<int>(kop / 100 / HRN_PER_BILLION)
    };
}

Money operator+(const Money &left, const Money &right) {
    return fromKop(toKop(left) + toKop(right));
}

Money operator-(const Money &left, const Money &right) {
    return fromKop(toKop(left) - toKop(right));
}

Money operator*(const Money &amount, int count) {
    return fromKop(toKop(amount) * count);
}

bool operator<(const Money &left, const Money &right) {
    return toKop(left) < toKop(right);
}

void formatMoney(const Money &amount, char (&text)[32]) {
    long long kop = toKop(amount);
    const char *sign = kop < 0 ? "-" : "";
    if (kop < 0) {
        kop = -kop;
    }
    snprintf(text, sizeof text, "%s%lld.%02lld", sign, kop / 100, kop % 100);
}

ostream &operator<<(ostream &out, const Money &amount) {
    char text[32];
    formatMoney(amount, text);
    return out << text;
}

const char *statusName(Status status) {
    switch (status) {
        case Status::WAITING: return "WAITING";
        case Status::REPAIR: return "REPAIR";
        case Status::DONE: return "DONE";
    }
    return "";
}

ostream &operator<<(ostream &out, const Order &order) {
    int idWidth = out.width() > 3 ? static_cast<int>(out.width()) : 3;
    out.width(0);
    char details[15]{};
    const char *typeName = "";
    switch (order.type) {
        case DeviceType::PHONE:
            typeName = "PHONE";
            snprintf(details, sizeof details, "IMEI %06d", order.info.imei);
            break;
        case DeviceType::LAPTOP:
            typeName = "LAPTOP";
            snprintf(details, sizeof details, "SN %s", order.info.serial);
            break;
        case DeviceType::TV:
            typeName = "TV";
            snprintf(details, sizeof details, "%d inch", order.info.inches);
            break;
    }

    char date[11];
    snprintf(date, sizeof date, "%02d.%02d.%04d",
             order.date.day, order.date.month, order.date.year);
    char price[32];
    formatMoney(order.price, price);

    return out << "| " << right << setw(idWidth) << order.id
               << " | " << left << setw(15) << order.client.name
               << " | " << setw(10) << order.client.phone
               << " | " << setw(10) << date
               << " | " << setw(6) << typeName
               << " | " << setw(14) << details
               << " | " << right << setw(2) << order.priority
               << " | " << left << setw(7) << statusName(order.status)
               << " | " << right << setw(9) << price << " |";
}

// Операції з журналом, чергою, історією та кільцем майстрів

OrderNode *appendOrder(OrderList &list, const Order &order) {
    OrderNode *node = new OrderNode{order, list.tail, nullptr};
    if (list.tail) {
        list.tail->next = node;
    } else {
        list.head = node;
    }
    list.tail = node;
    ++list.size;
    return node;
}

OrderNode *findById(const OrderList &list, int id) {
    for (OrderNode *node = list.head; node; node = node->next) {
        if (node->order.id == id) {
            return node;
        }
    }
    return nullptr;
}

void removeOrder(OrderList &list, OrderNode *node) {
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
    --list.size;
}

void enqueue(RepairQueue &queue, Order *order) {
    // Шукаємо місце після всіх рівних пріоритетів. Це правило діє і при відновленні з Undo.
    QNode **position = &queue.head;
    while (*position && (*position)->order->priority >= order->priority) {
        position = &(*position)->next;
    }
    *position = new QNode{order, *position};
    ++queue.size;
}

void removeFromQueue(RepairQueue &queue, QNode **position) {
    QNode *node = *position;
    *position = node->next;
    delete node;
    --queue.size;
}

Order *dequeue(RepairQueue &queue) {
    if (!queue.head) {
        return nullptr;
    }
    Order *order = queue.head->order;
    removeFromQueue(queue, &queue.head);
    return order;
}

void removeWaitingOrder(OrderList &list, RepairQueue &queue, OrderNode *node) {
    // Спочатку вилучаємо посилання з черги, поки адреса замовлення ще дійсна.
    QNode **position = &queue.head;
    while (*position && (*position)->order != &node->order) {
        position = &(*position)->next;
    }
    if (*position) {
        removeFromQueue(queue, position);
    }
    removeOrder(list, node);
}

void pushAction(Action *&top, ActionType type, const Order &order) {
    top = new Action{type, order, top};
}

Action *popAction(Action *&top) {
    Action *action = top;
    top = top->next;
    return action;
}

Master *findMaster(Master *first, const char *name) {
    // Пошук можна починати з будь-якого майстра. Повне коло закінчується на стартовому вузлі.
    Master *master = first;
    do {
        if (strcmp(master->name, name) == 0) {
            return master;
        }
        master = master->next;
    } while (master != first);
    return nullptr;
}

void clearMasters(Master *first) {
    Master *master = first->next;
    while (master != first) {
        Master *next = master->next;
        delete master;
        master = next;
    }
    delete first;
}

// Зчитування рядків і перевірка введення

bool isSpace(char ch) {
    return isspace(static_cast<unsigned char>(ch)) != 0;
}

const char *skipSpaces(const char *text) {
    while (isSpace(*text)) {
        ++text;
    }
    return text;
}

const char *endOfWord(const char *text) {
    while (*text && !isSpace(*text)) {
        ++text;
    }
    return text;
}

bool isDigit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool isLatinLetter(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

bool validName(const char *name, size_t length, size_t maximum) {
    if (length == 0 || length > maximum) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        if (!isLatinLetter(name[i])) {
            return false;
        }
    }
    return true;
}

bool parseInt(const char *text, int &result) {
    text = skipSpaces(text);
    bool negative = *text == '-';
    if (*text == '+' || *text == '-') {
        ++text;
    }
    if (!isDigit(*text)) {
        return false;
    }

    unsigned int limit = static_cast<unsigned int>(MAX_INT) + negative;
    unsigned int number = 0;
    while (isDigit(*text)) {
        unsigned int digit = *text - '0';
        if (number > (limit - digit) / 10) {
            return false;
        }
        number = number * 10 + digit;
        ++text;
    }
    if (*skipSpaces(text)) {
        return false;
    }
    if (negative && number == limit) {
        result = -MAX_INT - 1;
    } else {
        result = negative ? -static_cast<int>(number) : static_cast<int>(number);
    }
    return true;
}

bool validDigits(const char *text, size_t count) {
    if (strlen(text) != count) {
        return false;
    }
    for (size_t i = 0; i < count; ++i) {
        if (!isDigit(text[i])) {
            return false;
        }
    }
    return true;
}

int readDigits(const char *text, int count) {
    int number = 0;
    for (int i = 0; i < count; ++i) {
        number = number * 10 + (text[i] - '0');
    }
    return number;
}

bool parseDate(const char *text, Order::Date &date) {
    if (strlen(text) != 10) {
        return false;
    }
    for (int i = 0; i < 10; ++i) {
        if (i == 2 || i == 5) {
            if (text[i] != '.') {
                return false;
            }
        } else if (!isDigit(text[i])) {
            return false;
        }
    }

    int day = readDigits(text, 2);
    int month = readDigits(text + 3, 2);
    int year = readDigits(text + 6, 4);
    if (year < 2000 || year > 2099 || month < 1 || month > 12) {
        return false;
    }
    const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int lastDay = daysInMonth[month - 1];
    // Для дозволених років 2000–2099 достатньо перевірити подільність на 4.
    if (month == 2 && year % 4 == 0) {
        ++lastDay;
    }
    if (day < 1 || day > lastDay) {
        return false;
    }
    date = {day, month, year};
    return true;
}

bool validSerial(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 11) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        if (!(text[i] >= 'A' && text[i] <= 'Z') && !isDigit(text[i])) {
            return false;
        }
    }
    return true;
}

struct InputLine {
    streamsize capacity = 128;
    char *text = new char[capacity];

    ~InputLine() {
        delete[] text;
    }
};

bool readLine(InputLine &line, const char *prompt) {
    if (!cin || cin.eof()) {
        return false;
    }
    cout << prompt;

    streamsize used = 0;
    while (!cin.getline(line.text + used, line.capacity - used)) {
        if (cin.eof() || cin.bad()) {
            return false;
        }
        // Довгий вираз може заповнити буфер. Зберігаємо прочитане й дочитуємо решту рядка.
        used += cin.gcount();
        line.capacity *= 2;
        char *larger = new char[line.capacity];
        memcpy(larger, line.text, used);
        delete[] line.text;
        line.text = larger;
        cin.clear();
    }

    streamsize length = used + cin.gcount();
    if (!cin.eof()) {
        --length;  // getline також рахує прочитаний роздільник.
    }
    if (length > 0 && line.text[length - 1] == '\r') {
        line.text[--length] = '\0';
    }
    if (memchr(line.text, '\0', length)) {
        line.text[0] = '\0';
    }
    return true;
}

bool inputError(const char *message) {
    cout << "Помилка: " << message << '\n';
    return false;
}

Master *readMasters(InputLine &line) {
    int count;
    if (!readLine(line, "Кількість майстрів (від 1 до 5): ")) {
        return nullptr;
    }
    if (!parseInt(line.text, count) || count < 1 || count > 5) {
        inputError("кількість майстрів має бути цілим числом від 1 до 5.");
        return nullptr;
    }
    if (!readLine(line, "Імена майстрів через пробіл: ")) {
        return nullptr;
    }

    char names[5][24];
    int readCount = 0;
    const char *word = skipSpaces(line.text);
    while (*word && readCount < count) {
        const char *end = endOfWord(word);
        size_t length = end - word;
        if (!validName(word, length, 23)) {
            break;
        }
        memcpy(names[readCount], word, length);
        names[readCount][length] = '\0';
        ++readCount;
        word = skipSpaces(end);
    }
    if (readCount != count || *word) {
        cout << "Помилка: кількість імен має дорівнювати " << count
             << ", кожне ім'я з латинських літер, до 23 символів.\n";
        return nullptr;
    }
    for (int i = 0; i < count; ++i) {
        for (int j = 0; j < i; ++j) {
            if (strcmp(names[i], names[j]) == 0) {
                inputError("імена майстрів не повинні повторюватися.");
                return nullptr;
            }
        }
    }

    Master *first = nullptr;
    Master *last = nullptr;
    for (int i = 0; i < count; ++i) {
        Master *master = new Master{};
        strcpy(master->name, names[i]);
        if (last) {
            last->next = master;
        } else {
            first = master;
        }
        last = master;
    }
    // Якщо майстер один, його наступник — він сам.
    last->next = first;
    return first;
}

// Обчислення вартості в оберненому польському записі

Money popNumber(NumberNode *&top) {
    NumberNode *node = top;
    Money value = node->value;
    top = node->next;
    delete node;
    return value;
}

bool parseMoney(const char *token, const char *end, Money &amount) {
    const char *position = token;
    while (position != end && isDigit(*position)) {
        ++position;
    }
    auto wholeDigits = position - token;
    if (wholeDigits < 1 || wholeDigits > 6) {
        return false;
    }
    int hryvnias = readDigits(token, static_cast<int>(wholeDigits));
    int kopecks = 0;
    if (position != end) {
        if (*position++ != '.') {
            return false;
        }
        auto fractionDigits = end - position;
        if (fractionDigits < 1 || fractionDigits > 2 || !isDigit(position[0])
            || (fractionDigits == 2 && !isDigit(position[1]))) {
            return false;
        }
        kopecks = readDigits(position, static_cast<int>(fractionDigits));
        if (fractionDigits == 1) {
            kopecks *= 10;
        }
    }
    amount = {hryvnias, kopecks};
    return true;
}

bool evalRPN(const char *expr, Money &res) {
    NumberNode *top = nullptr;
    size_t size = 0;
    const char *token = skipSpaces(expr);
    while (*token) {
        const char *end = endOfWord(token);
        char op = *token;
        Money value{};
        if (end - token == 1 && (op == '+' || op == '-' || op == '*')) {
            if (size < 2) {
                cout << "Помилка у виразі: для операції «" << op << "» бракує чисел.\n";
                break;
            }
            // На вершині лежить правий операнд. Порядок особливо важливий для віднімання.
            Money right = popNumber(top);
            Money left = popNumber(top);
            size -= 2;

            if (op == '+') {
                value = left + right;
            } else if (op == '-') {
                value = left - right;
                if (value < Money{}) {
                    cout << "Помилка у виразі: проміжний результат від'ємний.\n";
                    break;
                }
            } else {
                if (right.kop != 0 || right.hrn < 1 || right.hrn > 100) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                    break;
                }
                value = left * right.hrn;
            }
        } else if (!parseMoney(token, end, value)) {
            cout << "Помилка у виразі: «";
            cout.write(token, end - token);
            cout << "» не є числом або операцією.\n";
            break;
        }
        // Межа діє на кожне число й проміжний результат, навіть якщо далі сума зменшиться.
        if (MAX_PRICE < value) {
            cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
            break;
        }
        top = new NumberNode{value, top};
        ++size;
        token = skipSpaces(end);
    }

    if (!*token) {
        if (size == 0) {
            cout << "Помилка у виразі: порожній вираз.\n";
        } else if (size != 1) {
            cout << "Помилка у виразі: у стеку залишилось чисел: " << size
                 << ", а має бути одне.\n";
        } else if (toKop(top->value) == 0) {
            cout << "Помилка у виразі: кінцева вартість має бути більшою за 0.00 грн.\n";
        } else {
            res = popNumber(top);
            return true;
        }
    }

    while (top) {
        popNumber(top);
    }
    return false;
}

bool readDevice(InputLine &line, Order &order) {
    int type;
    if (!readLine(line, "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ")) {
        return false;
    }
    if (!parseInt(line.text, type) || type < 1 || type > 3) {
        return inputError("тип пристрою має бути 1, 2 або 3.");
    }
    order.type = static_cast<DeviceType>(type);
    switch (order.type) {
        case DeviceType::PHONE:
            if (!readLine(line, "Останні 6 цифр IMEI: ")) {
                return false;
            }
            if (!validDigits(line.text, 6)) {
                return inputError("потрібно рівно 6 цифр.");
            }
            order.info.imei = readDigits(line.text, 6);
            break;
        case DeviceType::LAPTOP:
            if (!readLine(line, "Серійний номер: ")) {
                return false;
            }
            if (!validSerial(line.text)) {
                return inputError("серійний номер має містити від 1 до 11 великих латинських літер або цифр.");
            }
            for (size_t i = 0, length = strlen(line.text); i <= length; ++i) {
                order.info.serial[i] = line.text[i];
            }
            break;
        case DeviceType::TV:
            int inches;
            if (!readLine(line, "Діагональ (19–100 дюймів): ")) {
                return false;
            }
            if (!parseInt(line.text, inches) || inches < 19 || inches > 100) {
                return inputError("діагональ має бути цілим числом від 19 до 100.");
            }
            order.info.inches = inches;
            break;
    }
    return true;
}

bool readOrder(InputLine &line, Order &order) {
    if (!readLine(line, "Ім'я клієнта: ")) {
        return false;
    }
    if (!validName(line.text, strlen(line.text), 15)) {
        return inputError("ім'я має містити від 1 до 15 латинських літер.");
    }
    strcpy(order.client.name, line.text);

    if (!readLine(line, "Телефон (10 цифр): ")) {
        return false;
    }
    if (!validDigits(line.text, 10) || line.text[0] != '0') {
        return inputError("телефон має складатися з 10 цифр і починатися з 0.");
    }
    strcpy(order.client.phone, line.text);

    if (!readLine(line, "Дата прийому (ДД.ММ.РРРР): ")) {
        return false;
    }
    if (!parseDate(line.text, order.date)) {
        return inputError("некоректна дата.");
    }
    if (!readDevice(line, order)) {
        return false;
    }

    if (!readLine(line, "Опис несправності: ")) {
        return false;
    }
    size_t length = strlen(line.text);
    if (length == 0 || length >= sizeof order.problem) {
        return inputError("опис несправності має містити від 1 до 80 байтів.");
    }
    strcpy(order.problem, line.text);

    if (!readLine(line, "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ")) {
        return false;
    }
    if (!parseInt(line.text, order.priority) || order.priority < 1 || order.priority > 3) {
        return inputError("пріоритет має бути 1, 2 або 3.");
    }
    return readLine(line, "Вартість (обернений польський запис): ")
        && evalRPN(line.text, order.price);
}

OrderNode *readOrderById(InputLine &line, const OrderList &list) {
    int id;
    if (!readLine(line, "Номер замовлення: ")) {
        return nullptr;
    }
    if (!parseInt(line.text, id)) {
        inputError("номер замовлення має бути цілим числом.");
        return nullptr;
    }
    OrderNode *node = findById(list, id);
    if (!node) {
        cout << "Замовлення №" << id << " не знайдено.\n";
    }
    return node;
}

// Дії меню над поточним станом сервісного центру

void addOrder(InputLine &line, OrderList &list, RepairQueue &queue,
              Action *&history, long long &nextId) {
    // Поки триває перевірка полів, замовлення існує лише локально. Помилка не витрачає номер.
    Order order{};
    if (!readOrder(line, order)) {
        return;
    }
    if (nextId > MAX_INT) {
        inputError("вичерпано номери замовлень.");
        return;
    }
    order.id = static_cast<int>(nextId++);
    order.status = Status::WAITING;
    OrderNode *node = appendOrder(list, order);
    enqueue(queue, &node->order);
    pushAction(history, ActionType::ADD, order);

    cout << "Замовлення №" << order.id << " додано: вартість " << order.price
         << " грн, у черзі на ремонт: " << queue.size << ".\n";
}

void printJournal(const OrderList &list, const RepairQueue &queue) {
    if (!list.head) {
        cout << "Журнал порожній.\n";
        return;
    }
    int maxId = list.head->order.id;
    for (const OrderNode *node = list.head->next; node; node = node->next) {
        if (maxId < node->order.id) {
            maxId = node->order.id;
        }
    }
    int idWidth = 1;
    for (; maxId >= 10; maxId /= 10) {
        ++idWidth;
    }
    const char borderSuffix[] = "+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    const char dashes[] = "------------";
    char border[sizeof dashes + sizeof borderSuffix];
    snprintf(border, sizeof border, "+%.*s%s", idWidth + 2, dashes, borderSuffix);
    cout << border << "| " << setw(idWidth - 1) << ""
         << "№ | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n"
         << border;
    for (const OrderNode *node = list.head; node; node = node->next) {
        cout.width(idWidth);
        cout << node->order << '\n';
    }
    cout << border << "Усього замовлень: " << list.size
         << ", у черзі на ремонт: " << queue.size << '\n';
}

void assignOrder(RepairQueue &queue, Master *&nextMaster) {
    Order *order = dequeue(queue);
    if (!order) {
        cout << "Черга на ремонт порожня.\n";
        return;
    }
    order->status = Status::REPAIR;
    strcpy(order->master, nextMaster->name);
    // Курсор рухається після успішної видачі. Звіт починає обхід саме з цього майстра.
    nextMaster = nextMaster->next;

    cout << "Замовлення №" << order->id << " (пріоритет " << order->priority
         << ") передано майстру " << order->master << ".\n"
         << "Несправність: " << order->problem << '\n'
         << "У черзі залишилось: " << queue.size << '\n';
}

void finishRepair(InputLine &line, const OrderList &list, Master *nextMaster) {
    OrderNode *node = readOrderById(line, list);
    if (!node) {
        return;
    }
    Order &order = node->order;
    if (order.status == Status::WAITING) {
        cout << "Замовлення №" << order.id << " ще не передано майстру.\n";
        return;
    }
    if (order.status == Status::DONE) {
        cout << "Замовлення №" << order.id << " уже завершено.\n";
        return;
    }
    // Попередні перевірки гарантують, що цей ремонт ще не враховано у виручці.
    Master *master = findMaster(nextMaster, order.master);
    order.status = Status::DONE;
    ++master->completed;
    master->earnings = master->earnings + order.price;

    cout << "Ремонт замовлення №" << order.id << " завершено. Майстер " << master->name
         << ": виконано " << master->completed << ", виручка " << master->earnings << " грн.\n";
}

void deleteOrder(InputLine &line, OrderList &list, RepairQueue &queue, Action *&history) {
    OrderNode *node = readOrderById(line, list);
    if (!node) {
        return;
    }
    if (node->order.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return;
    }
    int id = node->order.id;
    pushAction(history, ActionType::REMOVE, node->order);
    removeWaitingOrder(list, queue, node);

    cout << "Замовлення №" << id << " видалено. У журналі: " << list.size
         << ", у черзі: " << queue.size << ".\n";
}

void undo(OrderList &list, RepairQueue &queue, Action *&history) {
    if (!history) {
        cout << "Немає дій для скасування.\n";
        return;
    }
    // Запис знімаємо навіть тоді, коли замовлення вже видане й скасувати додавання неможливо.
    Action *action = popAction(history);
    int id = action->order.id;
    if (action->type == ActionType::REMOVE) {
        OrderNode *node = appendOrder(list, action->order);
        enqueue(queue, &node->order);
        cout << "Скасовано видалення замовлення №" << id
             << ": його повернуто в кінець журналу і в чергу.\n";
    } else {
        OrderNode *node = findById(list, id);
        if (node && node->order.status == Status::WAITING) {
            removeWaitingOrder(list, queue, node);
            cout << "Скасовано додавання замовлення №" << id << ". У журналі: "
                 << list.size << ", у черзі: " << queue.size << ".\n";
        } else {
            cout << "Додавання замовлення №" << id
                 << " скасувати неможливо: його вже передано майстру.\n";
        }
    }
    delete action;
}

// Сортування й підсумки для звіту

bool comesBefore(const Order &a, const Order &b) {
    if (a.price < b.price) {
        return false;
    }
    if (b.price < a.price) {
        return true;
    }
    return a.id < b.id;
}

void quickSort(Order **orders, int left, int right) {
    while (left < right) {
        int i = left;
        int j = right;
        const Order *pivot = orders[left + (right - left) / 2];
        while (i <= j) {
            while (comesBefore(*orders[i], *pivot)) {
                ++i;
            }
            while (comesBefore(*pivot, *orders[j])) {
                --j;
            }
            if (i <= j) {
                Order *temp = orders[i];
                orders[i++] = orders[j];
                orders[j--] = temp;
            }
        }

        // Рекурсивно сортуємо меншу частину, щоб обмежити глибину викликів.
        if (j - left < right - i) {
            quickSort(orders, left, j);
            left = i;
        } else {
            quickSort(orders, i, right);
            right = j;
        }
    }
}

Money revenue(const OrderNode *p) {
    if (!p) {
        return {};
    }
    Money earned = p->order.status == Status::DONE ? p->order.price : Money{};
    return earned + revenue(p->next);
}

void printReport(const OrderList &list, const Master *nextMaster) {
    if (!list.head) {
        cout << "Журнал порожній.\n";
    } else {
        // Сортуємо адреси в окремому масиві. Порядок вузлів журналу зберігається.
        Order **orders = new Order *[list.size];
        int i = 0;
        for (OrderNode *node = list.head; node; node = node->next) {
            orders[i++] = &node->order;
        }
        quickSort(orders, 0, list.size - 1);
        cout << "Замовлення за вартістю:\n";
        for (i = 0; i < list.size; ++i) {
            const Order &order = *orders[i];
            cout << "  №" << order.id << "  " << right << setw(9) << order.price
                 << " грн  " << statusName(order.status) << '\n';
        }
        cout << "Різниця між найдорожчим і найдешевшим: "
             << orders[0]->price - orders[list.size - 1]->price << " грн\n";
        delete[] orders;
    }

    cout << "Виручка за завершеними ремонтами: " << revenue(list.head) << " грн\n"
         << "Майстри, починаючи з наступного в черзі:\n";
    const Master *master = nextMaster;
    do {
        cout << "  " << left << setw(11) << master->name << right
             << "  виконано: " << master->completed << ", виручка: " << master->earnings << " грн\n";
        master = master->next;
    } while (master != nextMaster);
}

void reverseJournal(OrderList &list) {
    if (!list.head) {
        cout << "Журнал порожній.\n";
        return;
    }
    // Після обміну посилань старий next стає prev. Адреси замовлень лишаються дійсними для черги.
    for (OrderNode *node = list.head; node; node = node->prev) {
        OrderNode *next = node->next;
        node->next = node->prev;
        node->prev = next;
    }
    OrderNode *oldHead = list.head;
    list.head = list.tail;
    list.tail = oldHead;

    cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head->order.id
         << ", останнім №" << list.tail->order.id << ".\n";
}

void printMenu() {
    cout << "\n1. Додати замовлення\n"
         << "2. Журнал замовлень\n"
         << "3. Видати замовлення майстру\n"
         << "4. Завершити ремонт\n"
         << "5. Видалити замовлення\n"
         << "6. Скасувати останню дію\n"
         << "7. Звіт\n"
         << "8. Розвернути журнал\n"
         << "0. Вийти\n";
}

int main() {
    InputLine line;
    Master *nextMaster = readMasters(line);
    if (!nextMaster) {
        return 0;
    }
    OrderList list;
    RepairQueue queue;
    Action *history = nullptr;
    long long nextId = 101;

    while (cin && !cin.eof()) {
        printMenu();
        if (!readLine(line, "Ваш вибір: ")) {
            break;
        }
        int choice;
        if (!parseInt(line.text, choice)) {
            inputError("введіть номер пункту меню.");
            continue;
        }
        if (choice == 0) {
            break;
        }
        switch (choice) {
            case 1: addOrder(line, list, queue, history, nextId); break;
            case 2: printJournal(list, queue); break;
            case 3: assignOrder(queue, nextMaster); break;
            case 4: finishRepair(line, list, nextMaster); break;
            case 5: deleteOrder(line, list, queue, history); break;
            case 6: undo(list, queue, history); break;
            case 7: printReport(list, nextMaster); break;
            case 8: reverseJournal(list); break;
            default: cout << "Помилка: пункту " << choice << " немає в меню.\n";
        }
    }

    // Спочатку звільняємо вузли черги, потім замовлення, на які вони посилаються.
    while (queue.head) {
        dequeue(queue);
    }
    while (list.head) {
        removeOrder(list, list.head);
    }
    while (history) {
        delete popAction(history);
    }
    clearMasters(nextMaster);
    return 0;
}
