#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

const int LINE_SIZE = 256;
const long long MAX_KOP = 10000000;
const int FIRST_ID = 101;

enum class DeviceType
{
    PHONE = 1,
    LAPTOP,
    TV
};

enum class Status
{
    WAITING,
    REPAIR,
    DONE
};

enum class ActionType
{
    ADD,
    REMOVE
};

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
    char name[16];
    char phone[11];
};

union DeviceInfo
{
    int imei;
    char serial[12];
    int inches;
};

struct Order
{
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

long long toKop(const Money &m)
{
    return (long long)m.hrn * 100 + m.kop;
}

Money fromKop(long long kop)
{
    Money m;
    m.hrn = (int)(kop / 100);
    m.kop = (int)(kop % 100);
    return m;
}

Money operator+(const Money &a, const Money &b)
{
    return fromKop(toKop(a) + toKop(b));
}

Money operator-(const Money &a, const Money &b)
{
    return fromKop(toKop(a) - toKop(b));
}

Money operator*(const Money &a, int k)
{
    return fromKop(toKop(a) * k);
}

bool operator<(const Money &a, const Money &b)
{
    return toKop(a) < toKop(b);
}

ostream &operator<<(ostream &os, const Money &m)
{
    os << m.hrn << '.' << right << setfill('0') << setw(2) << m.kop << setfill(' ');
    return os;
}

void moneyToText(const Money &m, char *buf)
{
    snprintf(buf, 16, "%d.%02d", m.hrn, m.kop);
}

const char *typeName(DeviceType t)
{
    if (t == DeviceType::PHONE)
    {
        return "PHONE";
    }
    if (t == DeviceType::LAPTOP)
    {
        return "LAPTOP";
    }
    return "TV";
}

const char *statusName(Status s)
{
    if (s == Status::WAITING)
    {
        return "WAITING";
    }
    if (s == Status::REPAIR)
    {
        return "REPAIR";
    }
    return "DONE";
}

ostream &operator<<(ostream &os, const Order &o)
{
    char details[32];
    if (o.type == DeviceType::PHONE)
    {
        snprintf(details, sizeof details, "IMEI %06d", o.info.imei);
    }
    else if (o.type == DeviceType::LAPTOP)
    {
        snprintf(details, sizeof details, "SN %s", o.info.serial);
    }
    else
    {
        snprintf(details, sizeof details, "%d inch", o.info.inches);
    }

    char price[16];
    moneyToText(o.price, price);

    os << "│ " << right << setw(3) << o.id
       << " │ " << left << setw(15) << o.client.name
       << " │ " << setw(10) << o.client.phone
       << " │ " << right << setfill('0') << setw(2) << o.date.day << '.'
       << setw(2) << o.date.month << '.' << setw(4) << o.date.year << setfill(' ')
       << " │ " << left << setw(6) << typeName(o.type)
       << " │ " << setw(14) << details
       << " │ " << right << setw(2) << o.priority
       << " │ " << left << setw(7) << statusName(o.status)
       << " │ " << right << setw(9) << price << " │";
    return os;
}

struct OrderNode
{
    Order data;
    OrderNode *prev;
    OrderNode *next;
};

struct OrderList
{
    OrderNode *head = nullptr;
    OrderNode *tail = nullptr;
    int size = 0;
};

OrderNode *listPushBack(OrderList &list, const Order &o)
{
    OrderNode *node = new OrderNode{o, list.tail, nullptr};
    if (list.tail != nullptr)
    {
        list.tail->next = node;
    }
    else
    {
        list.head = node;
    }
    list.tail = node;
    list.size++;
    return node;
}

OrderNode *findById(const OrderList &list, int id)
{
    for (OrderNode *p = list.head; p != nullptr; p = p->next)
    {
        if (p->data.id == id)
        {
            return p;
        }
    }
    return nullptr;
}

void listRemove(OrderList &list, OrderNode *node)
{
    if (node->prev != nullptr)
    {
        node->prev->next = node->next;
    }
    else
    {
        list.head = node->next;
    }

    if (node->next != nullptr)
    {
        node->next->prev = node->prev;
    }
    else
    {
        list.tail = node->prev;
    }

    delete node;
    list.size--;
}

void listReverse(OrderList &list)
{
    OrderNode *p = list.head;
    while (p != nullptr)
    {
        OrderNode *oldNext = p->next;
        p->next = p->prev;
        p->prev = oldNext;
        p = oldNext;
    }
    OrderNode *temp = list.head;
    list.head = list.tail;
    list.tail = temp;
}

void listClear(OrderList &list)
{
    while (list.head != nullptr)
    {
        OrderNode *temp = list.head;
        list.head = list.head->next;
        delete temp;
    }
    list.tail = nullptr;
    list.size = 0;
}

struct QNode
{
    Order *order;
    QNode *next;
};

void queuePush(QNode *&head, Order *o)
{
    QNode *node = new QNode{o, nullptr};
    if (head == nullptr || o->priority > head->order->priority)
    {
        node->next = head;
        head = node;
        return;
    }
    QNode *p = head;
    while (p->next != nullptr && p->next->order->priority >= o->priority)
    {
        p = p->next;
    }
    node->next = p->next;
    p->next = node;
}

Order *queuePop(QNode *&head)
{
    QNode *temp = head;
    Order *o = temp->order;
    head = head->next;
    delete temp;
    return o;
}

void queueRemove(QNode *&head, const Order *o)
{
    if (head == nullptr)
    {
        return;
    }
    if (head->order == o)
    {
        queuePop(head);
        return;
    }
    QNode *p = head;
    while (p->next != nullptr && p->next->order != o)
    {
        p = p->next;
    }
    if (p->next != nullptr)
    {
        QNode *temp = p->next;
        p->next = temp->next;
        delete temp;
    }
}

int queueSize(const QNode *head)
{
    int count = 0;
    for (const QNode *p = head; p != nullptr; p = p->next)
    {
        count++;
    }
    return count;
}

void queueClear(QNode *&head)
{
    while (head != nullptr)
    {
        queuePop(head);
    }
}

struct Master
{
    char name[24];
    int done;
    Money revenue;
    Master *next;
};

Master *ringBuild(char names[][24], int n)
{
    Master *first = nullptr;
    Master *last = nullptr;
    for (int i = 0; i < n; i++)
    {
        Master *m = new Master;
        strcpy(m->name, names[i]);
        m->done = 0;
        m->revenue = Money{0, 0};
        m->next = nullptr;
        if (first == nullptr)
        {
            first = m;
        }
        else
        {
            last->next = m;
        }
        last = m;
    }
    last->next = first;
    return first;
}

Master *ringFind(Master *start, const char *name)
{
    Master *p = start;
    do
    {
        if (strcmp(p->name, name) == 0)
        {
            return p;
        }
        p = p->next;
    }
    while (p != start);
    return nullptr;
}

void ringClear(Master *&start)
{
    if (start == nullptr)
    {
        return;
    }
    Master *p = start->next;
    while (p != start)
    {
        Master *temp = p;
        p = p->next;
        delete temp;
    }
    delete start;
    start = nullptr;
}

struct Action
{
    ActionType type;
    Order order;
    Action *next;
};

void actionPush(Action *&top, ActionType type, const Order &o)
{
    top = new Action{type, o, top};
}

bool actionPop(Action *&top, Action &out)
{
    if (top == nullptr)
    {
        return false;
    }
    Action *temp = top;
    out = *temp;
    top = top->next;
    delete temp;
    return true;
}

void actionClear(Action *&top)
{
    Action dummy;
    while (actionPop(top, dummy))
    {
    }
}

struct NumNode
{
    long long value;
    NumNode *next;
};

void numPush(NumNode *&top, long long value)
{
    top = new NumNode{value, top};
}

long long numPop(NumNode *&top)
{
    NumNode *temp = top;
    long long value = temp->value;
    top = top->next;
    delete temp;
    return value;
}

void numClear(NumNode *&top)
{
    while (top != nullptr)
    {
        numPop(top);
    }
}

bool parseAmount(const char *s, long long &kop)
{
    long long hrn = 0;
    int i = 0;
    while (isdigit((unsigned char)s[i]))
    {
        hrn = hrn * 10 + (s[i] - '0');
        i++;
    }
    if (i < 1 || i > 6)
    {
        return false;
    }

    int cents = 0;
    if (s[i] == '.')
    {
        i++;
        int digits = 0;
        while (isdigit((unsigned char)s[i]))
        {
            cents = cents * 10 + (s[i] - '0');
            digits++;
            i++;
        }
        if (digits < 1 || digits > 2)
        {
            return false;
        }
        if (digits == 1)
        {
            cents *= 10;
        }
    }
    if (s[i] != '\0')
    {
        return false;
    }
    kop = hrn * 100 + cents;
    return true;
}

bool evalRPN(const char *expr, Money &res)
{
    char buf[LINE_SIZE];
    strcpy(buf, expr);

    NumNode *stack = nullptr;
    int count = 0;
    bool ok = true;

    char *token = strtok(buf, " \t");
    if (token == nullptr)
    {
        cout << "Помилка у виразі: порожній вираз.\n";
        return false;
    }

    while (token != nullptr)
    {
        bool isOperation = strlen(token) == 1 && strchr("+-*", token[0]) != nullptr;

        if (isOperation)
        {
            if (count < 2)
            {
                cout << "Помилка у виразі: для операції «" << token << "» бракує чисел.\n";
                ok = false;
                break;
            }
            long long b = numPop(stack);
            long long a = numPop(stack);
            count -= 2;

            long long result;
            if (token[0] == '+')
            {
                result = a + b;
            }
            else if (token[0] == '-')
            {
                result = a - b;
            }
            else
            {
                if (b % 100 != 0 || b < 100 || b > 10000)
                {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                    ok = false;
                    break;
                }
                result = a * (b / 100);
            }

            if (result < 0)
            {
                cout << "Помилка у виразі: проміжний результат від'ємний.\n";
                ok = false;
                break;
            }
            if (result > MAX_KOP)
            {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                ok = false;
                break;
            }
            numPush(stack, result);
            count++;
        }
        else
        {
            long long value;
            if (!parseAmount(token, value))
            {
                cout << "Помилка у виразі: «" << token << "» не є числом або операцією.\n";
                ok = false;
                break;
            }
            if (value > MAX_KOP)
            {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                ok = false;
                break;
            }
            numPush(stack, value);
            count++;
        }
        token = strtok(nullptr, " \t");
    }

    if (ok && count != 1)
    {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << count << ", а має бути одне.\n";
        ok = false;
    }
    if (ok)
    {
        long long total = numPop(stack);
        if (total == 0)
        {
            cout << "Помилка у виразі: вартість має бути більшою за 0.00 грн.\n";
            ok = false;
        }
        else
        {
            res = fromKop(total);
        }
    }

    numClear(stack);
    return ok;
}

struct ServiceCenter
{
    OrderList journal;
    QNode *queue = nullptr;
    Master *nextMaster = nullptr;
    Action *actions = nullptr;
    int nextId = FIRST_ID;
};

bool readLine(const char *prompt, char *buf)
{
    cout << prompt;
    if (!cin.getline(buf, LINE_SIZE))
    {
        if (cin.eof())
        {
            cout << '\n';
            return false;
        }
        cin.clear();
        cin.ignore(100000, '\n');
    }
    int len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\r')
    {
        buf[len - 1] = '\0';
    }
    return true;
}

bool parseInt(const char *s, int &value)
{
    int i = 0;
    bool negative = false;
    if (s[0] == '-')
    {
        negative = true;
        i = 1;
    }
    int digits = 0;
    value = 0;
    while (isdigit((unsigned char)s[i]))
    {
        value = value * 10 + (s[i] - '0');
        digits++;
        i++;
    }
    if (digits < 1 || digits > 9 || s[i] != '\0')
    {
        return false;
    }
    if (negative)
    {
        value = -value;
    }
    return true;
}

bool isLatinWord(const char *s, int maxLen)
{
    int len = strlen(s);
    if (len < 1 || len > maxLen)
    {
        return false;
    }
    for (int i = 0; i < len; i++)
    {
        if (!isalpha((unsigned char)s[i]))
        {
            return false;
        }
    }
    return true;
}

bool isValidPhone(const char *s)
{
    if (strlen(s) != 10 || s[0] != '0')
    {
        return false;
    }
    for (int i = 0; i < 10; i++)
    {
        if (!isdigit((unsigned char)s[i]))
        {
            return false;
        }
    }
    return true;
}

bool isLeap(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int daysInMonth(int month, int year)
{
    const int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeap(year))
    {
        return 29;
    }
    return days[month - 1];
}

bool isDateFormat(const char *s)
{
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.')
    {
        return false;
    }
    for (int i = 0; i < 10; i++)
    {
        if (i != 2 && i != 5 && !isdigit((unsigned char)s[i]))
        {
            return false;
        }
    }
    return true;
}

bool isRealDate(const Date &d)
{
    if (d.year < 2000 || d.year > 2099)
    {
        return false;
    }
    if (d.month < 1 || d.month > 12)
    {
        return false;
    }
    return d.day >= 1 && d.day <= daysInMonth(d.month, d.year);
}

bool isValidSerial(const char *s)
{
    int len = strlen(s);
    if (len < 1 || len > 11)
    {
        return false;
    }
    for (int i = 0; i < len; i++)
    {
        if (!isupper((unsigned char)s[i]) && !isdigit((unsigned char)s[i]))
        {
            return false;
        }
    }
    return true;
}

bool readOrderId(int &id)
{
    char line[LINE_SIZE];
    if (!readLine("Номер замовлення: ", line))
    {
        return false;
    }
    if (!parseInt(line, id))
    {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return false;
    }
    return true;
}

bool readMasters(ServiceCenter &sc)
{
    char line[LINE_SIZE];
    int n;
    if (!readLine("Кількість майстрів (від 1 до 5): ", line))
    {
        return false;
    }
    if (!parseInt(line, n) || n < 1 || n > 5)
    {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5.\n";
        return false;
    }

    if (!readLine("Імена майстрів через пробіл: ", line))
    {
        return false;
    }
    char names[5][24];
    int count = 0;
    bool ok = true;
    for (char *token = strtok(line, " \t"); token != nullptr; token = strtok(nullptr, " \t"))
    {
        if (count >= n || !isLatinWord(token, 23))
        {
            ok = false;
            break;
        }
        strcpy(names[count], token);
        count++;
    }
    if (!ok || count != n)
    {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів.\n";
        return false;
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (strcmp(names[i], names[j]) == 0)
            {
                cout << "Помилка: імена майстрів не повинні повторюватися.\n";
                return false;
            }
        }
    }

