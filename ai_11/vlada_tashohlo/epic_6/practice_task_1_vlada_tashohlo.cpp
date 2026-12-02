
#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

// ============================================================
// ПЕРЕЛІЧУВАНІ ТИПИ
// ============================================================

enum class DeviceType {
    PHONE = 1,
    LAPTOP,
    TV
};

enum class Status {
    WAITING,
    REPAIR,
    DONE
};

enum class ActionType {
    ADD,
    REMOVE
};

// ============================================================
// ГРОШІ
// ============================================================

struct Money {
    int hrn;
    int kop;
};



// ============================================================
// СТРУКТУРИ ДАНИХ
// ============================================================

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

struct Master {
    char name[24];
    int completed;
    Money revenue;
    Master* next;
};

struct Action {
    ActionType type;
    Order saved;
    Action* next;
};

struct NumNode {
    int cents;
    NumNode* next;
};

// ============================================================
// КОНСТАНТИ
// ============================================================

const int MAX_PRICE = 10000000;
const int MAX_MASTERS = 5;

// ПРОТОТИПИ: оголошення дають змогу викликати функції до їхніх реалізацій.
void readLine(const char* prompt, char* buffer, int size);
bool parseInt(const char* s, int& value);
bool readInt(const char* prompt, int& value);
bool isLetters(const char* s);
bool isDigits(const char* s);
bool isSerialValid(const char* s);
bool leapYear(int y);
bool validDate(const char* s, Date& d);
void printDeviceInfo(const Order& o, char* result, int size);
ostream& operator<<(ostream& os, const Order& o);
void initList(OrderList& list);
OrderNode* findById(const OrderList& list, int id);
OrderNode* appendOrder(OrderList& list, const Order& order);
void removeNode(OrderList& list, OrderNode* node);
void reverseList(OrderList& list);
void printJournal(const OrderList& list, int queueSize);
void initQueue(QNode*& queue);
int queueSize(QNode* queue);
bool queueContains(QNode* queue, int id);
void enqueue(QNode*& queue, Order* order);
Order* dequeue(QNode*& queue);
void removeFromQueue(QNode*& queue, int id);
Master* createMasters(char names[][24], int n);
Master* nextMaster(Master*& current);
void pushAction(Action*& top, ActionType type, const Order& order);
Action* popAction(Action*& top);
void pushNum(NumNode*& top, int cents);
bool popNum(NumNode*& top, int& value);
void clearNumStack(NumNode*& top);
bool parsePriceToken(const char* token, int& cents);
bool evalRPN(const char* expr, Money& res);
bool inputOrder(Order& o, int id);
void addOrder(OrderList& list, QNode*& queue, Action*& actions, int& nextId);
void showJournal(const OrderList& list, QNode* queue);
void giveOrder(QNode*& queue, Master*& currentMaster);
void finishOrder(OrderList& list, Master* masters);
void deleteOrder(OrderList& list, QNode*& queue, Action*& actions);
void undoAction(OrderList& list, QNode*& queue, Action*& actions);
void reverseJournal(OrderList& list);
Money revenue(const OrderNode* p);
bool comesBefore(Order* a, Order* b);
void sortOrders(Order** arr, int n);
void report(const OrderList& list, Master* masters, Master* next);
void clearJournal(OrderList& list);
void clearQueue(QNode*& queue);
void clearActions(Action*& actions);
void clearMasters(Master*& masters);
const char* deviceName(DeviceType type);
const char* statusName(Status status);
void printDeviceInfo(const Order& o, char* result, int size);
void printMenu();

Money makeMoney(int cents);
int toCents(const Money& m);
Money operator+(const Money& a, const Money& b);
Money operator-(const Money& a, const Money& b);
Money operator*(const Money& a, int k);
bool operator<(const Money& a, const Money& b);
ostream& operator<<(ostream& os, const Money& m);

// ГОЛОВНА ФУНКЦІЯ: зчитує майстрів і обробляє команди меню.
    // Перевіряє список майстрів, запускає меню та звільняє всю пам’ять перед виходом.
