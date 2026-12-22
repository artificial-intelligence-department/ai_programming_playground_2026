#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;

// Ініціалізація констант
const int MAX_MASTERS = 5;
const int MASTER_NAME_LEN = 23;
const int NAME_LEN = 15;
const int PHONE_LEN = 10;
const int SERIAL_LEN = 11;
const int PROBLEM_LEN = 80;
const int LINE_SIZE = 256;
const int FIRST_ID = 101;
const int MAX_MENU = 8;
const int MAX_INT_DIGITS = 9;
const int MAX_MONEY_INT_DIGITS = 6;
const int MAX_PRICE_KOP = 10000000; // 100000.00 грн
const int MAX_MULTIPLIER = 100;
const int MIN_INCHES = 19;
const int MAX_INCHES = 100;
const int IMEI_DIGITS = 6;
const int MIN_YEAR = 2000;
const int MAX_YEAR = 2099;
const int TOKEN_SHOW_LEN = 31;

// Переліки
enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionKind { ADD, REMOVE };
enum class InputStatus { OK, INVALID, END };
enum class NumberCheck { NOT_NUMBER, TOO_BIG, OK };
enum class DateCheck { OK, BAD_FORMAT, BAD_YEAR, BAD_DATE };

// Структури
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
    char name[NAME_LEN + 1];
    char phone[PHONE_LEN + 1];
};

// яке поле заповнене, визначає поле type замовлення
union DeviceInfo {
    int imei;
    char serial[SERIAL_LEN + 1];
    int inches;
};

struct Order {
    int id;
    Client client;
    Date date;
    DeviceType type;
    DeviceInfo info;
    char problem[PROBLEM_LEN + 1];
    int priority;
    Money price;
    Status status;
    char master[MASTER_NAME_LEN + 1];
};

// Журнал: двозв'язний список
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

// Пріоритетна черга: вказівники на замовлення з журналу
struct QNode {
    Order *order;
    QNode *next;
};

// Кільцевий список майстрів
struct Master {
    char name[MASTER_NAME_LEN + 1];
    int repairs;
    Money revenue;
    Master *next;
};

// Стек дій
struct Action {
    ActionKind kind;
    Order order;
    Action *next;
};

// Стек чисел для виразу в оберненому польському записі
struct NumNode {
    Money value;
    NumNode *next;
};

// ---------- Money ----------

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

// результат використовується лише тоді, коли a не менше за b
Money operator-(const Money &a, const Money &b) {
    return fromKop(toKop(a) - toKop(b));
}

Money operator*(const Money &a, int n) {
    return fromKop(toKop(a) * n);
}

bool operator<(const Money &a, const Money &b) {
    return toKop(a) < toKop(b);
}

ostream &operator<<(ostream &os, const Money &m) {
    os << m.hrn << '.';
    if (m.kop < 10)
        os << '0';
    return os << m.kop;
}

// ---------- Order ----------

const char *typeName(DeviceType type) {
    if (type == DeviceType::PHONE)
        return "PHONE";
    if (type == DeviceType::LAPTOP)
        return "LAPTOP";
    return "TV";
}

const char *statusName(Status status) {
    if (status == Status::WAITING)
        return "WAITING";
    if (status == Status::REPAIR)
        return "REPAIR";
    return "DONE";
}

// Рядок журналу
ostream &operator<<(ostream &os, const Order &o) {
    char details[32];
    if (o.type == DeviceType::PHONE)
        snprintf(details, sizeof details, "IMEI %06d", o.info.imei);
    else if (o.type == DeviceType::LAPTOP)
        snprintf(details, sizeof details, "SN %s", o.info.serial);
    else
        snprintf(details, sizeof details, "%d inch", o.info.inches);

    char price[16];
    snprintf(price, sizeof price, "%d.%02d", o.price.hrn, o.price.kop);

    char row[200];
    snprintf(row, sizeof row, "│ %3d │ %-15s │ %-10s │ %02d.%02d.%04d │ %-6s │ %-14s │ %2d │ %-7s │ %9s │",
             o.id, o.client.name, o.client.phone, o.date.day, o.date.month, o.date.year,
             typeName(o.type), details, o.priority, statusName(o.status), price);
    return os << row;
}

// ---------- Допоміжні функції ----------

// Копіювання рядка з гарантованим завершальним нулем
void copyString(char *dst, int cap, const char *src) {
    snprintf(dst, cap, "%s", src);
}

