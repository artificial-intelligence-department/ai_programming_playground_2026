/*
Practice Task. Epic 6. «Сервісний центр: черга ремонтів».
Автор: Illia Strazhets
Група: AI-13
Завдання: програма приймає замовлення на ремонт техніки, веде журнал, ставить
замовлення в чергу за пріоритетом, по колу роздає їх майстрам, рахує вартість
і виручку та дозволяє скасувати останню дію.

Структури даних (усі написані вручну, без контейнерів STL):
- журнал замовлень   — двозв'язний список OrderList;
- черга на ремонт    — пріоритетна черга PriorityQueue (однозв'язний список);
- майстри            — кільцевий список Master;
- історія дій        — стек Action;
- обчислення виразу  — стек чисел MoneyNode.
*/
#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;

const int MAX_LINE = 512;       // розмір буфера для рядка вводу
const int MAX_MASTERS = 5;      // найбільша кількість майстрів
const int MAX_MASTER_NAME = 23; // довжина імені майстра
const int MAX_CLIENT_NAME = 15; // довжина імені клієнта
const int MAX_SERIAL = 11;      // довжина серійного номера
const int MAX_PROBLEM = 80;     // довжина опису несправності в байтах
const int MAX_PRICE = 100000;   // найбільша вартість у гривнях
const int FIRST_ID = 101;       // номер першого замовлення

// ===================== Типи даних =====================

// Тип пристрою; значення збігаються з номером, який вводить користувач
enum class DeviceType
{
    PHONE = 1,
    LAPTOP,
    TV
};

// Стан замовлення: очікує, у ремонті, завершено
enum class Status
{
    WAITING,
    REPAIR,
    DONE
};

// Вид дії в історії: додавання чи видалення замовлення
enum class ActionType
{
    ADD,
    REMOVE
};

// Сума в гривнях і копійках (0 <= kop <= 99)
struct Money
{
    int hrn;
    int kop;
};

struct Date
{
    int day;
    int month;
    int year;
};

struct Client
{
    char name[MAX_CLIENT_NAME + 1];
    char phone[11];
};

// Дані пристрою: поля займають ту саму пам'ять, заповнене лише одне з них —
// яке саме, визначає поле type замовлення
union DeviceInfo
{
    int imei;
    char serial[MAX_SERIAL + 1];
    int inches;
};

// Замовлення з вкладеними структурами клієнта, дати й вартості
struct Order
{
    int id;
    Client client;
    Date date;
    DeviceType type;
    DeviceInfo info;
    char problem[MAX_PROBLEM + 1];
    int priority;
    Money price;
    Status status;
    char master[MAX_MASTER_NAME + 1]; // порожній рядок, поки не передано
};

// Вузол журналу
struct OrderNode
{
    Order data;
    OrderNode *prev;
    OrderNode *next;
};

// Журнал замовлень: двозв'язний список
struct OrderList
{
    OrderNode *head = nullptr;
    OrderNode *tail = nullptr;
    int size = 0;
};

// Вузол черги: зберігає адресу замовлення з журналу, а не його копію
struct QNode
{
    Order *order;
    QNode *next;
};

// Пріоритетна черга: список, упорядкований за спаданням пріоритету
struct PriorityQueue
{
    QNode *head = nullptr;
    int size = 0;
};

// Майстер; останній майстер указує на першого, тому список є кільцем
struct Master
{
    char name[MAX_MASTER_NAME + 1];
    int done;
    Money revenue;
    Master *next;
};

// Запис стеку дій
struct Action
{
    ActionType type;
    Order order; // копія замовлення
    Action *next;
};

// Вузол стеку чисел для обчислення польського запису
struct MoneyNode
{
    Money value;
    MoneyNode *next;
};

// Увесь стан програми
struct Service
{
    OrderList journal;
    PriorityQueue queue;
    Master *nextMaster = nullptr; // хто отримає наступне замовлення
    Action *history = nullptr;    // вершина стеку дій
    int nextId = FIRST_ID;
};

// ===================== Оператори =====================

// Сума; понад 99 копійок переходить у гривні
Money operator+(const Money &a, const Money &b)
{
    int kop = a.kop + b.kop;
    return {a.hrn + b.hrn + kop / 100, kop % 100};
}