int main() {
    int n;

    if (!readInt("Кількість майстрів (від 1 до 5): ", n) ||
        n < 1 || n > MAX_MASTERS) {
        cout << "Помилка: кількість майстрів має бути від 1 до 5.\n";
        return 0;
    }

    char names[MAX_MASTERS][24] = {};

    char line[256];
    readLine("Імена майстрів через пробіл: ", line, sizeof(line));

    int count = 0;
    char* token = strtok(line, " ");

    while (token) {
        if (count >= n) {
            cout << "Помилка: кількість імен має дорівнювати "
                 << n << ".\n";
            return 0;
        }

        if (strlen(token) < 1 || strlen(token) > 23 ||
            !isLetters(token)) {
            cout << "Помилка: імена мають містити латинські літери "
                 "довжиною до 23 символів.\n";
            return 0;
        }

        for (int i = 0; i < count; i++) {
            if (strcmp(names[i], token) == 0) {
                cout << "Помилка: імена майстрів не повинні повторюватися.\n";
                return 0;
            }
        }

        strcpy(names[count], token);
        count++;
        token = strtok(nullptr, " ");
    }

    if (count != n) {
        cout << "Помилка: кількість імен має дорівнювати "
             << n << ".\n";
        return 0;
    }

    OrderList journal;
    initList(journal);

    QNode* queue = nullptr;
    Action* actions = nullptr;

    Master* masters = createMasters(names, n);
    Master* currentMaster = masters;

    int nextId = 101;

    while (true) {
        printMenu();

        int choice;

        if (!readInt("Ваш вибір: ", choice)) {
            cout << "Помилка: введіть номер пункту меню.\n";
            continue;
        }

        if (choice < 0 || choice > 8) {
            cout << "Помилка: пункту " << choice
                 << " немає в меню.\n";
            continue;
        }

        if (choice == 0)
            break;

        switch (choice) {
            case 1:
                addOrder(journal, queue, actions, nextId);
                break;

            case 2:
                showJournal(journal, queue);
                break;

            case 3:
                giveOrder(queue, currentMaster);
                break;

            case 4:
                finishOrder(journal, masters);
                break;

            case 5:
                deleteOrder(journal, queue, actions);
                break;

            case 6:
                undoAction(journal, queue, actions);
                break;

            case 7:
                report(journal, masters, currentMaster);
                break;

            case 8:
                reverseJournal(journal);
                break;
        }
    }

    clearJournal(journal);
    clearQueue(queue);
    clearActions(actions);
    clearMasters(masters);

    cout << "Пам'ять звільнено. Роботу завершено.\n";

    return 0;
}

// ============================================================
// ОПЕРАЦІЇ З ГРОШИМА
// ============================================================

// Перетворює суму в копійках на гривні та копійки.
Money makeMoney(int cents) {
    Money m;
    m.hrn = cents / 100;
    m.kop = cents % 100;
    return m;
}

// Переводить суму в одне ціле число копійок для точних обчислень.
int toCents(const Money& m) {
    return m.hrn * 100 + m.kop;
}

// Додає дві суми без арифметики з дробовими числами.
Money operator+(const Money& a, const Money& b) {
    return makeMoney(toCents(a) + toCents(b));
}

// Віднімає одну суму від іншої.
Money operator-(const Money& a, const Money& b) {
    return makeMoney(toCents(a) - toCents(b));
}

// Множить суму на ціле число.
Money operator*(const Money& a, int k) {
    return makeMoney(toCents(a) * k);
}

// Порівнює суми за кількістю копійок.
bool operator<(const Money& a, const Money& b) {
    return toCents(a) < toCents(b);
}

// Виводить суму з двома цифрами після крапки.
ostream& operator<<(ostream& os, const Money& m) {
    os << m.hrn << '.'
       << setw(2) << setfill('0') << m.kop
       << setfill(' ');
    return os;
}

// ============================================================
// ВВЕДЕННЯ ТА ПЕРЕВІРКА ДАНИХ
// ============================================================

// Показує запрошення та читає рядок, очищаючи помилкове або задовге введення.
void readLine(const char* prompt, char* buffer, int size) {
    cout << prompt;
    cin.getline(buffer, size);

    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        buffer[0] = '\0';
    }
}

// Перевіряє, що весь рядок є цілим числом, і записує його значення.
bool parseInt(const char* s, int& value) {
    if (s[0] == '\0')
        return false;

    int i = 0;

    if (s[i] == '-' || s[i] == '+')
        i++;

    if (s[i] == '\0')
        return false;

    for (; s[i]; i++) {
        if (!isdigit((unsigned char)s[i]))
            return false;
    }

    if (sscanf(s, "%d", &value) != 1)
        return false;

    return true;
}