// Кількість символів у UTF-8 рядку (setw і printf рахують байти)
int visibleLength(const char *s) {
    int n = 0;
    for (const char *p = s; *p != '\0'; p++)
        if ((*p & 0xC0) != 0x80)
            n++;
    return n;
}

void printLeft(const char *s, int width) {
    int pad = width - visibleLength(s);
    if (pad < 0)
        pad = 0;
    cout << s << setw(pad) << "";
}

void printRight(const char *s, int width) {
    int pad = width - visibleLength(s);
    if (pad < 0)
        pad = 0;
    cout << setw(pad) << "" << s;
}

// Прибирає пробіли, табуляції та \r на початку і в кінці рядка
void trim(char *s) {
    int len = (int)strlen(s);
    while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t' || s[len - 1] == '\r'))
        s[--len] = '\0';

    int start = 0;
    while (s[start] == ' ' || s[start] == '\t')
        start++;
    if (start > 0)
        memmove(s, s + start, len - start + 1);
}

// Зчитування рядка через cin.getline; надто довгий рядок відкидається
InputStatus readLine(char *buf, int size) {
    cin.getline(buf, size);
    if (cin.fail()) {
        buf[0] = '\0';
        if (cin.eof())
            return InputStatus::END;

        cin.clear();
        char ch;
        while (cin.get(ch) && ch != '\n') {}
        cout << "Помилка: рядок задовгий, не більше 255 символів." << endl;
        return InputStatus::INVALID;
    }
    trim(buf);
    return InputStatus::OK;
}

InputStatus readField(const char *prompt, char *buf) {
    cout << prompt;
    return readLine(buf, LINE_SIZE);
}

// Ціле число (необов'язковий мінус і до 9 цифр)
bool parseInt(const char *s, int &value) {
    int i = 0;
    bool negative = false;
    if (s[0] == '-') {
        negative = true;
        i = 1;
    }

    int digits = 0;
    int result = 0;
    for (; s[i] != '\0'; i++) {
        if (!isdigit((unsigned char)s[i]))
            return false;
        digits++;
        if (digits > MAX_INT_DIGITS)
            return false;
        result = result * 10 + (s[i] - '0');
    }
    if (digits == 0)
        return false;

    value = negative ? -result : result;
    return true;
}

bool parseIntInRange(const char *s, int low, int high, int &value) {
    return parseInt(s, value) && value >= low && value <= high;
}

bool allLetters(const char *s) {
    for (const char *p = s; *p != '\0'; p++)
        if (!isalpha((unsigned char)*p))
            return false;
    return true;
}

bool allDigits(const char *s) {
    for (const char *p = s; *p != '\0'; p++)
        if (!isdigit((unsigned char)*p))
            return false;
    return true;
}

bool isLeapYear(int year) {
    return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
}

int daysInMonth(int month, int year) {
    if (month == 2)
        return isLeapYear(year) ? 29 : 28;
    if (month == 4 || month == 6 || month == 9 || month == 11)
        return 30;
    return 31;
}

// Формат ДД.ММ.РРРР, реальна дата, рік 2000-2099
DateCheck parseDate(const char *s, Date &d) {
    if (strlen(s) != 10)
        return DateCheck::BAD_FORMAT;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) {
            if (s[i] != '.')
                return DateCheck::BAD_FORMAT;
        } else if (!isdigit((unsigned char)s[i])) {
            return DateCheck::BAD_FORMAT;
        }
    }

    int day = (s[0] - '0') * 10 + (s[1] - '0');
    int month = (s[3] - '0') * 10 + (s[4] - '0');
    int year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');

    if (year < MIN_YEAR || year > MAX_YEAR)
        return DateCheck::BAD_YEAR;
    if (month < 1 || month > 12 || day < 1 || day > daysInMonth(month, year))
        return DateCheck::BAD_DATE;

    d.day = day;
    d.month = month;
    d.year = year;
    return DateCheck::OK;
}

// ---------- Стек чисел та обернений польський запис ----------

void pushNum(NumNode *&top, const Money &value) {
    NumNode *node = new NumNode;
    node->value = value;
    node->next = top;
    top = node;
}

// стек має бути непорожнім
Money popNum(NumNode *&top) {
    NumNode *node = top;
    Money value = node->value;
    top = node->next;
    delete node;
    return value;
}