    sc.nextMaster = ringBuild(names, n);
    return true;
}

void addOrder(ServiceCenter &sc)
{
    Order o = {};
    char line[LINE_SIZE];
    int value;

    if (!readLine("Ім'я клієнта: ", line))
    {
        return;
    }
    if (!isLatinWord(line, 15))
    {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return;
    }
    strcpy(o.client.name, line);

    if (!readLine("Телефон (10 цифр): ", line))
    {
        return;
    }
    if (!isValidPhone(line))
    {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return;
    }
    strcpy(o.client.phone, line);

    if (!readLine("Дата прийому (ДД.ММ.РРРР): ", line))
    {
        return;
    }
    if (!isDateFormat(line))
    {
        cout << "Помилка: дата має бути у форматі ДД.ММ.РРРР.\n";
        return;
    }
    o.date.day = (line[0] - '0') * 10 + (line[1] - '0');
    o.date.month = (line[3] - '0') * 10 + (line[4] - '0');
    o.date.year = (line[6] - '0') * 1000 + (line[7] - '0') * 100 + (line[8] - '0') * 10 + (line[9] - '0');
    if (!isRealDate(o.date))
    {
        cout << "Помилка: некоректна дата.\n";
        return;
    }

    if (!readLine("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ", line))
    {
        return;
    }
    if (!parseInt(line, value) || value < 1 || value > 3)
    {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";
        return;
    }
    o.type = static_cast<DeviceType>(value);

    if (o.type == DeviceType::PHONE)
    {
        if (!readLine("Останні 6 цифр IMEI: ", line))
        {
            return;
        }
        if (strlen(line) != 6 || !parseInt(line, value) || line[0] == '-')
        {
            cout << "Помилка: потрібно рівно 6 цифр.\n";
            return;
        }
        o.info.imei = value;
    }
    else if (o.type == DeviceType::LAPTOP)
    {
        if (!readLine("Серійний номер: ", line))
        {
            return;
        }
        if (!isValidSerial(line))
        {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр.\n";
            return;
        }
        strcpy(o.info.serial, line);
    }
    else
    {
        if (!readLine("Діагональ (дюймів): ", line))
        {
            return;
        }
        if (!parseInt(line, value) || value < 19 || value > 100)
        {
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100.\n";
            return;
        }
        o.info.inches = value;
    }

    if (!readLine("Опис несправності: ", line))
    {
        return;
    }
    int len = strlen(line);
    if (len < 1 || len > 80)
    {
        cout << "Помилка: опис має містити від 1 до 80 байтів (до 80 латинських або 40 кириличних літер).\n";
        return;
    }
    strcpy(o.problem, line);

    if (!readLine("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ", line))
    {
        return;
    }
    if (!parseInt(line, value) || value < 1 || value > 3)
    {
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return;
    }
    o.priority = value;

    if (!readLine("Вартість (обернений польський запис): ", line))
    {
        return;
    }
    if (!evalRPN(line, o.price))
    {
        return;
    }

    o.id = sc.nextId++;
    o.status = Status::WAITING;
    o.master[0] = '\0';

    OrderNode *node = listPushBack(sc.journal, o);
    queuePush(sc.queue, &node->data);
    actionPush(sc.actions, ActionType::ADD, o);

    cout << "Замовлення №" << o.id << " додано: вартість " << o.price
         << " грн, у черзі на ремонт: " << queueSize(sc.queue) << ".\n";
}