// Зчитує рядок і повертає успіх лише для коректного цілого числа.
bool readInt(const char* prompt, int& value) {
    char buf[128];
    readLine(prompt, buf, sizeof(buf));
    return parseInt(buf, value);
}

// ============================================================
// ПЕРЕВІРКА ТЕКСТОВИХ ПОЛІВ
// ============================================================

// Переконується, що рядок непорожній і містить лише латинські літери.
bool isLetters(const char* s) {
    if (!s[0])
        return false;

    for (int i = 0; s[i]; i++) {
        if (!isalpha((unsigned char)s[i]))
            return false;
    }

    return true;
}

// Переконується, що рядок непорожній і складається лише з цифр.
bool isDigits(const char* s) {
    if (!s[0])
        return false;

    for (int i = 0; s[i]; i++) {
        if (!isdigit((unsigned char)s[i]))
            return false;
    }

    return true;
}

// Перевіряє довжину серійного номера та дозволені великі літери й цифри.
bool isSerialValid(const char* s) {
    int len = strlen(s);

    if (len < 1 || len > 11)
        return false;

    for (int i = 0; s[i]; i++) {
        if (!isdigit((unsigned char)s[i]) &&
            !(s[i] >= 'A' && s[i] <= 'Z'))
            return false;
    }

    return true;
}

// Визначає високосний рік за правилами григоріанського календаря.
bool leapYear(int y) {
    return (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0));
}

// ============================================================
// ПЕРЕВІРКА ДАТИ ТА ПОЛІВ ПРИСТРОЮ
// ============================================================

// Перевіряє формат ДД.ММ.РРРР і допустимість самої календарної дати.
bool validDate(const char* s, Date& d) {
    if (strlen(s) != 10 ||
        s[2] != '.' ||
        s[5] != '.')
        return false;

    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5)
            continue;

        if (!isdigit((unsigned char)s[i]))
            return false;
    }

    char dd[3] = {s[0], s[1], '\0'};
    char mm[3] = {s[3], s[4], '\0'};
    char yy[5] = {s[6], s[7], s[8], s[9], '\0'};

    d.day = atoi(dd);
    d.month = atoi(mm);
    d.year = atoi(yy);

    if (d.year < 2000 || d.year > 2099)
        return false;

    if (d.month < 1 || d.month > 12)
        return false;

    int daysInMonth[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (leapYear(d.year))
        daysInMonth[1] = 29;

    if (d.day < 1 || d.day > daysInMonth[d.month - 1])
        return false;

    return true;
}

// Повертає текстову назву типу пристрою.
const char* deviceName(DeviceType type) {
    switch (type) {
        case DeviceType::PHONE: return "PHONE";
        case DeviceType::LAPTOP: return "LAPTOP";
        case DeviceType::TV: return "TV";
    }

    return "UNKNOWN";
}

// Повертає текстову назву стану замовлення.
const char* statusName(Status status) {
    switch (status) {
        case Status::WAITING: return "WAITING";
        case Status::REPAIR: return "REPAIR";
        case Status::DONE: return "DONE";
    }

    return "UNKNOWN";
}

// Формує короткий опис пристрою залежно від його типу.
void printDeviceInfo(const Order& o, char* result, int size) {
    if (o.type == DeviceType::PHONE) {
        snprintf(result, size, "IMEI %06d", o.info.imei);
    }
    else if (o.type == DeviceType::LAPTOP) {
        snprintf(result, size, "SN %s", o.info.serial);
    }
    else {
        snprintf(result, size, "%d inch", o.info.inches);
    }
}

// ============================================================
// ВИВЕДЕННЯ ЗАМОВЛЕННЯ
// ============================================================

// Форматує один рядок журналу з основними даними замовлення.
ostream& operator<<(ostream& os, const Order& o) {
    char details[40];
    char price[20];

    printDeviceInfo(o, details, sizeof(details));
    snprintf(price, sizeof(price), "%d.%02d",
             o.price.hrn, o.price.kop);

    os << "| "
       << setw(3) << o.id << " | "
       << left << setw(15) << o.client.name << " | "
       << setw(10) << o.client.phone << " | ";

    os << right
       << setw(2) << o.date.day << '.'
       << setw(2) << setfill('0') << o.date.month
       << '.' << o.date.year
       << setfill(' ') << " | ";

    os << left
       << setw(6) << deviceName(o.type) << " | "
       << setw(14) << details << " | "
       << right << setw(2) << o.priority << " | "
       << left << setw(7) << statusName(o.status) << " | "
       << right << setw(9) << price << " |";

    return os;
}