void freeNums(NumNode *&top) {
    while (top != nullptr)
        popNum(top);
}

// Виведення помилки, звільнення стеку
bool rpnFail(NumNode *&stack, const char *message) {
    cout << "Помилка у виразі: " << message << endl;
    freeNums(stack);
    return false;
}

// Число: цілі цифри, необов'язково крапка і 1-2 цифри копійок
NumberCheck parseMoney(const char *s, int len, Money &m) {
    int i = 0;
    while (i < len && isdigit((unsigned char)s[i]))
        i++;
    int intDigits = i;
    if (intDigits == 0)
        return NumberCheck::NOT_NUMBER;

    int fracDigits = 0;
    if (i < len) {
        if (s[i] != '.')
            return NumberCheck::NOT_NUMBER;
        i++;
        int fracStart = i;
        while (i < len && isdigit((unsigned char)s[i]))
            i++;
        fracDigits = i - fracStart;
        if (fracDigits < 1 || fracDigits > 2 || i != len)
            return NumberCheck::NOT_NUMBER;
    }

    if (intDigits > MAX_MONEY_INT_DIGITS)
        return NumberCheck::TOO_BIG;

    int hrn = 0;
    for (int k = 0; k < intDigits; k++)
        hrn = hrn * 10 + (s[k] - '0');
    int kop = 0;
    if (fracDigits >= 1)
        kop = (s[intDigits + 1] - '0') * 10;
    if (fracDigits == 2)
        kop += s[intDigits + 2] - '0';

    m.hrn = hrn;
    m.kop = kop;
    if (toKop(m) > MAX_PRICE_KOP)
        return NumberCheck::TOO_BIG;
    return NumberCheck::OK;
}

// Обчислення виразу в оберненому польському записі
bool evalRPN(const char *expr, Money &res) {
    NumNode *stack = nullptr;
    int depth = 0;
    int tokens = 0;
    const char *p = expr;

    while (true) {
        while (*p == ' ')
            p++;
        if (*p == '\0')
            break;

        const char *start = p;
        while (*p != '\0' && *p != ' ')
            p++;
        int len = (int)(p - start);
        tokens++;

        char shown[TOKEN_SHOW_LEN + 1];
        int shownLen = len < TOKEN_SHOW_LEN ? len : TOKEN_SHOW_LEN;
        memcpy(shown, start, shownLen);
        shown[shownLen] = '\0';

        char message[128];
        if (len == 1 && (*start == '+' || *start == '-' || *start == '*')) {
            if (depth < 2) {
                snprintf(message, sizeof message, "для операції «%c» бракує чисел.", *start);
                return rpnFail(stack, message);
            }

            Money right = popNum(stack);
            Money left = popNum(stack);
            depth -= 2;
            Money result;

            if (*start == '+') {
                result = left + right;
            } else if (*start == '-') {
                if (left < right)
                    return rpnFail(stack, "проміжний результат від'ємний.");
                result = left - right;
            } else {
                if (right.kop != 0 || right.hrn < 1 || right.hrn > MAX_MULTIPLIER)
                    return rpnFail(stack, "множник має бути цілим числом від 1 до 100.");
                result = left * right.hrn;
            }

            if (toKop(result) > MAX_PRICE_KOP)
                return rpnFail(stack, "сума перевищує 100000.00 грн.");
            pushNum(stack, result);
            depth++;
        } else {
            Money value;
            NumberCheck check = parseMoney(start, len, value);
            if (check == NumberCheck::NOT_NUMBER) {
                snprintf(message, sizeof message, "«%s» не є числом або операцією.", shown);
                return rpnFail(stack, message);
            }
            if (check == NumberCheck::TOO_BIG)
                return rpnFail(stack, "сума перевищує 100000.00 грн.");
            pushNum(stack, value);
            depth++;
        }
    }

    if (tokens == 0)
        return rpnFail(stack, "порожній вираз.");
    if (depth != 1) {
        char message[128];
        snprintf(message, sizeof message, "у стеку залишилось чисел: %d, а має бути одне.", depth);
        return rpnFail(stack, message);
    }

    Money result = popNum(stack);
    if (toKop(result) == 0)
        return rpnFail(stack, "вартість має бути більшою за 0.00 грн.");

    res = result;
    return true;
}

// ---------- Журнал (двозв'язний список) ----------