void showJournal(const ServiceCenter &sc)
{
    if (sc.journal.size == 0)
    {
        cout << "Журнал порожній.\n";
        return;
    }
    const char *border =
        "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    cout << border;
    cout << "│   № │ Клієнт          │ Телефон    │ Дата       │ Тип    │ Деталі         │ Пр │ Статус  │  Вартість │\n";
    cout << border;
    for (OrderNode *p = sc.journal.head; p != nullptr; p = p->next)
    {
        cout << p->data << '\n';
    }
    cout << border;
    cout << "Усього замовлень: " << sc.journal.size
         << ", у черзі на ремонт: " << queueSize(sc.queue) << '\n';
}

void assignOrder(ServiceCenter &sc)
{
    if (sc.queue == nullptr)
    {
        cout << "Черга на ремонт порожня.\n";
        return;
    }
    Order *o = queuePop(sc.queue);
    Master *m = sc.nextMaster;
    sc.nextMaster = m->next;

    o->status = Status::REPAIR;
    strcpy(o->master, m->name);

    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority
         << ") передано майстру " << m->name << ".\n";
    cout << "Несправність: " << o->problem << '\n';
    cout << "У черзі залишилось: " << queueSize(sc.queue) << '\n';
}

void completeOrder(ServiceCenter &sc)
{
    int id;
    if (!readOrderId(id))
    {
        return;
    }

    OrderNode *node = findById(sc.journal, id);
    if (node == nullptr)
    {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    Order &o = node->data;
    if (o.status == Status::WAITING)
    {
        cout << "Замовлення №" << id << " ще не передано майстру.\n";
        return;
    }
    if (o.status == Status::DONE)
    {
        cout << "Замовлення №" << id << " уже завершено.\n";
        return;
    }

    o.status = Status::DONE;
    Master *m = ringFind(sc.nextMaster, o.master);
    m->done++;
    m->revenue = m->revenue + o.price;

    cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name
         << ": виконано " << m->done << ", виручка " << m->revenue << " грн.\n";
}

void removeOrder(ServiceCenter &sc)
{
    int id;
    if (!readOrderId(id))
    {
        return;
    }

    OrderNode *node = findById(sc.journal, id);
    if (node == nullptr)
    {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    if (node->data.status != Status::WAITING)
    {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return;
    }

    actionPush(sc.actions, ActionType::REMOVE, node->data);
    queueRemove(sc.queue, &node->data);
    listRemove(sc.journal, node);

    cout << "Замовлення №" << id << " видалено. У журналі: " << sc.journal.size
         << ", у черзі: " << queueSize(sc.queue) << ".\n";
}

void undoAction(ServiceCenter &sc)
{
    Action action;
    if (!actionPop(sc.actions, action))
    {
        cout << "Немає дій для скасування.\n";
        return;
    }
    int id = action.order.id;

    if (action.type == ActionType::ADD)
    {
        OrderNode *node = findById(sc.journal, id);
        if (node == nullptr)
        {
            cout << "Замовлення №" << id << " уже немає в журналі.\n";
        }
        else if (node->data.status != Status::WAITING)
        {
            cout << "Додавання замовлення №" << id
                 << " скасувати неможливо: його вже передано майстру.\n";
        }
        else
        {
            queueRemove(sc.queue, &node->data);
            listRemove(sc.journal, node);
            cout << "Скасовано додавання замовлення №" << id
                 << ": його вилучено з журналу і черги.\n";
        }
    }
    else
    {
        OrderNode *node = listPushBack(sc.journal, action.order);
        queuePush(sc.queue, &node->data);
        cout << "Скасовано видалення замовлення №" << id
             << ": його повернуто в кінець журналу і в чергу.\n";
    }
}

Money revenue(const OrderNode *p)
{
    if (p == nullptr)
    {
        return Money{0, 0};
    }
    Money rest = revenue(p->next);
    if (p->data.status == Status::DONE)
    {
        return p->data.price + rest;
    }
    return rest;
}

bool goesBefore(const Order *a, const Order *b)
{
    if (b->price < a->price)
    {
        return true;
    }
    if (a->price < b->price)
    {
        return false;
    }
    return a->id < b->id;
}

void selectionSort(const Order **arr, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int best = i;
        for (int j = i + 1; j < n; j++)
        {
            if (goesBefore(arr[j], arr[best]))
            {
                best = j;
            }
        }
        const Order *temp = arr[i];
        arr[i] = arr[best];
        arr[best] = temp;
    }
}

void showReport(const ServiceCenter &sc)
{
    int n = sc.journal.size;
    if (n == 0)
    {
        cout << "Журнал порожній.\n";
    }
    else
    {
        const Order **arr = new const Order *[n];
        int i = 0;
        for (OrderNode *p = sc.journal.head; p != nullptr; p = p->next)
        {
            arr[i++] = &p->data;
        }

        selectionSort(arr, n);

        cout << "Замовлення за вартістю:\n";
        for (i = 0; i < n; i++)
        {
            char price[16];
            moneyToText(arr[i]->price, price);
            cout << "  №" << arr[i]->id << right << setw(11) << price
                 << " грн  " << statusName(arr[i]->status) << '\n';
        }
        cout << "Різниця між найдорожчим і найдешевшим: "
             << arr[0]->price - arr[n - 1]->price << " грн\n";
        cout << "Виручка за завершеними ремонтами: " << revenue(sc.journal.head) << " грн\n";

        delete[] arr;
    }

    cout << "Майстри, починаючи з наступного в черзі:\n";
    Master *m = sc.nextMaster;
    do
    {
        cout << "  " << left << setw(13) << m->name << "виконано: " << m->done
             << ", виручка: " << m->revenue << " грн\n";
        m = m->next;
    }
    while (m != sc.nextMaster);
}

void reverseJournal(ServiceCenter &sc)
{
    if (sc.journal.size == 0)
    {
        cout << "Журнал порожній.\n";
        return;
    }
    listReverse(sc.journal);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << sc.journal.head->data.id
         << ", останнім №" << sc.journal.tail->data.id << ".\n";
}

void showMenu()
{
    cout << "\n=== Сервісний центр ===\n"
         << "1. Додати замовлення\n"
         << "2. Журнал замовлень\n"
         << "3. Видати замовлення майстру\n"
         << "4. Завершити ремонт\n"
         << "5. Видалити замовлення\n"
         << "6. Скасувати останню дію\n"
         << "7. Звіт\n"
         << "8. Розвернути журнал\n"
         << "0. Вийти\n";
}

void freeAll(ServiceCenter &sc)
{
    queueClear(sc.queue);
    listClear(sc.journal);
    actionClear(sc.actions);
    ringClear(sc.nextMaster);
}

int main()
{
    ServiceCenter sc;
    if (!readMasters(sc))
    {
        return 0;
    }

    char line[LINE_SIZE];
    while (true)
    {
        showMenu();
        if (!readLine("Ваш вибір: ", line))
        {
            break;
        }

        int choice;
        if (!parseInt(line, choice))
        {
            cout << "Помилка: введіть номер пункту меню.\n";
            continue;
        }
        if (choice == 0)
        {
            break;
        }

        switch (choice)
        {
            case 1:
                addOrder(sc);
                break;
            case 2:
                showJournal(sc);
                break;
            case 3:
                assignOrder(sc);
                break;
            case 4:
                completeOrder(sc);
                break;
            case 5:
                removeOrder(sc);
                break;
            case 6:
                undoAction(sc);
                break;
            case 7:
                showReport(sc);
                break;
            case 8:
                reverseJournal(sc);
                break;
            default:
                cout << "Помилка: пункту " << choice << " немає в меню.\n";
        }
    }

    freeAll(sc);
    return 0;
}