// ============================================================
// ДВОЗВ’ЯЗНИЙ СПИСОК ЗАМОВЛЕНЬ
// ============================================================

// Створює порожній двозв’язний список замовлень.
void initList(OrderList& list) {
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

// Послідовно шукає вузол замовлення з потрібним номером.
OrderNode* findById(const OrderList& list, int id) {
    OrderNode* p = list.head;

    while (p) {
        if (p->data.id == id)
            return p;

        p = p->next;
    }

    return nullptr;
}

// Створює вузол і додає замовлення в кінець журналу.
OrderNode* appendOrder(OrderList& list, const Order& order) {
    OrderNode* node = new OrderNode;

    node->data = order;
    node->next = nullptr;
    node->prev = list.tail;

    if (list.tail)
        list.tail->next = node;
    else
        list.head = node;

    list.tail = node;
    list.size++;

    return node;
}

// Від’єднує вузол від списку, оновлює межі й видаляє його з пам’яті.
void removeNode(OrderList& list, OrderNode* node) {
    if (!node)
        return;

    if (node->prev)
        node->prev->next = node->next;
    else
        list.head = node->next;

    if (node->next)
        node->next->prev = node->prev;
    else
        list.tail = node->prev;

    delete node;
    list.size--;
}

// Розвертає напрямок посилань у кожному вузлі та міняє голову з хвостом.
void reverseList(OrderList& list) {
    OrderNode* p = list.head;

    while (p) {
        OrderNode* temp = p->next;
        p->next = p->prev;
        p->prev = temp;
        p = temp;
    }

    OrderNode* temp = list.head;
    list.head = list.tail;
    list.tail = temp;
}

// Виводить таблицю замовлень і поточні розміри журналу та черги.
void printJournal(const OrderList& list, int queueSize) {
    if (!list.head) {
        cout << "Журнал порожній.\n";
        return;
    }

    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  | Вартість  |\n";
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";

    OrderNode* p = list.head;

    while (p) {
        cout << p->data << '\n';
        p = p->next;
    }

    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";

    cout << "Усього замовлень: " << list.size
         << ", у черзі на ремонт: " << queueSize << '\n';
}

// ============================================================
// ЧЕРГА ЗАМОВЛЕНЬ ЗА ПРІОРИТЕТОМ
// ============================================================

// Ініціалізує порожню чергу ремонту.
void initQueue(QNode*& queue) {
    queue = nullptr;
}

// Підраховує кількість вузлів у черзі.
int queueSize(QNode* queue) {
    int count = 0;

    while (queue) {
        count++;
        queue = queue->next;
    }

    return count;
}

// Перевіряє, чи є замовлення з таким номером у черзі.
bool queueContains(QNode* queue, int id) {
    while (queue) {
        if (queue->order->id == id)
            return true;

        queue = queue->next;
    }

    return false;
}

// Вставляє замовлення за спаданням пріоритету, зберігаючи порядок рівних.
void enqueue(QNode*& queue, Order* order) {
    QNode* node = new QNode;
    node->order = order;
    node->next = nullptr;

    if (!queue || order->priority > queue->order->priority) {
        node->next = queue;
        queue = node;
        return;
    }

    QNode* p = queue;

    // Замовлення з однаковим пріоритетом додається після вже наявних із таким пріоритетом.
    while (p->next &&
           p->next->order->priority >= order->priority) {
        p = p->next;
    }

    node->next = p->next;
    p->next = node;
}

// Забирає перше за пріоритетом замовлення та повертає його адресу.
Order* dequeue(QNode*& queue) {
    if (!queue)
        return nullptr;

    QNode* node = queue;
    Order* order = node->order;

    queue = queue->next;

    delete node;
    return order;
}

// Видаляє з черги замовлення з указаним номером.
void removeFromQueue(QNode*& queue, int id) {
    QNode* p = queue;
    QNode* prev = nullptr;

    while (p) {
        if (p->order->id == id) {
            if (prev)
                prev->next = p->next;
            else
                queue = p->next;

            delete p;
            return;
        }

        prev = p;
        p = p->next;
    }
}

// ============================================================
// КІЛЬЦЕВИЙ СПИСОК МАЙСТРІВ
// ============================================================

// Створює кільцевий список майстрів для почергового призначення робіт.
Master* createMasters(char names[][24], int n) {
    Master* first = nullptr;
    Master* last = nullptr;

    for (int i = 0; i < n; i++) {
        Master* m = new Master;

        strcpy(m->name, names[i]);
        m->completed = 0;
        m->revenue = makeMoney(0);
        m->next = nullptr;

        if (!first)
            first = m;
        else
            last->next = m;

        last = m;
    }

    last->next = first;
    return first;
}

// Повертає поточного майстра й пересуває вказівник до наступного.
Master* nextMaster(Master*& current) {
    Master* result = current;
    current = current->next;
    return result;
}

// ============================================================
// СТЕК ДІЙ ДЛЯ СКАСУВАННЯ
// ============================================================

// Додає опис виконаної дії на вершину стека скасування.
void pushAction(Action*& top, ActionType type, const Order& order) {
    Action* a = new Action;

    a->type = type;
    a->saved = order;
    a->next = top;

    top = a;
}

// Знімає останню дію зі стека та передає її виклику.
Action* popAction(Action*& top) {
    if (!top)
        return nullptr;

    Action* a = top;
    top = top->next;
    a->next = nullptr;

    return a;
}

// ============================================================
// СТЕК ДЛЯ ОБЕРНЕНОГО ПОЛЬСЬКОГО ЗАПИСУ
// ============================================================

// Додає суму в копійках на вершину стека обчислення виразу.
void pushNum(NumNode*& top, int cents) {
    NumNode* n = new NumNode;
    n->cents = cents;
    n->next = top;
    top = n;
}

// Знімає число зі стека; повертає хибне значення, якщо стек порожній.
bool popNum(NumNode*& top, int& value) {
    if (!top)
        return false;

    NumNode* n = top;
    value = n->cents;
    top = top->next;

    delete n;
    return true;
}

// Видаляє всі вузли стека чисел після завершення або помилки виразу.
void clearNumStack(NumNode*& top) {
    while (top) {
        NumNode* n = top;
        top = top->next;
        delete n;
    }
}

// Перевіряє числовий токен ціни та перетворює його на копійки.
bool parsePriceToken(const char* token, int& cents) {
    if (!token[0])
        return false;

    int dot = -1;
    int digitsBefore = 0;
    int digitsAfter = 0;

    for (int i = 0; token[i]; i++) {
        if (token[i] == '.') {
            if (dot != -1)
                return false;

            dot = i;
        }
        else if (!isdigit((unsigned char)token[i])) {
            return false;
        }
        else {
            if (dot == -1)
                digitsBefore++;
            else
                digitsAfter++;
        }
    }

    if (digitsBefore < 1 || digitsBefore > 6)
        return false;

    if (dot != -1 && (digitsAfter < 1 || digitsAfter > 2))
        return false;

    int hrn = 0;
    int kop = 0;

    char whole[8] = {};
    char fractional[3] = {};

    if (dot == -1) {
        strcpy(whole, token);
    }
    else {
        strncpy(whole, token, dot);
        whole[dot] = '\0';
        strcpy(fractional, token + dot + 1);
    }

    hrn = atoi(whole);

    if (fractional[0]) {
        kop = atoi(fractional);

        if (digitsAfter == 1)
            kop *= 10;
    }

    cents = hrn * 100 + kop;

    if (cents > MAX_PRICE)
        return false;

    return true;
}

// Обчислює вираз: числа кладуться у стек, оператори беруть із нього операнди.
bool evalRPN(const char* expr, Money& res) {
    NumNode* stack = nullptr;

    char copy[256];
    strncpy(copy, expr, sizeof(copy) - 1);
    copy[sizeof(copy) - 1] = '\0';

    char* token = strtok(copy, " \t");

    if (!token) {
        cout << "Помилка у виразі: порожній вираз.\n";
        return false;
    }

    while (token) {
        if (strcmp(token, "+") == 0 ||
            strcmp(token, "-") == 0 ||
            strcmp(token, "*") == 0) {

            int a, b;

            if (!popNum(stack, b) || !popNum(stack, a)) {
                cout << "Помилка у виразі: для операції "
                     << token << " бракує чисел.\n";
                clearNumStack(stack);
                return false;
            }

            int result = 0;

            if (strcmp(token, "+") == 0) {
                result = a + b;
            }
            else if (strcmp(token, "-") == 0) {
                result = a - b;

                if (result < 0) {
                    cout << "Помилка у виразі: проміжний результат від'ємний.\n";
                    clearNumStack(stack);
                    return false;
                }
            }
            else {
                if (b % 100 != 0 || b < 100 || b > 10000) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                    clearNumStack(stack);
                    return false;
                }

                result = a * (b / 100);
            }

            if (result < 0 || result > MAX_PRICE) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                clearNumStack(stack);
                return false;
            }

            pushNum(stack, result);
        }
        else {
            int cents;

            if (!parsePriceToken(token, cents)) {
                cout << "Помилка у виразі: «" << token
                     << "» не є числом або операцією.\n";
                clearNumStack(stack);
                return false;
            }

            pushNum(stack, cents);
        }

        token = strtok(nullptr, " \t");
    }

    if (!stack) {
        cout << "Помилка у виразі: порожній вираз.\n";
        return false;
    }

    if (stack->next) {
        cout << "Помилка у виразі: у стеку залишилось чисел: ";

        int count = 0;
        NumNode* p = stack;

        while (p) {
            count++;
            p = p->next;
        }

        cout << count << ", а має бути одне.\n";
        clearNumStack(stack);
        return false;
    }

    int finalValue;
    popNum(stack, finalValue);

    if (finalValue == 0) {
        cout << "Помилка у виразі: кінцева вартість не може бути 0.00.\n";
        return false;
    }

    res = makeMoney(finalValue);
    return true;
}