void initList(OrderList &list) {
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

// Додавання в кінець журналу
OrderNode *appendOrder(OrderList &list, const Order &order) {
    OrderNode *node = new OrderNode;
    node->order = order;
    node->next = nullptr;
    node->prev = list.tail;
    if (list.tail != nullptr)
        list.tail->next = node;
    else
        list.head = node;
    list.tail = node;
    list.size++;
    return node;
}

// Пошук за номером
OrderNode *findById(const OrderList &list, int id) {
    for (OrderNode *p = list.head; p != nullptr; p = p->next)
        if (p->order.id == id)
            return p;
    return nullptr;
}

// Вилучення вузла з будь-якого місця журналу
void removeNode(OrderList &list, OrderNode *node) {
    if (node->prev != nullptr)
        node->prev->next = node->next;
    else
        list.head = node->next;

    if (node->next != nullptr)
        node->next->prev = node->prev;
    else
        list.tail = node->prev;

    delete node;
    list.size--;
}

// Розворот на місці: у кожному вузлі міняються prev і next
void reverseList(OrderList &list) {
    OrderNode *cur = list.head;
    while (cur != nullptr) {
        OrderNode *following = cur->next;
        cur->next = cur->prev;
        cur->prev = following;
        cur = following;
    }
    OrderNode *oldHead = list.head;
    list.head = list.tail;
    list.tail = oldHead;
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

// Рекурсивна виручка за завершеними ремонтами
Money revenue(const OrderNode *p) {
    if (p == nullptr) {
        Money zero = {0, 0};
        return zero;
    }
    Money rest = revenue(p->next);
    if (p->order.status == Status::DONE)
        return p->order.price + rest;
    return rest;
}

// ---------- Пріоритетна черга ----------

// Вставка після всіх замовлень з таким самим або вищим пріоритетом
void enqueue(QNode *&head, Order *order) {
    QNode *node = new QNode;
    node->order = order;

    if (head == nullptr || head->order->priority < order->priority) {
        node->next = head;
        head = node;
        return;
    }

    QNode *cur = head;
    while (cur->next != nullptr && cur->next->order->priority >= order->priority)
        cur = cur->next;
    node->next = cur->next;
    cur->next = node;
}

// Повертає nullptr, якщо черга порожня
Order *dequeue(QNode *&head) {
    if (head == nullptr)
        return nullptr;
    QNode *node = head;
    Order *order = node->order;
    head = node->next;
    delete node;
    return order;
}

// Вилучення замовлення з будь-якого місця черги
bool removeFromQueue(QNode *&head, const Order *order) {
    QNode *prev = nullptr;
    for (QNode *cur = head; cur != nullptr; prev = cur, cur = cur->next) {
        if (cur->order == order) {
            if (prev == nullptr)
                head = cur->next;
            else
                prev->next = cur->next;
            delete cur;
            return true;
        }
    }
    return false;
}

int queueSize(const QNode *head) {
    int count = 0;
    for (const QNode *p = head; p != nullptr; p = p->next)
        count++;
    return count;
}

void freeQueue(QNode *&head) {
    while (head != nullptr)
        dequeue(head);
}

// ---------- Стек дій ----------

void pushAction(Action *&top, ActionKind kind, const Order &order) {
    Action *action = new Action;
    action->kind = kind;
    action->order = order;
    action->next = top;
    top = action;
}

// Знімає дію з вершини; false, якщо стек порожній
bool popAction(Action *&top, ActionKind &kind, Order &order) {
    if (top == nullptr)
        return false;
    Action *action = top;
    kind = action->kind;
    order = action->order;
    top = action->next;
    delete action;
    return true;
}

void freeActions(Action *&top) {
    ActionKind kind;
    Order order;
    while (popAction(top, kind, order)) {}
}

// ---------- Майстри (кільцевий список) ----------

Master *buildMasters(char names[][MASTER_NAME_LEN + 1], int n) {
    Master *first = nullptr;
    Master *last = nullptr;
    for (int i = 0; i < n; i++) {
        Master *m = new Master;
        copyString(m->name, sizeof m->name, names[i]);
        m->repairs = 0;
        m->revenue.hrn = 0;
        m->revenue.kop = 0;
        m->next = nullptr;

        if (first == nullptr)
            first = m;
        else
            last->next = m;
        last = m;
    }
    last->next = first;
    return first;
}

Master *findMaster(Master *start, const char *name) {
    Master *m = start;
    do {
        if (strcmp(m->name, name) == 0)
            return m;
        m = m->next;
    } while (m != start);
    return nullptr;
}

// Звільнення кільця: розмикаємо зв'язок першого вузла, далі йдемо по кільцю
void freeMasters(Master *&ring) {
    if (ring == nullptr)
        return;
    Master *cur = ring->next;
    ring->next = nullptr;
    while (cur != nullptr) {
        Master *tmp = cur;
        cur = cur->next;
        delete tmp;
    }
    ring = nullptr;
}

// Зчитування кількості та імен майстрів; false - дані некоректні
bool readMasters(Master *&ring) {
    char line[LINE_SIZE];
    InputStatus status = readField("Кількість майстрів (від 1 до 5): ", line);
    if (status == InputStatus::END) {
        cout << endl << "Помилка: ввід завершено до введення майстрів." << endl;
        return false;
    }
    if (status == InputStatus::INVALID)
        return false;

    int n = 0;
    if (!parseIntInRange(line, 1, MAX_MASTERS, n)) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5." << endl;
        return false;
    }

    status = readField("Імена майстрів через пробіл: ", line);
    if (status == InputStatus::END) {
        cout << endl << "Помилка: ввід завершено до введення майстрів." << endl;
        return false;
    }
    if (status == InputStatus::INVALID)
        return false;

    char names[MAX_MASTERS][MASTER_NAME_LEN + 1];
    int found = 0;
    bool ok = true;
    const char *p = line;
    while (ok) {
        while (*p == ' ')
            p++;
        if (*p == '\0')
            break;

        const char *start = p;
        while (*p != '\0' && *p != ' ')
            p++;
        int len = (int)(p - start);

        if (found >= n || len > MASTER_NAME_LEN) {
            ok = false;
            break;
        }
        for (int k = 0; k < len; k++)
            if (!isalpha((unsigned char)start[k]))
                ok = false;
        if (!ok)
            break;

        memcpy(names[found], start, len);
        names[found][len] = '\0';
        found++;
    }

    if (!ok || found != n) {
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

    ring = buildMasters(names, n);
    return true;
}

// ---------- Введення полів замовлення ----------

InputStatus readClientName(Client &client) {
    char line[LINE_SIZE];
    InputStatus status = readField("Ім'я клієнта: ", line);
    if (status != InputStatus::OK)
        return status;

    int len = (int)strlen(line);
    if (len < 1 || len > NAME_LEN || !allLetters(line)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
        return InputStatus::INVALID;
    }
    copyString(client.name, sizeof client.name, line);
    return InputStatus::OK;
}

InputStatus readPhone(Client &client) {
    char line[LINE_SIZE];
    InputStatus status = readField("Телефон (10 цифр): ", line);
    if (status != InputStatus::OK)
        return status;

    if ((int)strlen(line) != PHONE_LEN || !allDigits(line) || line[0] != '0') {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
        return InputStatus::INVALID;
    }
    copyString(client.phone, sizeof client.phone, line);
    return InputStatus::OK;
}

InputStatus readDate(Date &date) {
    char line[LINE_SIZE];
    InputStatus status = readField("Дата прийому (ДД.ММ.РРРР): ", line);
    if (status != InputStatus::OK)
        return status;

    DateCheck check = parseDate(line, date);
    if (check == DateCheck::BAD_FORMAT) {
        cout << "Помилка: дата має бути у форматі ДД.ММ.РРРР." << endl;
        return InputStatus::INVALID;
    }
    if (check == DateCheck::BAD_YEAR) {
        cout << "Помилка: рік має бути від 2000 до 2099." << endl;
        return InputStatus::INVALID;
    }
    if (check == DateCheck::BAD_DATE) {
        cout << "Помилка: некоректна дата." << endl;
        return InputStatus::INVALID;
    }
    return InputStatus::OK;
}

InputStatus readDeviceType(DeviceType &type) {
    char line[LINE_SIZE];
    InputStatus status = readField("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ", line);
    if (status != InputStatus::OK)
        return status;

    int value = 0;
    if (!parseIntInRange(line, 1, 3, value)) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3." << endl;
        return InputStatus::INVALID;
    }
    type = (DeviceType)value;
    return InputStatus::OK;
}

// Запитує лише ті дані, що відповідають типу, і пише у відповідне поле union
InputStatus readDeviceInfo(DeviceType type, DeviceInfo &info) {
    char line[LINE_SIZE];

    if (type == DeviceType::PHONE) {
        InputStatus status = readField("Останні 6 цифр IMEI: ", line);
        if (status != InputStatus::OK)
            return status;
        if ((int)strlen(line) != IMEI_DIGITS || !allDigits(line)) {
            cout << "Помилка: потрібно рівно 6 цифр." << endl;
            return InputStatus::INVALID;
        }
        info.imei = 0;
        for (int i = 0; i < IMEI_DIGITS; i++)
            info.imei = info.imei * 10 + (line[i] - '0');
    } else if (type == DeviceType::LAPTOP) {
        InputStatus status = readField("Серійний номер (до 11 символів): ", line);
        if (status != InputStatus::OK)
            return status;

        int len = (int)strlen(line);
        bool ok = len >= 1 && len <= SERIAL_LEN;
        for (int i = 0; ok && i < len; i++)
            if (!isdigit((unsigned char)line[i]) && !(line[i] >= 'A' && line[i] <= 'Z'))
                ok = false;
        if (!ok) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр." << endl;
            return InputStatus::INVALID;
        }
        copyString(info.serial, sizeof info.serial, line);
    } else {
        InputStatus status = readField("Діагональ (від 19 до 100 дюймів): ", line);
        if (status != InputStatus::OK)
            return status;

        int inches = 0;
        if (!parseIntInRange(line, MIN_INCHES, MAX_INCHES, inches)) {
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100." << endl;
            return InputStatus::INVALID;
        }
        info.inches = inches;
    }
    return InputStatus::OK;
}

