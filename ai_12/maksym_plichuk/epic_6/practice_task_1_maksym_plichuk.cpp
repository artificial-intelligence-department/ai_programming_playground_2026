#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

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
enum class ActionKind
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

struct OrderNode
{
    Order order;
    OrderNode *prev;
    OrderNode *next;
};
struct OrderList
{
    OrderNode *head;
    OrderNode *tail;
    int size;
};

struct QNode
{
    Order *ord;
    QNode *next;
};
struct PQueue
{
    QNode *head;
    int size;
};

struct Master
{
    char name[24];
    int done;
    Money revenue;
    Master *next;
};

struct Action
{
    ActionKind kind;
    Order order;
    Action *next;
};
struct ActionStack
{
    Action *top;
};

const char *statusName(Status s)
{
    switch (s)
    {
    case Status::WAITING:
        return "WAITING";
    case Status::REPAIR:
        return "REPAIR";
    default:
        return "DONE";
    }
}
const char *typeName(DeviceType t)
{
    switch (t)
    {
    case DeviceType::PHONE:
        return "PHONE";
    case DeviceType::LAPTOP:
        return "LAPTOP";
    default:
        return "TV";
    }
}

int toKop(const Money &m)
{
    return m.hrn * 100 + m.kop;
}
Money toMoney(int total)
{
    Money m;
    m.hrn = total / 100;
    m.kop = total % 100;
    return m;
}

Money operator+(const Money &a, const Money &b)
{
    return toMoney(toKop(a) + toKop(b));
}
Money operator-(const Money &a, const Money &b)
{
    return toMoney(toKop(a) - toKop(b));
}
Money operator*(const Money &a, int multiplier)
{
    return toMoney(toKop(a) * multiplier);
}
bool operator<(const Money &a, const Money &b)
{
    return toKop(a) < toKop(b);
}
ostream &operator<<(ostream &os, const Money &m)
{
    char buf[24];
    snprintf(buf, sizeof(buf), "%d.%02d", m.hrn, m.kop);
    return os << buf;
}