// ============================================================
// ВВЕДЕННЯ ЗАМОВЛЕННЯ
// ============================================================

// Послідовно зчитує поля замовлення й відхиляє його, якщо якесь поле некоректне.
bool inputOrder(Order& o, int id) {
    o.id = id;
    o.status = Status::WAITING;
    o.master[0] = '\0';

    // Зчитуємо та перевіряємо ім’я клієнта.
    readLine("Ім'я клієнта: ", o.client.name, sizeof(o.client.name));

    if (!isLetters(o.client.name) || strlen(o.client.name) > 15) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return false;
    }

    // Перевіряємо номер телефону: десять цифр, перша — нуль.
    readLine("Телефон (10 цифр): ", o.client.phone, sizeof(o.client.phone));

    if (strlen(o.client.phone) != 10 ||
        o.client.phone[0] != '0' ||
        !isDigits(o.client.phone)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return false;
    }

    // Перетворюємо введений рядок на дату й перевіряємо календарні межі.
    char dateStr[32];

    readLine("Дата прийому (ДД.ММ.РРРР): ", dateStr, sizeof(dateStr));

    if (!validDate(dateStr, o.date)) {
        cout << "Помилка: некоректна дата.\n";
        return false;
    }

    // Визначаємо тип пристрою та перевіряємо його номер.
    int type;

    if (!readInt("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ", type) ||
        type < 1 || type > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";
        return false;
    }

    o.type = (DeviceType)type;

    // Зчитуємо дані, характерні для вибраного типу пристрою.
    char info[64];

    if (o.type == DeviceType::PHONE) {
        readLine("Останні 6 цифр IMEI: ", info, sizeof(info));

        if (strlen(info) != 6 || !isDigits(info)) {
            cout << "Помилка: потрібно рівно 6 цифр.\n";
            return false;
        }

        o.info.imei = atoi(info);
    }
    else if (o.type == DeviceType::LAPTOP) {
        readLine("Серійний номер: ", info, sizeof(info));

        if (!isSerialValid(info)) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер або цифр.\n";
            return false;
        }

        strcpy(o.info.serial, info);
    }
    else {
        int inches;

        if (!readInt("Діагональ телевізора (19-100): ", inches) ||
            inches < 19 || inches > 100) {
            cout << "Помилка: діагональ має бути від 19 до 100.\n";
            return false;
        }

        o.info.inches = inches;
    }

    // Зберігаємо короткий опис несправності.
    readLine("Опис несправності: ", o.problem, sizeof(o.problem));

    if (strlen(o.problem) < 1 || strlen(o.problem) > 80) {
        cout << "Помилка: опис несправності має містити від 1 до 80 байтів.\n";
        return false;
    }

    // Перевіряємо, що пріоритет належить діапазону від 1 до 3.
    if (!readInt("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ", o.priority) ||
        o.priority < 1 || o.priority > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return false;
    }

    // Обчислюємо вартість із виразу в оберненому польському записі.
    char expr[256];

    readLine("Вартість (обернений польський запис): ", expr, sizeof(expr));

    if (!evalRPN(expr, o.price))
        return false;

    return true;
}