// Різниця; викликати лише для a >= b
Money operator-(const Money &a, const Money &b)
{
    Money res = {a.hrn - b.hrn, a.kop - b.kop};
    if (res.kop < 0) // позичаємо одну гривню
    {
        res.kop += 100;
        res.hrn--;
    }
    return res;
}

// Множення на кількість деталей
Money operator*(const Money &a, int count)
{
    int kop = a.kop * count;
    return {a.hrn * count + kop / 100, kop % 100};
}

// Порівняння: спершу гривні, за однакових гривень — копійки
bool operator<(const Money &a, const Money &b)
{
    return a.hrn != b.hrn ? a.hrn < b.hrn : a.kop < b.kop;
}

// Вивід суми з двома знаками копійок: 820.00
ostream &operator<<(ostream &os, const Money &m)
{
    return os << m.hrn << "." << m.kop / 10 << m.kop % 10;
}

// Назва типу пристрою для таблиці
const char *typeName(DeviceType type)
{
    switch (type)
    {
    case DeviceType::PHONE:
        return "PHONE";
    case DeviceType::LAPTOP:
        return "LAPTOP";
    default:
        return "TV";
    }
}

// Назва стану замовлення
const char *statusName(Status status)
{
    switch (status)
    {
    case Status::WAITING:
        return "WAITING";
    case Status::REPAIR:
        return "REPAIR";
    default:
        return "DONE";
    }
}