InputStatus readProblem(char *problem) {
    char line[LINE_SIZE];
    InputStatus status = readField("Опис несправності: ", line);
    if (status != InputStatus::OK)
        return status;

    int len = (int)strlen(line);
    if (len < 1 || len > PROBLEM_LEN) {
        cout << "Помилка: опис має містити від 1 до 80 байтів." << endl;
        return InputStatus::INVALID;
    }
    copyString(problem, PROBLEM_LEN + 1, line);
    return InputStatus::OK;
}

InputStatus readPriority(int &priority) {
    char line[LINE_SIZE];
    InputStatus status = readField("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ", line);
    if (status != InputStatus::OK)
        return status;

    if (!parseIntInRange(line, 1, 3, priority)) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl;
        return InputStatus::INVALID;
    }
    return InputStatus::OK;
}

InputStatus readPrice(Money &price) {
    char line[LINE_SIZE];
    InputStatus status = readField("Вартість (обернений польський запис): ", line);
    if (status != InputStatus::OK)
        return status;

    // повідомлення про помилку виводить evalRPN
    if (!evalRPN(line, price))
        return InputStatus::INVALID;
    return InputStatus::OK;
}

// Номер замовлення для пунктів 4 і 5
InputStatus readOrderId(int &id) {
    char line[LINE_SIZE];
    InputStatus status = readField("Номер замовлення: ", line);
    if (status != InputStatus::OK)
        return status;

    if (!parseInt(line, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return InputStatus::INVALID;
    }
    return InputStatus::OK;
}

// Меню
InputStatus readMenuChoice(int &choice) {
    while (true) {
        char line[LINE_SIZE];
        InputStatus status = readField("Ваш вибір: ", line);
        if (status == InputStatus::END)
            return status;
        if (status == InputStatus::INVALID)
            continue;

        if (!parseInt(line, choice)) {
            cout << "Помилка: введіть номер пункту меню." << endl;
            continue;
        }
        if (choice < 0 || choice > MAX_MENU) {
            cout << "Помилка: пункту " << choice << " немає в меню." << endl;
            continue;
        }
        return InputStatus::OK;
    }
}

void printMenu() {
    cout << endl << "========================== Меню ==========================" << endl;
    cout << "1. Додати замовлення" << endl;
    cout << "2. Журнал замовлень" << endl;
    cout << "3. Видати замовлення майстру" << endl;
    cout << "4. Завершити ремонт" << endl;
    cout << "5. Видалити замовлення" << endl;
    cout << "6. Скасувати останню дію" << endl;
    cout << "7. Звіт" << endl;
    cout << "8. Розвернути журнал" << endl;
    cout << "0. Вийти" << endl;
}

// ---------- Пункти меню ----------

// 1. Додати замовлення
void addOrder(OrderList &journal, QNode *&queue, Action *&history, int &nextId) {
    Order o;
    memset(&o, 0, sizeof o);

    if (readClientName(o.client) != InputStatus::OK)
        return;
    if (readPhone(o.client) != InputStatus::OK)
        return;
    if (readDate(o.date) != InputStatus::OK)
        return;
    if (readDeviceType(o.type) != InputStatus::OK)
        return;
    if (readDeviceInfo(o.type, o.info) != InputStatus::OK)
        return;
    if (readProblem(o.problem) != InputStatus::OK)
        return;
    if (readPriority(o.priority) != InputStatus::OK)
        return;
    if (readPrice(o.price) != InputStatus::OK)
        return;

    // номер видається лише для коректного замовлення
    o.id = nextId++;
    o.status = Status::WAITING;
    o.master[0] = '\0';

    OrderNode *node = appendOrder(journal, o);
    enqueue(queue, &node->order);
    pushAction(history, ActionKind::ADD, node->order);

    cout << "Замовлення №" << o.id << " додано: вартість " << o.price
         << " грн, у черзі на ремонт: " << queueSize(queue) << "." << endl;
}

void printBorder() {
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+" << endl;
}

void printHeader() {
    cout << "│ ";
    printRight("№", 3);
    cout << " │ ";
    printLeft("Клієнт", 15);
    cout << " │ ";
    printLeft("Телефон", 10);
    cout << " │ ";
    printLeft("Дата", 10);
    cout << " │ ";
    printLeft("Тип", 6);
    cout << " │ ";
    printLeft("Деталі", 14);
    cout << " │ ";
    printLeft("Пр", 2);
    cout << " │ ";
    printLeft("Статус", 7);
    cout << " │ ";
    printRight("Вартість", 9);
    cout << " │" << endl;
}

// 2. Журнал замовлень
void showJournal(const OrderList &journal, const QNode *queue) {
    if (journal.head == nullptr) {
        cout << "Журнал порожній." << endl;
        return;
    }

    printBorder();
    printHeader();
    printBorder();
    for (const OrderNode *p = journal.head; p != nullptr; p = p->next)
        cout << p->order << endl;
    printBorder();
    cout << "Усього замовлень: " << journal.size << ", у черзі на ремонт: " << queueSize(queue) << endl;
}

// 3. Видати замовлення майстру
void issueOrder(QNode *&queue, Master *&nextMaster) {
    Order *o = dequeue(queue);
    if (o == nullptr) {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }

    // замовлення отримує наступний майстер у кільці
    Master *m = nextMaster;
    nextMaster = nextMaster->next;

    o->status = Status::REPAIR;
    copyString(o->master, sizeof o->master, m->name);

    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority << ") передано майстру "
         << m->name << "." << endl;
    cout << "Несправність: " << o->problem << endl;
    cout << "У черзі залишилось: " << queueSize(queue) << endl;
}

// 4. Завершити ремонт
void finishRepair(OrderList &journal, Master *nextMaster) {
    int id = 0;
    if (readOrderId(id) != InputStatus::OK)
        return;

    OrderNode *node = findById(journal, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (node->order.status == Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру." << endl;
        return;
    }
    if (node->order.status == Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено." << endl;
        return;
    }

    Master *m = findMaster(nextMaster, node->order.master);
    node->order.status = Status::DONE;
    m->repairs++;
    m->revenue = m->revenue + node->order.price;

    cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name
         << ": виконано " << m->repairs << ", виручка " << m->revenue << " грн." << endl;
}

// 5. Видалити замовлення
void deleteOrder(OrderList &journal, QNode *&queue, Action *&history) {
    int id = 0;
    if (readOrderId(id) != InputStatus::OK)
        return;

    OrderNode *node = findById(journal, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (node->order.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }

    pushAction(history, ActionKind::REMOVE, node->order);
    removeFromQueue(queue, &node->order);
    removeNode(journal, node);

    cout << "Замовлення №" << id << " видалено. У журналі: " << journal.size
         << ", у черзі: " << queueSize(queue) << "." << endl;
}

// 6. Скасувати останню дію
void undoAction(OrderList &journal, QNode *&queue, Action *&history) {
    ActionKind kind;
    Order order;
    if (!popAction(history, kind, order)) {
        cout << "Немає дій для скасування." << endl;
        return;
    }

    if (kind == ActionKind::ADD) {
        OrderNode *node = findById(journal, order.id);
        if (node == nullptr) {
            cout << "Замовлення №" << order.id << " не знайдено в журналі." << endl;
        } else if (node->order.status != Status::WAITING) {
            cout << "Додавання замовлення №" << order.id
                 << " скасувати неможливо: його вже передано майстру." << endl;
        } else {
            removeFromQueue(queue, &node->order);
            removeNode(journal, node);
            cout << "Скасовано додавання замовлення №" << order.id
                 << ": його вилучено з журналу і з черги." << endl;
        }
    } else {
        OrderNode *node = appendOrder(journal, order);
        enqueue(queue, &node->order);
        cout << "Скасовано видалення замовлення №" << order.id
             << ": його повернуто в кінець журналу і в чергу." << endl;
    }
}

// Замовлення a йде раніше за b: вища вартість, за рівної - менший номер
bool comesBefore(const Order *a, const Order *b) {
    if (b->price < a->price)
        return true;
    if (a->price < b->price)
        return false;
    return a->id < b->id;
}

// Сортування вставками масиву вказівників
void sortOrders(Order **orders, int n) {
    for (int i = 1; i < n; i++) {
        Order *current = orders[i];
        int j = i - 1;
        while (j >= 0 && comesBefore(current, orders[j])) {
            orders[j + 1] = orders[j];
            j--;
        }
        orders[j + 1] = current;
    }
}

// 7. Звіт
void showReport(const OrderList &journal, const Master *nextMaster) {
    if (journal.size == 0) {
        cout << "Журнал порожній." << endl;
        return;
    }

    Order **orders = new Order *[journal.size];
    int i = 0;
    for (OrderNode *p = journal.head; p != nullptr; p = p->next)
        orders[i++] = &p->order;
    sortOrders(orders, journal.size);

    cout << "Замовлення за вартістю:" << endl;
    for (int k = 0; k < journal.size; k++) {
        char price[16];
        snprintf(price, sizeof price, "%d.%02d", orders[k]->price.hrn, orders[k]->price.kop);
        char line[96];
        snprintf(line, sizeof line, "  №%-4d%10s грн  %s", orders[k]->id, price, statusName(orders[k]->status));
        cout << line << endl;
    }

    Money difference = orders[0]->price - orders[journal.size - 1]->price;
    cout << "Різниця між найдорожчим і найдешевшим: " << difference << " грн" << endl;

    delete[] orders;
    orders = nullptr;

    cout << "Виручка за завершеними ремонтами: " << revenue(journal.head) << " грн" << endl;

    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    const Master *m = nextMaster;
    do {
        cout << "  " << left << setw(12) << m->name << right << " виконано: " << m->repairs
             << ", виручка: " << m->revenue << " грн" << endl;
        m = m->next;
    } while (m != nextMaster);
}

// 8. Розвернути журнал
void reverseJournal(OrderList &journal) {
    if (journal.head == nullptr) {
        cout << "Журнал порожній." << endl;
        return;
    }

    reverseList(journal);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << journal.head->order.id
         << ", останнім №" << journal.tail->order.id << "." << endl;
}

int main() {
    cout << endl << "============ Сервісний центр: черга ремонтів ============" << endl;

    Master *nextMaster = nullptr;
    if (!readMasters(nextMaster))
        return 1;

    OrderList journal;
    initList(journal);
    QNode *queue = nullptr;
    Action *history = nullptr;
    int nextId = FIRST_ID;

    int choice = 0;
    do {
        printMenu();

        if (readMenuChoice(choice) == InputStatus::END) {
            cout << endl << "Ввід завершено. Вихід з програми." << endl;
            choice = 0;
        } else {
            cout << endl;
            switch (choice) {
                case 1:
                    addOrder(journal, queue, history, nextId);
                    break;
                case 2:
                    showJournal(journal, queue);
                    break;
                case 3:
                    issueOrder(queue, nextMaster);
                    break;
                case 4:
                    finishRepair(journal, nextMaster);
                    break;
                case 5:
                    deleteOrder(journal, queue, history);
                    break;
                case 6:
                    undoAction(journal, queue, history);
                    break;
                case 7:
                    showReport(journal, nextMaster);
                    break;
                case 8:
                    reverseJournal(journal);
                    break;
                default:
                    break;
            }
        }
    } while (choice != 0);

    freeList(journal);
    freeQueue(queue);
    freeActions(history);
    freeMasters(nextMaster);
    return 0;
}