// ============================================================
// ОПЕРАЦІЇ МЕНЮ
// ============================================================

void addOrder(OrderList& list, QNode*& queue,
              Action*& actions, int& nextId) {
    Order o;

    if (!inputOrder(o, nextId))
        return;

    OrderNode* node = appendOrder(list, o);
    enqueue(queue, &node->data);

    pushAction(actions, ActionType::ADD, o);

    cout << "Замовлення №" << o.id
         << " додано: вартість " << o.price
         << " грн, у черзі на ремонт: "
         << queueSize(queue) << ".\n";

    nextId++;
}

// ============================================================
// РЕКУРСИВНЕ ОБЧИСЛЕННЯ ВИРУЧКИ
// ============================================================

// Передає друк журналу разом із поточним розміром черги.
void showJournal(const OrderList& list, QNode* queue) {
    printJournal(list, queueSize(queue));
}

// Видає найпріоритетніше замовлення наступному майстру в кільцевому списку.
void giveOrder(QNode*& queue, Master*& currentMaster) {
    if (!queue) {
        cout << "Черга на ремонт порожня.\n";
        return;
    }

    Order* o = dequeue(queue);
    Master* m = nextMaster(currentMaster);

    o->status = Status::REPAIR;
    strcpy(o->master, m->name);

    cout << "Замовлення №" << o->id
         << " (пріоритет " << o->priority
         << ") передано майстру " << m->name << ".\n";

    cout << "Несправність: " << o->problem << '\n';
    cout << "У черзі залишилось: " << queueSize(queue) << '\n';
}