// Вивід замовлення одним рядком таблиці журналу
ostream &operator<<(ostream &os, const Order &o)
{
    char date[40], details[40], price[40];
    sprintf(date, "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);
    sprintf(price, "%d.%02d", o.price.hrn, o.price.kop);

    // Читаємо лише те поле union, яке відповідає типу пристрою
    if (o.type == DeviceType::PHONE)
        sprintf(details, "IMEI %06d", o.info.imei);
    else if (o.type == DeviceType::LAPTOP)
        sprintf(details, "SN %s", o.info.serial);
    else
        sprintf(details, "%d inch", o.info.inches);

    return os << "| " << right << setw(3) << o.id
              << " | " << left << setw(15) << o.client.name
              << " | " << setw(10) << o.client.phone
              << " | " << setw(10) << date
              << " | " << setw(6) << typeName(o.type)
              << " | " << setw(14) << details
              << " | " << right << setw(2) << o.priority
              << " | " << left << setw(7) << statusName(o.status)
              << " | " << right << setw(9) << price << " |";
}

// ===================== Ввід і перевірка =====================

// Зчитує рядок після підказки. Повертає false, якщо ввід закінчився.
// Задовгий рядок відкидається, а буфер стає порожнім, тобто некоректним.
bool readLine(const char *prompt, char line[])
{
    cout << prompt;
    cin.getline(line, MAX_LINE);
    if (cin.eof() && cin.fail())
        return false;
    if (cin.fail()) // рядок не вмістився в буфер
    {
        cin.clear();
        char c;
        while (cin.get(c) && c != '\n')
        {
        }
        line[0] = '\0';
        return true;
    }
    int len = strlen(line);
    if (len > 0 && line[len - 1] == '\r') // кінець рядка у стилі Windows
        line[len - 1] = '\0';
    return true;
}

// Чи складається рядок рівно з count цифр
bool isDigits(const char *s, int count)
{
    for (int i = 0; i < count; i++)
        if (s[i] < '0' || s[i] > '9')
            return false;
    return s[count] == '\0';
}

// Чи складається рядок лише з латинських літер, від 1 до maxLen
bool isLatinWord(const char *s, int maxLen)
{
    int len = strlen(s);
    if (len < 1 || len > maxLen)
        return false;
    for (int i = 0; i < len; i++)
        if (!((s[i] >= 'a' && s[i] <= 'z') || (s[i] >= 'A' && s[i] <= 'Z')))
            return false;
    return true;
}

// Перетворює рядок на ціле число (до 9 цифр, можливо з мінусом).
// Повертає false, якщо в рядку є щось, крім числа.
bool parseInt(const char *s, int &value)
{
    bool negative = (*s == '-');
    if (negative)
        s++;
    int len = strlen(s);
    if (len < 1 || len > 9 || !isDigits(s, len))
        return false;
    value = 0;
    for (; *s != '\0'; s++)
        value = value * 10 + (*s - '0');
    if (negative)
        value = -value;
    return true;
}

// Зчитує дату рівно у форматі ДД.ММ.РРРР і перевіряє, що вона існує.
// При помилці виводить повідомлення й повертає false.
bool parseDate(const char *s, Date &date)
{
    bool format = strlen(s) == 10 && s[2] == '.' && s[5] == '.';
    for (int i = 0; format && i < 10; i++)
        if (i != 2 && i != 5 && (s[i] < '0' || s[i] > '9'))
            format = false;
    if (!format)
    {
        cout << "Помилка: дата має бути у форматі ДД.ММ.РРРР." << endl;
        return false;
    }

    date.day = (s[0] - '0') * 10 + (s[1] - '0');
    date.month = (s[3] - '0') * 10 + (s[4] - '0');
    date.year = 0;
    for (int i = 6; i < 10; i++)
        date.year = date.year * 10 + (s[i] - '0');

    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (date.year % 4 == 0 && date.year % 100 != 0) || date.year % 400 == 0;
    if (leap)
        days[1] = 29;

    if (date.year < 2000 || date.year > 2099 || date.month < 1 || date.month > 12 ||
        date.day < 1 || date.day > days[date.month - 1])
    {
        cout << "Помилка: некоректна дата." << endl;
        return false;
    }
    return true;
}

// ===================== Обернений польський запис =====================

// Кладе число на вершину стеку
void pushMoney(MoneyNode *&top, const Money &value)
{
    top = new MoneyNode{value, top};
}

// Знімає число з вершини; викликати лише для непорожнього стеку
Money popMoney(MoneyNode *&top)
{
    MoneyNode *node = top;
    Money value = node->value;
    top = node->next;
    delete node;
    return value;
}

// Перетворює токен на суму: 1–6 цифр і, можливо, крапка та 1–2 цифри
bool parseMoney(const char *s, Money &value)
{
    value = {0, 0};
    int digits = 0;
    for (; *s >= '0' && *s <= '9'; s++, digits++)
        if (digits < 6)
            value.hrn = value.hrn * 10 + (*s - '0');
    if (digits < 1 || digits > 6)
        return false;
    if (*s == '\0')
        return true;
    if (*s != '.')
        return false;
    s++;

    int len = strlen(s);
    if ((len != 1 && len != 2) || !isDigits(s, len))
        return false;
    value.kop = (s[0] - '0') * 10 + (len == 2 ? s[1] - '0' : 0); // 0.5 — це 50 коп.
    return true;
}

// Виконує операцію над двома верхніми числами стеку.
// При помилці виводить повідомлення й повертає false.
bool applyOperation(MoneyNode *&top, char op)
{
    if (top == nullptr || top->next == nullptr)
    {
        cout << "Помилка у виразі: для операції «" << op << "» бракує чисел." << endl;
        return false;
    }

    Money b = popMoney(top); // правий операнд лежить зверху
    Money a = popMoney(top);

    if (op == '+')
    {
        pushMoney(top, a + b);
    }
    else if (op == '-')
    {
        if (a < b)
        {
            cout << "Помилка у виразі: проміжний результат від'ємний." << endl;
            return false;
        }
        pushMoney(top, a - b);
    }
    else
    {
        if (b.kop != 0 || b.hrn < 1 || b.hrn > 100)
        {
            cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100." << endl;
            return false;
        }
        pushMoney(top, a * b.hrn);
    }
    return true;
}

// Обчислює вираз в оберненому польському записі, наприклад «350 2 * 120 +».
// Числа кладуться в стек, операція знімає два числа й кладе результат.
// При будь-якій помилці виводить її, звільняє стек і повертає false.
bool evalRPN(const char *expr, Money &res)
{
    char buf[MAX_LINE]; // strtok змінює рядок, тому працюємо з копією
    strncpy(buf, expr, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';

    const Money limit = {MAX_PRICE, 0};
    MoneyNode *top = nullptr;
    bool ok = true;

    char *token = strtok(buf, " \t");
    if (token == nullptr)
    {
        cout << "Помилка у виразі: порожній вираз." << endl;
        ok = false;
    }

    while (ok && token != nullptr)
    {
        bool isOperation = token[1] == '\0' && strchr("+-*", token[0]) != nullptr;
        Money value;
        if (isOperation)
        {
            ok = applyOperation(top, token[0]);
        }
        else if (parseMoney(token, value))
        {
            pushMoney(top, value);
        }
        else
        {
            cout << "Помилка у виразі: «" << token << "» не є числом або операцією." << endl;
            ok = false;
        }

        // Межу перевіряємо після кожного кроку, щоб множення не переповнило int
        if (ok && limit < top->value)
        {
            cout << "Помилка у виразі: сума перевищує " << limit << " грн." << endl;
            ok = false;
        }
        token = strtok(nullptr, " \t");
    }

    if (ok && top->next != nullptr)
    {
        int count = 0;
        for (MoneyNode *p = top; p != nullptr; p = p->next)
            count++;
        cout << "Помилка у виразі: у стеку залишилось чисел: " << count
             << ", а має бути одне." << endl;
        ok = false;
    }
    if (ok && top->value.hrn == 0 && top->value.kop == 0)
    {
        cout << "Помилка у виразі: вартість має бути більшою за нуль." << endl;
        ok = false;
    }
    if (ok)
        res = top->value;

    while (top != nullptr) // звільняємо стек і після успіху, і після помилки
        popMoney(top);
    return ok;
}

// ===================== Журнал: двозв'язний список =====================

// Додає копію замовлення в кінець журналу; повертає адресу вузла
OrderNode *appendOrder(OrderList &list, const Order &order)
{
    OrderNode *node = new OrderNode{order, list.tail, nullptr};
    if (list.tail != nullptr)
        list.tail->next = node;
    else
        list.head = node;
    list.tail = node;
    list.size++;
    return node;
}

// Шукає замовлення за номером; nullptr, якщо такого немає
OrderNode *findById(const OrderList &list, int id)
{
    for (OrderNode *p = list.head; p != nullptr; p = p->next)
        if (p->data.id == id)
            return p;
    return nullptr;
}

// Вилучає вузол з будь-якого місця журналу і звільняє його
void removeNode(OrderList &list, OrderNode *node)
{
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

// Розвертає журнал на місці: у кожному вузлі міняє prev і next
void reverseList(OrderList &list)
{
    OrderNode *node = list.head;
    while (node != nullptr)
    {
        OrderNode *next = node->next; // запам'ятати до обміну
        node->next = node->prev;
        node->prev = next;
        node = next;
    }
    OrderNode *oldHead = list.head;
    list.head = list.tail;
    list.tail = oldHead;
}

// Рекурсивно рахує виручку за завершеними ремонтами від вузла p до кінця
Money revenue(const OrderNode *p)
{
    if (p == nullptr) // база рекурсії: журнал закінчився
        return {0, 0};
    Money rest = revenue(p->next);
    return p->data.status == Status::DONE ? p->data.price + rest : rest;
}

// ===================== Пріоритетна черга =====================

// Ставить замовлення після всіх, чий пріоритет не менший (>=),
// тому рівні пріоритети обслуговуються в порядку надходження
void enqueue(PriorityQueue &queue, Order *order)
{
    QNode **link = &queue.head; // адреса вказівника, який треба змінити
    while (*link != nullptr && (*link)->order->priority >= order->priority)
        link = &(*link)->next;
    *link = new QNode{order, *link};
    queue.size++;
}

// Забирає замовлення з голови; nullptr, якщо черга порожня
Order *dequeue(PriorityQueue &queue)
{
    if (queue.head == nullptr)
        return nullptr;
    QNode *node = queue.head;
    Order *order = node->order;
    queue.head = node->next;
    delete node;
    queue.size--;
    return order;
}

// Вилучає з черги замовлення з будь-якого місця
void removeFromQueue(PriorityQueue &queue, const Order *order)
{
    QNode **link = &queue.head;
    while (*link != nullptr && (*link)->order != order)
        link = &(*link)->next;
    if (*link != nullptr)
    {
        QNode *node = *link;
        *link = node->next;
        delete node;
        queue.size--;
    }
}

// ===================== Стек дій =====================

// Записує дію з копією замовлення на вершину стеку
void pushAction(Action *&top, ActionType type, const Order &order)
{
    top = new Action{type, order, top};
}

// Знімає дію з вершини; false, якщо стек порожній
bool popAction(Action *&top, ActionType &type, Order &order)
{
    if (top == nullptr)
        return false;
    Action *node = top;
    type = node->type;
    order = node->order;
    top = node->next;
    delete node;
    return true;
}

// ===================== Кільце майстрів =====================

// Додає майстра в кінець кільця; last — останній майстер або nullptr
void addMaster(Master *&last, const char *name)
{
    Master *master = new Master{};
    strcpy(master->name, name);
    if (last == nullptr)
    {
        master->next = master; // єдиний майстер указує сам на себе
    }
    else
    {
        master->next = last->next;
        last->next = master;
    }
    last = master;
}

// Шукає майстра за ім'ям обходом кільця; nullptr, якщо такого немає
Master *findMaster(Master *start, const char *name)
{
    if (start == nullptr)
        return nullptr;
    Master *p = start;
    do
    {
        if (strcmp(p->name, name) == 0)
            return p;
        p = p->next;
    } while (p != start);
    return nullptr;
}

// Звільняє кільце: спершу розриває його, інакше обхід не закінчився б
void freeMasters(Master *&start)
{
    if (start == nullptr)
        return;
    Master *p = start->next;
    start->next = nullptr;
    while (p != nullptr)
    {
        Master *next = p->next;
        delete p;
        p = next;
    }
    start = nullptr;
}

// Зчитує кількість та імена майстрів і будує кільце, починаючи з першого
// введеного. Повертає false, якщо дані некоректні або ввід закінчився.
bool readMasters(Master *&first)
{
    char line[MAX_LINE];
    int n = 0;
    if (!readLine("Кількість майстрів (від 1 до 5): ", line))
        return false;
    if (!parseInt(line, n) || n < 1 || n > MAX_MASTERS)
    {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до "
             << MAX_MASTERS << "." << endl;
        return false;
    }
    if (!readLine("Імена майстрів через пробіл: ", line))
        return false;

    Master *last = nullptr;
    int count = 0;
    bool correct = true, repeated = false;
    for (char *name = strtok(line, " \t"); name != nullptr; name = strtok(nullptr, " \t"))
    {
        count++;
        if (count > n || !isLatinWord(name, MAX_MASTER_NAME))
        {
            correct = false;
            break;
        }
        if (findMaster(last, name) != nullptr)
            repeated = true;
        addMaster(last, name);
    }

    if (!correct || count != n)
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до " << MAX_MASTER_NAME
             << " символів." << endl;
    else if (repeated)
        cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
    else
    {
        first = last->next; // після останнього в кільці йде перший
        return true;
    }
    freeMasters(last);
    return false;
}

// ===================== Пункт 1 =====================

// Зчитує дані пристрою, потрібні для його типу, у відповідне поле union
bool readDeviceInfo(Order &order)
{
    char line[MAX_LINE];
    if (order.type == DeviceType::PHONE)
    {
        if (!readLine("Останні 6 цифр IMEI: ", line))
            return false;
        if (!isDigits(line, 6))
        {
            cout << "Помилка: потрібно рівно 6 цифр." << endl;
            return false;
        }
        return parseInt(line, order.info.imei);
    }

    if (order.type == DeviceType::LAPTOP)
    {
        if (!readLine("Серійний номер: ", line))
            return false;
        int len = strlen(line);
        bool correct = len >= 1 && len <= MAX_SERIAL;
        for (int i = 0; correct && i < len; i++)
            correct = (line[i] >= 'A' && line[i] <= 'Z') || (line[i] >= '0' && line[i] <= '9');
        if (!correct)
        {
            cout << "Помилка: серійний номер має містити від 1 до " << MAX_SERIAL
                 << " великих латинських літер і цифр." << endl;
            return false;
        }
        strcpy(order.info.serial, line);
        return true;
    }

    int inches = 0;
    if (!readLine("Діагональ у дюймах: ", line))
        return false;
    if (!parseInt(line, inches) || inches < 19 || inches > 100)
    {
        cout << "Помилка: діагональ має бути цілим числом від 19 до 100." << endl;
        return false;
    }
    order.info.inches = inches;
    return true;
}

// Зчитує клієнта: ім'я і телефон
bool readClient(Client &client)
{
    char line[MAX_LINE];
    if (!readLine("Ім'я клієнта: ", line))
        return false;
    if (!isLatinWord(line, MAX_CLIENT_NAME))
    {
        cout << "Помилка: ім'я має містити від 1 до " << MAX_CLIENT_NAME
             << " латинських літер." << endl;
        return false;
    }
    strcpy(client.name, line);

    if (!readLine("Телефон (10 цифр): ", line))
        return false;
    if (!isDigits(line, 10) || line[0] != '0')
    {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
        return false;
    }
    strcpy(client.phone, line);
    return true;
}

// Зчитує опис несправності: від 1 до 80 байтів, не самі пробіли
bool readProblem(char problem[])
{
    char line[MAX_LINE];
    if (!readLine("Опис несправності: ", line))
        return false;
    bool blank = true;
    for (int i = 0; line[i] != '\0'; i++)
        if (!isspace(static_cast<unsigned char>(line[i])))
            blank = false;
    if (blank || strlen(line) > MAX_PROBLEM)
    {
        cout << "Помилка: опис має містити від 1 до " << MAX_PROBLEM << " байтів." << endl;
        return false;
    }
    strcpy(problem, line);
    return true;
}

// Зчитує всі поля замовлення. Перша ж помилка скасовує додавання.
bool readOrder(Order &order)
{
    char line[MAX_LINE];
    int number = 0;
    if (!readClient(order.client))
        return false;
    if (!readLine("Дата прийому (ДД.ММ.РРРР): ", line) || !parseDate(line, order.date))
        return false;

    if (!readLine("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ", line))
        return false;
    if (!parseInt(line, number) || number < 1 || number > 3)
    {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3." << endl;
        return false;
    }
    order.type = static_cast<DeviceType>(number);
    if (!readDeviceInfo(order) || !readProblem(order.problem))
        return false;

    if (!readLine("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ", line))
        return false;
    if (!parseInt(line, number) || number < 1 || number > 3)
    {
        cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl;
        return false;
    }
    order.priority = number;

    return readLine("Вартість (обернений польський запис): ", line) &&
           evalRPN(line, order.price);
}

// Пункт 1. Додає замовлення в журнал, у чергу та в стек дій
void addOrder(Service &service)
{
    Order order = {}; // усі поля, зокрема ім'я майстра, порожні
    if (!readOrder(order))
        return; // журнал і черга не змінюються

    order.id = service.nextId++;
    order.status = Status::WAITING;
    OrderNode *node = appendOrder(service.journal, order);
    enqueue(service.queue, &node->data);
    pushAction(service.history, ActionType::ADD, order);
    cout << "Замовлення №" << order.id << " додано: вартість " << order.price
         << " грн, у черзі на ремонт: " << service.queue.size << "." << endl;
}

// ===================== Пункти 2–5 =====================

// Пункт 2. Журнал замовлень таблицею від head до tail
void showJournal(const Service &service)
{
    if (service.journal.head == nullptr)
    {
        cout << "Журнал порожній." << endl;
        return;
    }
    const char *border = "+-----+-----------------+------------+------------+--------+"
                         "----------------+----+---------+-----------+";
    cout << border << endl
         << "|   № | Клієнт          | Телефон    | Дата       | Тип    |"
         << " Деталі         | Пр | Статус  |  Вартість |" << endl
         << border << endl;
    for (OrderNode *p = service.journal.head; p != nullptr; p = p->next)
        cout << p->data << endl;
    cout << border << endl
         << "Усього замовлень: " << service.journal.size
         << ", у черзі на ремонт: " << service.queue.size << endl;
}

// Пункт 3. Віддає найважливіше замовлення наступному майстру в кільці
void assignOrder(Service &service)
{
    Order *order = dequeue(service.queue);
    if (order == nullptr)
    {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }
    order->status = Status::REPAIR;
    strcpy(order->master, service.nextMaster->name);
    service.nextMaster = service.nextMaster->next; // далі по колу
    cout << "Замовлення №" << order->id << " (пріоритет " << order->priority
         << ") передано майстру " << order->master << "." << endl
         << "Несправність: " << order->problem << endl
         << "У черзі залишилось: " << service.queue.size << endl;
}

// Запитує номер і шукає замовлення; при помилці виводить її й повертає nullptr
OrderNode *askOrder(const OrderList &list)
{
    char line[MAX_LINE];
    int id = 0;
    if (!readLine("Номер замовлення: ", line))
        return nullptr;
    if (!parseInt(line, id))
    {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return nullptr;
    }
    OrderNode *node = findById(list, id);
    if (node == nullptr)
        cout << "Замовлення №" << id << " не знайдено." << endl;
    return node;
}

// Пункт 4. Завершує ремонт і додає вартість до виручки майстра
void finishOrder(Service &service)
{
    OrderNode *node = askOrder(service.journal);
    if (node == nullptr)
        return;
    Order &order = node->data;
    if (order.status == Status::WAITING)
    {
        cout << "Замовлення №" << order.id << " ще не передано майстру." << endl;
        return;
    }
    if (order.status == Status::DONE)
    {
        cout << "Замовлення №" << order.id << " уже завершено." << endl;
        return;
    }
    order.status = Status::DONE;
    Master *master = findMaster(service.nextMaster, order.master);
    master->done++;
    master->revenue = master->revenue + order.price;
    cout << "Ремонт замовлення №" << order.id << " завершено. Майстер " << master->name
         << ": виконано " << master->done << ", виручка " << master->revenue
         << " грн." << endl;
}

// Пункт 5. Видаляє замовлення, яке ще очікує, з журналу і черги
void deleteOrder(Service &service)
{
    OrderNode *node = askOrder(service.journal);
    if (node == nullptr)
        return;
    if (node->data.status != Status::WAITING)
    {
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }
    int id = node->data.id; // вузол зараз буде звільнено
    pushAction(service.history, ActionType::REMOVE, node->data);
    removeFromQueue(service.queue, &node->data); // спершу черга: вона вказує на вузол
    removeNode(service.journal, node);
    cout << "Замовлення №" << id << " видалено. У журналі: " << service.journal.size
         << ", у черзі: " << service.queue.size << "." << endl;
}

// ===================== Пункти 6–8 =====================

// Пункт 6. Скасовує останню дію з вершини стеку
void undoAction(Service &service)
{
    ActionType type;
    Order order;
    if (!popAction(service.history, type, order))
    {
        cout << "Немає дій для скасування." << endl;
        return;
    }

    if (type == ActionType::REMOVE) // повертаємо видалене замовлення
    {
        OrderNode *node = appendOrder(service.journal, order);
        enqueue(service.queue, &node->data);
        cout << "Скасовано видалення замовлення №" << order.id
             << ": його повернуто в кінець журналу і в чергу." << endl;
        return;
    }

    // Статус дивимось у журналі: копія в стеку могла застаріти
    OrderNode *node = findById(service.journal, order.id);
    if (node == nullptr || node->data.status != Status::WAITING)
    {
        cout << "Додавання замовлення №" << order.id
             << " скасувати неможливо: його вже передано майстру." << endl;
        return;
    }
    removeFromQueue(service.queue, &node->data);
    removeNode(service.journal, node);
    cout << "Скасовано додавання замовлення №" << order.id << ". У журналі: "
         << service.journal.size << ", у черзі: " << service.queue.size << "." << endl;
}

// Чи має замовлення a стояти у звіті перед b:
// спершу дорожче, за однакової вартості — з меншим номером
bool reportBefore(const Order &a, const Order &b)
{
    if (b.price < a.price)
        return true;
    if (a.price < b.price)
        return false;
    return a.id < b.id;
}

// Сортування бульбашкою масиву вказівників; самі замовлення не рухаються
void sortOrders(Order **arr, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (reportBefore(*arr[j + 1], *arr[j]))
            {
                Order *temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Вивід замовлень за спаданням вартості та різниці між крайніми.
// Журнал не змінюється: сортується окремий масив вказівників.
void showOrdersByPrice(const OrderList &list)
{
    if (list.head == nullptr)
    {
        cout << "Журнал порожній." << endl;
        return;
    }
    Order **arr = new Order *[list.size];
    int n = 0;
    for (OrderNode *p = list.head; p != nullptr; p = p->next)
        arr[n++] = &p->data;
    sortOrders(arr, n);

    cout << "Замовлення за вартістю:" << endl;
    for (int i = 0; i < n; i++)
    {
        char price[40];
        sprintf(price, "%d.%02d", arr[i]->price.hrn, arr[i]->price.kop);
        cout << "  №" << arr[i]->id << " " << right << setw(10) << price
             << " грн  " << statusName(arr[i]->status) << endl;
    }
    cout << "Різниця між найдорожчим і найдешевшим: "
         << arr[0]->price - arr[n - 1]->price << " грн" << endl;
    delete[] arr; // лише масив адрес, замовлення належать журналу
}

// Пункт 7. Звіт: замовлення за вартістю, виручка і майстри по колу
void showReport(const Service &service)
{
    showOrdersByPrice(service.journal);
    cout << "Виручка за завершеними ремонтами: " << revenue(service.journal.head)
         << " грн" << endl
         << "Майстри, починаючи з наступного в черзі:" << endl;
    const Master *p = service.nextMaster;
    do
    {
        cout << "  " << left << setw(12) << p->name << " виконано: " << p->done
             << ", виручка: " << p->revenue << " грн" << endl;
        p = p->next;
    } while (p != service.nextMaster);
}

// Пункт 8. Розвертає журнал і показує його нові краї
void reverseJournal(Service &service)
{
    if (service.journal.head == nullptr)
    {
        cout << "Журнал порожній." << endl;
        return;
    }
    reverseList(service.journal);
    cout << "Журнал розвернуто: тепер першим іде замовлення №"
         << service.journal.head->data.id << ", останнім №"
         << service.journal.tail->data.id << "." << endl;
}

// ===================== Завершення і меню =====================

// Звільняє чергу, журнал, стек дій і кільце майстрів
void freeService(Service &service)
{
    while (dequeue(service.queue) != nullptr)
    {
    }
    while (service.journal.head != nullptr)
        removeNode(service.journal, service.journal.head);
    ActionType type;
    Order order;
    while (popAction(service.history, type, order))
    {
    }
    freeMasters(service.nextMaster);
}

// Головна функція: ввід майстрів і меню до вибору «0» або кінця вводу
int main()
{
    Service service;
    if (!readMasters(service.nextMaster))
        return 0;

    int choice = -1;
    while (choice != 0)
    {
        cout << "\n---------------- Сервісний центр ----------------\n"
             << "1  Додати замовлення\n"
             << "2  Журнал замовлень\n"
             << "3  Видати замовлення майстру\n"
             << "4  Завершити ремонт\n"
             << "5  Видалити замовлення\n"
             << "6  Скасувати останню дію\n"
             << "7  Звіт\n"
             << "8  Розвернути журнал\n"
             << "0  Вийти\n";

        char line[MAX_LINE];
        if (!readLine("Ваш вибір: ", line))
            break; // ввід закінчився
        if (!parseInt(line, choice))
        {
            cout << "Помилка: введіть номер пункту меню." << endl;
            choice = -1;
            continue;
        }

        switch (choice)
        {
        case 1:
            addOrder(service);
            break;
        case 2:
            showJournal(service);
            break;
        case 3:
            assignOrder(service);
            break;
        case 4:
            finishOrder(service);
            break;
        case 5:
            deleteOrder(service);
            break;
        case 6:
            undoAction(service);
            break;
        case 7:
            showReport(service);
            break;
        case 8:
            reverseJournal(service);
            break;
        case 0:
            break;
        default:
            cout << "Помилка: пункту " << choice << " немає в меню." << endl;
        }
    }

    freeService(service);
    return 0;
}