ostream &operator<<(ostream &os, const Order &o)
{
    char detail[32];
    char date[16];
    char priceStr[16];
    char buf[256];

    switch (o.type)
    {
    case DeviceType::PHONE:
        snprintf(detail, sizeof(detail), "IMEI %06d", o.info.imei);
        break;

    case DeviceType::LAPTOP:
        snprintf(detail, sizeof(detail), "SN %s", o.info.serial);
        break;

    case DeviceType::TV:
        snprintf(detail, sizeof(detail), "%d inch", o.info.inches);
        break;
    }
    snprintf(date, sizeof(date), "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);
    snprintf(priceStr, sizeof(priceStr), "%d.%02d", o.price.hrn, o.price.kop);
    snprintf(buf, sizeof(buf), "| %3d | %-15s | %-10s | %-10s | %-6s | %-14s | %2d | %-7s | %9s |", o.id, o.client.name, o.client.phone, date, typeName(o.type), detail, o.priority, statusName(o.status), priceStr);
    return os << buf;
}

bool readLine(const char *prompt, char *buff, int size)
{
    cout << prompt;

    if (!cin.getline(buff, size))
    {
        if (cin.eof())
        {
            return false;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: введений рядок задовгий." << endl;
        return false;
    }
    return true;
}

bool readInt(const char *str, int &value)
{
    int res = 0;
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (!isdigit(str[i]))
        {
            return false;
        }
        int digit = str[i] - '0';
        res = res * 10 + digit;
    }
    value = res;
    return true;
}

bool parseDate(char *input, Date &date)
{
    if (strlen(input) != 10 || input[2] != '.' || input[5] != '.')
    {
        return false;
    }

    for (int i = 0; i < 10; i++)
    {
        if (i == 2 || i == 5)
        {
            continue;
        }
        if (!isdigit(input[i]))
        {
            return false;
        }
    }

    int day = (input[0] - '0') * 10 + (input[1] - '0');
    int month = (input[3] - '0') * 10 + (input[4] - '0');
    int year = (input[6] - '0') * 1000 + (input[7] - '0') * 100 + (input[8] - '0') * 10 + (input[9] - '0');

    if (year < 2000 || year > 2099 || month < 1 || month > 12)
    {
        return false;
    }

    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    bool leapYear = (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);

    if (leapYear)
    {
        daysInMonth[1] = 29;
    }

    if (day < 1 || day > daysInMonth[month - 1])
    {
        return false;
    }

    date.day = day;
    date.month = month;
    date.year = year;
    return true;
}

bool validName(const char *name)
{
    int len = strlen(name);
    if (len < 1 || len > 15)
    {
        return false;
    }
    for (int i = 0; i < len; i++)
    {
        if (!((name[i] >= 'A' && name[i] <= 'Z') || (name[i] >= 'a' && name[i] <= 'z')))
            return false;
    }
    return true;
}

bool validPhone(const char *phone)
{
    if (strlen(phone) != 10 || phone[0] != '0')
    {
        return false;
    }
    for (int i = 0; i < 10; i++)
    {
        if (!isdigit((phone[i])))
            return false;
    }
    return true;
}
bool validSerial(const char *serial)
{
    int len = strlen(serial);
    if (len < 1 || len > 11)
        return false;

    for (int i = 0; i < len; i++)
    {
        if (!(serial[i] >= 'A' && serial[i] <= 'Z') && !(serial[i] >= '0' && serial[i] <= '9'))
            return false;
    }
    return true;
}

struct NumNode
{
    Money val;
    NumNode *next;
};

void pushMoney(NumNode *&top, Money value)
{
    NumNode *newNode = new NumNode;
    newNode->val = value;
    newNode->next = top;
    top = newNode;
}

bool popMoney(NumNode *&top, Money &value)
{
    if (top == nullptr)
    {
        return false;
    }
    NumNode *tmp = top;
    value = top->val;
    top = top->next;
    delete tmp;
    return true;
}

void clearMoneyStack(NumNode *&top)
{
    Money val;
    while (popMoney(top, val))
    {
    }
}

bool parseMoneyToken(const char *token, Money &val)
{
    if (token == nullptr || token[0] == '\0')
        return false;

    int dotIndex = -1;
    int len = strlen(token);

    for (int i = 0; i < len; i++)
    {
        if (token[i] == '.')
        {
            if (dotIndex != -1)
            {
                cout << "Помилка, неправильно введене число" << endl;
                return false;
            }
            dotIndex = i;
        }
        else if (!isdigit(token[i]))
        {
            cout << "Помилка, неправильно введене число" << endl;
            return false;
        }
    }

    int beforeDot = (dotIndex == -1) ? len : dotIndex;
    int afterDigits = (dotIndex == -1) ? 0 : (len - dotIndex - 1);

    if (beforeDot > 6)
    {
        cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
        return false;
    }
    if (beforeDot < 1)
    {
        cout << "Помилка, неправильно введене число" << endl;
        return false;
    }

    if (dotIndex != -1 && (afterDigits < 1 || afterDigits > 2))
    {
        cout << "Помилка, неправильно введена дробова частина" << endl;
        return false;
    }

    int hrn = 0;
    for (int i = 0; i < beforeDot; i++)
    {
        hrn = hrn * 10 + (token[i] - '0');
    }

    int kop = 0;
    if (afterDigits == 1)
    {
        kop = (token[dotIndex + 1] - '0') * 10;
    }
    else if (afterDigits == 2)
    {
        kop = (token[dotIndex + 1] - '0') * 10 + (token[dotIndex + 2] - '0');
    }

    val.hrn = hrn;
    val.kop = kop;

    if (toKop(val) > 10000000)
    {
        cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
        return false;
    }

    return true;
}

bool evalRPN(const char *expr, Money &res)
{

    if (expr == nullptr || strlen(expr) >= 256)
    {
        cout << "Помилка у виразі: порожній або задовгий вираз." << endl;
        return false;
    }

    NumNode *top = nullptr;
    char buff[256];
    strcpy(buff, expr);

    char *token = strtok(buff, " ");
    if (token == nullptr)
    {
        cout << "Помилка у виразі: порожній вираз." << endl;
        return false;
    }

    while (token != nullptr)
    {
        if (strlen(token) == 1 && (token[0] == '+' || token[0] == '-' || token[0] == '*'))
        {
            Money right, left;
            char op = token[0];

            if (!popMoney(top, right) || !popMoney(top, left))
            {
                cout << "Помилка у виразі: для операції '" << op << "' бракує чисел." << endl;
                clearMoneyStack(top);
                return false;
            }

            Money stepRes{0, 0};
            if (op == '+')
            {
                if (toKop(left) + toKop(right) > 10000000)
                {
                    cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                    clearMoneyStack(top);
                    return false;
                }
                stepRes = left + right;
            }
            else if (op == '-')
            {
                if (toKop(left) < toKop(right))
                {
                    cout << "Помилка у виразі: проміжний результат від'ємний." << endl;
                    clearMoneyStack(top);
                    return false;
                }
                stepRes = left - right;
            }
            else if (op == '*')
            {
                if (right.kop != 0 || right.hrn < 1 || right.hrn > 100)
                {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100." << endl;
                    clearMoneyStack(top);
                    return false;
                }
                int leftKop = toKop(left);
                if (leftKop > 10000000 / right.hrn)
                {
                    cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                    clearMoneyStack(top);
                    return false;
                }
                stepRes = left * right.hrn;
            }

            pushMoney(top, stepRes);
        }
        else
        {
            Money val;
            if (!parseMoneyToken(token, val))
            {
                clearMoneyStack(top);
                return false;
            }
            pushMoney(top, val);
        }

        token = strtok(nullptr, " ");
    }

    Money finalRes;
    popMoney(top, finalRes);

    if (top != nullptr)
    {
        int leftCount = 1;
        Money extra;
        while (popMoney(top, extra))
        {
            leftCount++;
        }
        cout << "Помилка у виразі: у стеку залишилось чисел: " << leftCount << ", а має бути одне." << endl;
        return false;
    }

    if (toKop(finalRes) <= 0)
    {
        cout << "Помилка у виразі: кінцевий результат має бути більшим за 0.00 грн." << endl;
        return false;
    }

    res = finalRes;
    return true;
}

bool inputOrder(Order &order)
{
    char buffer[256];

    if (!readLine("Ім'я клієнта: ", order.client.name, sizeof(order.client.name)))
    {
        return false;
    }
    if (!validName(order.client.name))
    {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
        return false;
    }

    if (!readLine("Телефон (10 цифр, починається з 0): ", buffer, sizeof(buffer)))
    {
        return false;
    }
    if (!validPhone(buffer))
    {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
        return false;
    }
    strcpy(order.client.phone, buffer);

    if (!readLine("Дата прийому (ДД.ММ.РРРР): ", buffer, sizeof(buffer)))
    {
        return false;
    }

    if (!parseDate(buffer, order.date))
    {
        cout << "Помилка: некоректна дата.\n";
        return false;
    }

    if (!readLine("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ", buffer, sizeof(buffer)))
    {
        return false;
    }
    int type = 0;
    if (!readInt(buffer, type) || type < 1 || type > 3)
    {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3." << endl;
        return false;
    }
    order.type = (DeviceType)(type);

    if (order.type == DeviceType::PHONE)
    {
        if (!readLine("Останні 6 цифр IMEI: ", buffer, sizeof(buffer)))
        {
            return false;
        }
        if (strlen(buffer) != 6)
        {
            cout << "Потрібно рівно 6 цифр." << endl;
            return false;
        }

        bool digits = true;
        for (int i = 0; i < 6; i++)
        {
            if (!isdigit(buffer[i]))
                digits = false;
        }

        if (!digits)
        {
            cout << "IMEI має містити лише цифри." << endl;
            return false;
        }

        int imei = 0;
        for (int i = 0; i < 6; i++)
        {
            imei = imei * 10 + buffer[i] - '0';
        }
        order.info.imei = imei;
    }
    else if (order.type == DeviceType::LAPTOP)
    {
        if (!readLine("Серійний номер (1-11 великих латинських літер/цифр): ", order.info.serial, sizeof(order.info.serial)))
            return false;
        if (!validSerial(order.info.serial))
        {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр." << endl;
            return false;
        }
    }
    else
    {
        int inches = 0;
        if (!readLine("Діагональ телевізора (19-100): ", buffer, sizeof(buffer)))
        {
            return false;
        }
        if (!readInt(buffer, inches) || inches < 19 || inches > 100)
        {
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100." << endl;
            return false;
        }
        order.info.inches = inches;
    }

    if (!readLine("Опис несправності (1-80 символів): ", order.problem, sizeof(order.problem)))
    {
        return false;
    }
    if (order.problem[0] == '\0')
    {
        cout << "Помилка: опис несправності не може бути порожнім." << endl;
        return false;
    }

    int priority;

    if (!readLine("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ", buffer, sizeof(buffer)))
    {
        return false;
    }
    if (!readInt(buffer, priority) || priority < 1 || priority > 3)
    {
        cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl;
        return false;
    }

    order.priority = priority;

    if (!readLine("Вартість (обернений польський запис): ", buffer, sizeof(buffer)))
    {
        return false;
    }
    if (!evalRPN(buffer, order.price))
    {
        return false;
    }

    return true;
}

OrderNode *appendOrder(OrderList &list, const Order &order)
{
    OrderNode *newOrder = new OrderNode;

    newOrder->order = order;
    newOrder->next = nullptr;
    newOrder->prev = list.tail;

    if (list.size == 0)
    {
        list.head = newOrder;
    }
    else
    {
        list.tail->next = newOrder;
    }

    list.tail = newOrder;
    list.size++;
    return newOrder;
}

OrderNode *findById(const OrderList &list, int id)
{
    for (OrderNode *p = list.head; p != nullptr; p = p->next)
    {
        if (p->order.id == id)
        {
            return p;
        }
    }
    return nullptr;
}

void removeFromJournal(OrderList &list, OrderNode *node)
{

    if (node->next == nullptr && node->prev == nullptr)
    {
        list.head = nullptr;
        list.tail = nullptr;
    }
    else if (node->next == nullptr && node->prev != nullptr)
    {
        list.tail = node->prev;
        node->prev->next = nullptr;
    }
    else if (node->next != nullptr && node->prev == nullptr)
    {
        list.head = node->next;
        node->next->prev = nullptr;
    }
    else
    {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }
    delete node;
    list.size--;
}

void reverseJournal(OrderList &list)
{
    OrderNode *current = list.head;
    while (current != nullptr)
    {
        OrderNode *temp = current->next;
        current->next = current->prev;
        current->prev = temp;
        current = temp;
    }

    OrderNode *temp = list.head;
    list.head = list.tail;
    list.tail = temp;
}

void clearJournal(OrderList &list)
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


void enqueue(PQueue &queue, Order *order)
{
    QNode *qnode = new QNode;
    qnode->ord = order;
    qnode->next = nullptr;

    if (queue.size == 0)
    {
        queue.head = qnode;
        queue.size++;
        return;
    }
    if (order->priority > queue.head->ord->priority)
    {
        qnode->next = queue.head;
        queue.head = qnode;
        queue.size++;
        return;
    }

    QNode *p = queue.head;

    while (p->next != nullptr && p->next->ord->priority >= order->priority)
    {
        p = p->next;
    }

    qnode->next = p->next;
    p->next = qnode;

    queue.size++;
}

Order *dequeue(PQueue &queue)
{
    if (queue.size == 0)
    {
        return nullptr;
    }
    QNode *tmp = queue.head;
    Order *order = tmp->ord;
    queue.head = tmp->next;

    delete tmp;
    queue.size--;
    return order;
}

bool removeFromQueue(PQueue &queue, int id)
{
    if (queue.size == 0)
    {
        return false;
    }
    QNode *prev = nullptr;
    QNode *cur = queue.head;
    while (cur != nullptr)
    {
        if (cur->ord->id == id)
        {
            if (prev == nullptr)
            {
                queue.head = cur->next;
            }
            else
            {
                prev->next = cur->next;
            }

            delete cur;
            queue.size--;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

void clearQueue(PQueue &queue)
{
    while (queue.head != nullptr)
    {
        QNode *temp = queue.head;
        queue.head = queue.head->next;
        delete temp;
    }
    queue.size = 0;
}


void clearMasters(Master *&head)
{
    if (head == nullptr)
        return;

    Master *current = head->next;
    while (current != head)
    {
        Master *temp = current;
        current = current->next;
        delete temp;
    }

    delete head;
    head = nullptr;
}

bool createMasters(int expectedCount, const char *names, Master *&head)
{
    char buff[256];
    if (strlen(names) >= sizeof(buff))
    {
        cout << "Помилка: рядок з іменами майстрів задовгий." << endl;
        return false;
    }

    strcpy(buff, names);
    Master *tail = nullptr;
    int count = 0;
    char *token = strtok(buff, " \t");

    while (token != nullptr)
    {
        int len = strlen(token);
        if (len < 1 || len > 23)
        {
            cout << "Помилка: кількість імен має дорівнювати " << expectedCount << ", кожне ім'я з латинських літер, до 23 символів." << endl;
            if (tail != nullptr)
                tail->next = head;
            clearMasters(head);
            return false;
        }

        for (int i = 0; i < len; i++)
        {
            if (!((token[i] >= 'A' && token[i] <= 'Z') || (token[i] >= 'a' && token[i] <= 'z')))
            {
                cout << "Помилка: кількість імен має дорівнювати " << expectedCount << ", кожне ім'я з латинських літер, до 23 символів." << endl;
                if (tail != nullptr)
                    tail->next = head;
                clearMasters(head);
                return false;
            }
        }

        for (Master *p = head; p != nullptr; p = p->next)
        {
            if (strcmp(p->name, token) == 0)
            {
                cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
                if (tail != nullptr)
                    tail->next = head;
                clearMasters(head);
                return false;
            }
        }

        Master *node = new Master;
        strcpy(node->name, token);
        node->done = 0;
        node->revenue = {0, 0};
        node->next = nullptr;

        if (head == nullptr)
            head = node;
        else
            tail->next = node;

        tail = node;
        count++;
        token = strtok(nullptr, " \t");
    }

    if (count != expectedCount)
    {
        cout << "Помилка: кількість імен має дорівнювати " << expectedCount << ", кожне ім'я з латинських літер, до 23 символів." << endl;
        if (tail != nullptr)
            tail->next = head;
        clearMasters(head);
        return false;
    }

    tail->next = head;
    return true;
}

Master *getNextMaster(Master *&current)
{
    if (current == nullptr)
    {
        return nullptr;
    }
    Master *result = current;
    current = current->next;
    return result;
}
Master *findMaster(Master *head, const char *name)
{
    if (head == nullptr)
    {
        return nullptr;
    }
    Master *curr = head;
    do
    {
        if (strcmp(curr->name, name) == 0)
        {
            return curr;
        }
        curr = curr->next;

    } while (curr != head);
    return nullptr;
}

void pushAction(ActionStack &history, ActionKind kind, const Order &order)
{
    Action *node = new Action;
    node->kind = kind;
    node->order = order;
    node->next = history.top;
    history.top = node;
}

bool popAction(ActionStack &history, ActionKind &kind, Order &order)
{
    if (history.top == nullptr)
        return false;

    Action *tmp = history.top;
    kind = tmp->kind;
    order = tmp->order;
    history.top = tmp->next;
    delete tmp;
    return true;
}
void clearHistory(ActionStack &history)
{
    ActionKind kind;
    Order order;
    while (popAction(history, kind, order))
    {
    }
}



void addOrder(OrderList &journal, PQueue &queue, ActionStack &history, int &nextId)
{
    Order order{};
    if (!inputOrder(order))
    {
        return;
    }

    order.id = nextId++;
    order.status = Status::WAITING;
    order.master[0] = '\0';

    OrderNode *node = appendOrder(journal, order);
    enqueue(queue, &node->order);
    pushAction(history, ActionKind::ADD, order);

    cout << "Замовлення №" << order.id << " додано: вартість " << order.price << " грн, у черзі на ремонт: " << queue.size << "." << endl;
}

void showJournal(const OrderList &journal, const PQueue &queue)
{
    if (journal.size == 0)
    {
        cout << "Журнал порожній." << endl;
        return;
    }

    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+" << endl;
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |" << endl;
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+" << endl;

    for (OrderNode *p = journal.head; p != nullptr; p = p->next)
        cout << p->order << endl;

    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+" << endl;
    cout << "Усього замовлень: " << journal.size << ", у черзі на ремонт: " << queue.size  << endl;
}

void assignOrder(PQueue &queue, Master *&currentMaster)
{

    if (queue.size == 0)
    {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }

    Order *order = dequeue(queue);
    Master *master = getNextMaster(currentMaster);

    order->status = Status::REPAIR;
    strcpy(order->master, master->name);

    cout << "Замовлення №" << order->id << " (пріоритет " << order->priority << ") передано майстру " << master->name << "." << endl;
    cout << "Несправність: " << order->problem  << endl;
    cout << "У черзі залишилось: " << queue.size  << endl;
}

void finishRepair(OrderList &journal, Master *mastersHead)
{
    char buf[64];
    if (!readLine("Номер замовлення: ", buf, sizeof(buf)))
        return;

    int id = 0;
    if (!readInt(buf, id))
    {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }

    OrderNode *o = findById(journal, id);
    if (o == nullptr)
    {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }

    if (o->order.status == Status::WAITING)
    {
        cout << "Замовлення №" << id << " ще не передано майстру." << endl;
        return;
    }

    if (o->order.status == Status::DONE)
    {
        cout << "Замовлення №" << id << " уже завершено." << endl;
        return;
    }

    o->order.status = Status::DONE;
    Master *m = findMaster(mastersHead, o->order.master);

    if (m != nullptr)
    {
        m->done++;
        m->revenue = m->revenue + o->order.price;
        cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name << ": виконано " << m->done << ", виручка " << m->revenue << " грн." << endl;
    }
}

void deleteOrder(OrderList &journal, PQueue &queue, ActionStack &history)
{
    char buf[64];
    if (!readLine("Номер замовлення: ", buf, sizeof(buf)))
        return;

    int id = 0;
    if (!readInt(buf, id))
    {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }

    OrderNode *o = findById(journal, id);
    if (o == nullptr)
    {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }

    if (o->order.status != Status::WAITING)
    {
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }
    pushAction(history, ActionKind::REMOVE, o->order);
    removeFromQueue(queue, id);
    removeFromJournal(journal, o);

    cout << "Замовлення №" << id << " видалено. У журналі: " << journal.size << ", у черзі: " << queue.size << "." << endl;
}

void undoLastAction(OrderList &journal, PQueue &queue, ActionStack &history)
{
    ActionKind kind;
    Order savedOrder;

    if (!popAction(history, kind, savedOrder))
    {
        cout << "Немає дій для скасування." << endl;
        return;
    }

    if (kind == ActionKind::ADD)
    {
        OrderNode *node = findById(journal, savedOrder.id);
        if (node == nullptr || node->order.status != Status::WAITING)
        {
            cout << "Додавання замовлення №" << savedOrder.id << " скасувати неможливо: його вже передано майстру." << endl;
            return;
        }

        removeFromQueue(queue, savedOrder.id);
        removeFromJournal(journal, node);
        cout << "Скасовано додавання замовлення №" << savedOrder.id << ": його вилучено з журналу та черги." << endl;
    }
    else
    {
        savedOrder.status = Status::WAITING;
        savedOrder.master[0] = '\0';

        OrderNode *restoredNode = appendOrder(journal, savedOrder);
        enqueue(queue, &restoredNode->order);

        cout << "Скасовано видалення замовлення №" << savedOrder.id << ": його повернуто в кінець журналу і в чергу." << endl;
    }
}


bool orderPriceBefore(const Order *a, const Order *b)
{
    if (a->price < b->price)
        return false;
    if (b->price < a->price)
        return true;
    return a->id < b->id;
}

void sortOrdersByPrice(Order **arr, int size)
{
    for (int i = 1; i < size; i++)
    {
        Order *key = arr[i];
        int j = i - 1;
        while (j >= 0 && orderPriceBefore(key, arr[j]))
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

Money revenue(const OrderNode *p)
{
    if (p == nullptr)
        return {0, 0};

    Money rest = revenue(p->next);
    if (p->order.status == Status::DONE)
        return p->order.price + rest;
    return rest;
}

void showReport(const OrderList &journal, Master *mastersHead, Master *nextMaster)
{
    cout << "Замовлення за вартістю:" << endl;

    if (journal.size > 0)
    {
        int count = journal.size;
        Order **arr = new Order *[count];

        int idx = 0;
        for (OrderNode *p = journal.head; p != nullptr; p = p->next)
            arr[idx++] = &p->order;

        sortOrdersByPrice(arr, count);

        for (int i = 0; i < count; i++)
        {
            cout << "  №" << arr[i]->id << "  " << setw(9) << arr[i]->price << " грн  " << statusName(arr[i]->status) << endl;
        }

        Money diff = arr[0]->price - arr[count - 1]->price;
        cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн" << endl;

        delete[] arr;
    }
    else
    {
        cout << "  Журнал порожній." << endl;
        cout << "Різниця між найдорожчим і найдешевшим: 0.00 грн" << endl;
    }

    Money totalRev = revenue(journal.head);
    cout << "Виручка за завершеними ремонтами: " << totalRev << " грн" << endl;

    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    if (mastersHead != nullptr)
    {
        Master *start = (nextMaster != nullptr) ? nextMaster : mastersHead;
        Master *curr = start;
        do
        {
            cout << "  " << left << setw(12) << curr->name << right << " виконано: " << curr->done << ", виручка: " << curr->revenue << " грн" << endl;
            curr = curr->next;
        } while (curr != start);
    }
}

void reverseJournalMenu(OrderList &journal)
{
    if (journal.size == 0)
    {
        cout << "Журнал порожній." << endl;
        return;
    }

    reverseJournal(journal);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << journal.head->order.id << ", останнім №" << journal.tail->order.id << "." << endl;
}

int main()
{
    OrderList journal{nullptr, nullptr, 0};
    PQueue queue{nullptr, 0};
    ActionStack history{nullptr};
    Master *mastersHead = nullptr;
    Master *nextMaster = nullptr;
    int nextId = 101;

    char buf[256];
    int mastersCount = 0;

    if (!readLine("Кількість майстрів (від 1 до 5): ", buf, sizeof(buf)))
    {
        return 0;
    }
    if (!readInt(buf, mastersCount) || mastersCount < 1 || mastersCount > 5)
    {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5." << endl;
        return 0;
    }

    if (!readLine("Імена майстрів через пробіл: ", buf, sizeof(buf)))
        return 0;
    if (!createMasters(mastersCount, buf, mastersHead))
        return 0;

    nextMaster = mastersHead;

    while (true)
    {
        cout << "\n========= СЕРВІСНИЙ ЦЕНТР ==========" << endl;
        cout << "1. Додати замовлення" << endl;
        cout << "2. Журнал замовлень" << endl;
        cout << "3. Видати замовлення майстру" << endl;
        cout << "4. Завершити ремонт" << endl;
        cout << "5. Видалити замовлення" << endl;
        cout << "6. Скасувати останню дію" << endl;
        cout << "7. Звіт" << endl;
        cout << "8. Розвернути журнал" << endl;
        cout << "0. Вийти" << endl;

        if (!readLine("Ваш вибір: ", buf, sizeof(buf)))
        {
            if (cin.eof())
                break;
            continue;
        }

        int choice = -1;
        if (!readInt(buf, choice))
        {
            cout << "Помилка: введіть номер пункту меню.\n";
            continue;
        }

        if (choice == 0)
            break;

        switch (choice)
        {
        case 1:
            addOrder(journal, queue, history, nextId);
            break;
        case 2:
            showJournal(journal, queue);
            break;
        case 3:
            assignOrder(queue, nextMaster);
            break;
        case 4:
            finishRepair(journal, mastersHead);
            break;
        case 5:
            deleteOrder(journal, queue, history);
            break;
        case 6:
            undoLastAction(journal, queue, history);
            break;
        case 7:
            showReport(journal, mastersHead, nextMaster);
            break;
        case 8:
            reverseJournalMenu(journal);
            break;
        default:
            cout << "Помилка: пункту " << choice << " немає в меню.\n";
            break;
        }
    }

    clearQueue(queue);
    clearJournal(journal);
    clearHistory(history);
    clearMasters(mastersHead);
    nextMaster = nullptr;

    return 0;
}