// Позначає ремонт завершеним і оновлює статистику відповідного майстра.
void finishOrder(OrderList& list, Master* masters) {
    int id;

    if (!readInt("Номер замовлення: ", id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return;
    }

    OrderNode* node = findById(list, id);

    if (!node) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }

    if (node->data.status == Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру.\n";
        return;
    }

    if (node->data.status == Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено.\n";
        return;
    }

    Master* m = masters;

    do {
        if (strcmp(m->name, node->data.master) == 0)
            break;

        m = m->next;
    } while (m != masters);

    if (m) {
        m->completed++;
        m->revenue = m->revenue + node->data.price;
    }

    node->data.status = Status::DONE;

    cout << "Ремонт замовлення №" << id
         << " завершено. Майстер " << node->data.master
         << ": виконано " << m->completed
         << ", виручка " << m->revenue << " грн.\n";
}

void deleteOrder(OrderList& list, QNode*& queue,
                 Action*& actions) {
    int id;

    if (!readInt("Номер замовлення: ", id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return;
    }

    OrderNode* node = findById(list, id);

    if (!node) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }

    if (node->data.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return;
    }

    Order saved = node->data;

    removeFromQueue(queue, id);
    removeNode(list, node);

    pushAction(actions, ActionType::REMOVE, saved);

    cout << "Замовлення №" << id
         << " видалено. У журналі: " << list.size
         << ", у черзі: " << queueSize(queue) << ".\n";
}

// Скасовує останнє додавання або відновлює щойно видалене замовлення.
void undoAction(OrderList& list, QNode*& queue, Action*& actions) {
    Action* a = popAction(actions);

    if (!a) {
        cout << "Немає дій для скасування.\n";
        return;
    }

    if (a->type == ActionType::ADD) {
        OrderNode* node = findById(list, a->saved.id);

        if (!node) {
            cout << "Додавання замовлення №" << a->saved.id
                 << " скасовано: замовлення вже відсутнє.\n";
        }
        else if (node->data.status != Status::WAITING) {
            cout << "Додавання замовлення №" << a->saved.id
                 << " скасувати неможливо: його вже передано майстру.\n";
        }
        else {
            removeFromQueue(queue, a->saved.id);
            removeNode(list, node);

            cout << "Додавання замовлення №" << a->saved.id
                 << " скасовано.\n";
        }
    }
    else {
        appendOrder(list, a->saved);
        OrderNode* node = list.tail;
        enqueue(queue, &node->data);

        cout << "Скасовано видалення замовлення №"
             << a->saved.id
             << ": його повернуто в кінець журналу і в чергу.\n";
    }

    delete a;
}

// Розвертає журнал і повідомляє, які замовлення тепер перше та останнє.
void reverseJournal(OrderList& list) {
    if (!list.head) {
        cout << "Журнал порожній.\n";
        return;
    }

    reverseList(list);

    cout << "Журнал розвернуто: тепер першим іде замовлення №"
         << list.head->data.id
         << ", останнім №" << list.tail->data.id << ".\n";
}

// Рекурсивно підсумовує вартість лише завершених ремонтів.
Money revenue(const OrderNode* p) {
    if (!p)
        return makeMoney(0);

    Money rest = revenue(p->next);

    if (p->data.status == Status::DONE)
        return p->data.price + rest;

    return rest;
}

// ============================================================
// СОРТУВАННЯ ДЛЯ ЗВІТУ
// ============================================================

// Визначає порядок звіту: дорожчі замовлення раніше, при рівності — менший номер.
bool comesBefore(Order* a, Order* b) {
    if (b->price < a->price)
        return true;

    if (a->price < b->price)
        return false;

    return a->id < b->id;
}

// Сортує вказівники на замовлення бульбашковим сортуванням.
void sortOrders(Order** arr, int n) {
    // Бульбашкове сортування розміщує замовлення від дорожчого до дешевшого.
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (comesBefore(arr[j + 1], arr[j])) {
                Order* temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// ============================================================
// ВИВЕДЕННЯ ЗВІТУ
// ============================================================

// Формує звіт про ціни, завершені ремонти та статистику майстрів.
void report(const OrderList& list, Master* masters, Master* next) {
    if (!list.head) {
        cout << "Журнал порожній. Звіт неможливо сформувати.\n";
        return;
    }

    Order** arr = new Order*[list.size];

    int index = 0;
    OrderNode* p = list.head;

    while (p) {
        arr[index++] = &p->data;
        p = p->next;
    }

    sortOrders(arr, list.size);

    cout << "Замовлення за вартістю:\n";

    for (int i = 0; i < list.size; i++) {
        cout << "  №" << arr[i]->id
             << "  " << arr[i]->price << " грн  "
             << statusName(arr[i]->status) << '\n';
    }

    Money difference = arr[0]->price - arr[list.size - 1]->price;

    cout << "Різниця між найдорожчим і найдешевшим: "
         << difference << " грн\n";

    cout << "Виручка за завершеними ремонтами: "
         << revenue(list.head) << " грн\n";

    delete[] arr;

    cout << "Майстри, починаючи з наступного в черзі:\n";

    Master* m = next;

    if (!m)
        m = masters;

    do {
        cout << "  " << left << setw(12) << m->name
             << " виконано: " << m->completed
             << ", виручка: " << m->revenue << " грн\n";

        m = m->next;
    } while (m != next);
}

// ============================================================
// ЗВІЛЬНЕННЯ ПАМ’ЯТІ
// ============================================================

// Видаляє всі замовлення та скидає поля списку.
void clearJournal(OrderList& list) {
    OrderNode* p = list.head;

    while (p) {
        OrderNode* next = p->next;
        delete p;
        p = next;
    }

    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

// Видаляє всі вузли черги, не змінюючи самі замовлення.
void clearQueue(QNode*& queue) {
    while (queue) {
        QNode* p = queue;
        queue = queue->next;
        delete p;
    }
}

// Звільняє всі збережені для скасування дії.
void clearActions(Action*& actions) {
    while (actions) {
        Action* a = actions;
        actions = actions->next;
        delete a;
    }
}

// Послідовно видаляє вузли кільцевого списку майстрів.
void clearMasters(Master*& masters) {
    if (!masters)
        return;

    Master* p = masters->next;

    while (p != masters) {
        Master* next = p->next;
        delete p;
        p = next;
    }

    delete masters;
    masters = nullptr;
}

// ============================================================
// МЕНЮ
// ============================================================

// Показує доступні операції сервісного центру.
void printMenu() {
    cout << "\n========== СЕРВІСНИЙ ЦЕНТР ==========\n";
    cout << "1. Додати замовлення\n";
    cout << "2. Журнал замовлень\n";
    cout << "3. Видати замовлення майстру\n";
    cout << "4. Завершити ремонт\n";
    cout << "5. Видалити замовлення\n";
    cout << "6. Скасувати останню дію\n";
    cout << "7. Звіт\n";
    cout << "8. Розвернути журнал\n";
    cout << "0. Вийти\n";
    cout << "====================================\n";
}
