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

long long cents(const Money& m)
{
    return 100LL * m.hrn + m.kop;
}

Money fromCents(long long n)
{
    Money result{};
    result.hrn = static_cast<int>(n / 100);
    result.kop = static_cast<int>(n % 100);
    return result;
}

Money operator+(const Money& a, const Money& b)
{
    const long long total = cents(a) + cents(b);
    return fromCents(total);
}

Money operator-(const Money& a, const Money& b)
{
    const long long difference = cents(a) - cents(b);
    return fromCents(difference);
}

Money operator*(const Money& a, int n)
{
    // n — кількість однакових деталей.
    const long long total = cents(a) * n;
    return fromCents(total);
}

bool operator<(const Money& a, const Money& b)
{
    const long long leftAmount = cents(a);
    const long long rightAmount = cents(b);
    return leftAmount < rightAmount;
}

ostream& operator<<(ostream& out, const Money& m)
{
    char amount[32];
    snprintf(amount, sizeof amount, "%d.%02d", m.hrn, m.kop);
    return out << amount;
}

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

const char* statusName(Status s)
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

ostream& operator<<(ostream& out, const Order& o)
{
    char details[32], date[40];
    const char* type;
    switch (o.type)
    {
    case DeviceType::PHONE:
        type = "PHONE";
        snprintf(details, sizeof details, "IMEI %06d", o.info.imei);
        break;
    case DeviceType::LAPTOP:
        type = "LAPTOP";
        snprintf(details, sizeof details, "SN %s", o.info.serial);
        break;
    default:
        type = "TV";
        snprintf(details, sizeof details, "%d inch", o.info.inches);
    }
    snprintf(date, sizeof date, "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);
    return out << "| " << right << setw(3) << o.id << " | " << left << setw(15) << o.client.name << " | " << o.client.phone << " | " << date << " | " << setw(6) << type << " | "<< setw(14) << details << " | " << right << setw(2) << o.priority << " | " << left << setw(7) << statusName(o.status) << " | " << right << setw(9) << o.price << " |";
}

struct OrderNode
{
    Order order;
    OrderNode* prev;
    OrderNode* next;
};

struct OrderList
{
    OrderNode* head;
    OrderNode* tail;
    int size;
};

struct QNode
{
    Order* order;
    QNode* next;
};

struct Master
{
    char name[24];
    int completed;
    Money earned;
    Master* next;
};

struct Action
{
    ActionType type;
    Order copy;
    Action* next;
};

struct Center
{
    OrderList log{};
    QNode* queue = nullptr;
    Master* nextMaster = nullptr;
    Action* history = nullptr;
    int nextId = 101;
};


struct Line
{
    size_t capacity = 128;
    char* data = new char[capacity];

    ~Line()
    {
        delete[] data;
    }

    bool read(const char* prompt)
    {
        cout << prompt;
        size_t used = 0;
        while (true)
        {
            cin.getline(&data[used], capacity - used);
            if (!cin.fail())
            {
                return true;
            }
            if (cin.eof() || cin.bad())
            {
                return false;
            }
            used = strlen(data); 
            cin.clear();
            capacity *= 2;
            char* larger = new char[capacity];
            strcpy(larger, data);
            delete[] data;
            data = larger;
        }
    }
};

bool error(const char* message)
{
    cout << "Помилка: " << message << '\n';
    return false;
}

bool digit(char c)
{
    return c >= '0' && c <= '9';
}

bool letter(char c)
{
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

bool nameOK(const char* s, size_t limit)
{
    if (s[0] == '\0' || strlen(s) > limit)
    {
        return false;
    }
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (!letter(s[i]))
        {
            return false;
        }
    }
    return true;
}

bool digits(const char* s, size_t n)
{
    if (strlen(s) != n)
    {
        return false;
    }
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (!digit(s[i]))
        {
            return false;
        }
    }
    return true;
}

bool integer(const char* s, int& result)
{
    int firstDigit = 0;
    bool negative = s[0] == '-';
    if (negative || s[0] == '+')
    {
        firstDigit = 1;
    }
    if (s[firstDigit] == '\0')
    {
        return false;
    }

    long long value = 0;
    long long limit = 2147483647;
    if (negative)
    {
        limit = 2147483648LL;
    }
    for (size_t i = firstDigit; s[i] != '\0'; i++)
    {
        if (!digit(s[i]))
        {
            return false;
        }
        value = value * 10 + (s[i] - '0');
        if (value > limit)
        {
            return false;
        }
    }
    if (negative)
    {
        value = -value;
    }
    result = (int)value;
    return true;
}

bool parseDate(const char* s, Date& d)
{
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.')
    {
        return false;
    }
    for (int i = 0; i < 10; ++i)
    {
        if (i != 2 && i != 5 && !digit(s[i]))
        {
            return false;
        }
    }
    sscanf(s, "%2d.%2d.%4d", &d.day, &d.month, &d.year);
    if (d.year < 2000 || d.year > 2099 || d.month < 1 || d.month > 12)
    {
        return false;
    }
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (d.year % 4 == 0)
    {
        days[1] = 29;
    }
    return d.day >= 1 && d.day <= days[d.month - 1];
}

bool parsePrice(const char* s, size_t length, Money& result)
{
    size_t i = 0;
    int hrn = 0, kop = 0;
    while (i < length && digit(s[i]))
    {
        if (i == 6)
        {
            return false;
        }
        hrn = hrn * 10 + (s[i++] - '0');
    }
    if (i == 0)
    {
        return false;
    }
    if (i < length)
    {
        if (s[i++] != '.' || i == length || length - i > 2)
        {
            return false;
        }
        if (!digit(s[i]))
        {
            return false;
        }
        kop = 10 * (s[i++] - '0');
        if (i < length)
        {
            if (!digit(s[i]))
            {
                return false;
            }
            kop += s[i] - '0';
        }
    }
    result = {hrn, kop};
    return true;
}

struct ValueNode
{
    Money value;
    ValueNode* next;
};

Money popValue(ValueNode*& top)
{
    ValueNode* old = top;
    Money value = old->value;
    top = old->next;
    delete old;
    return value;
}

bool evalRPN(const char* expr, Money& res)
{
    ValueNode* top = nullptr;
    int count = 0;
    const char* problem = nullptr;
    const Money limit{100000, 0};
    size_t position = 0;
    while (expr[position] != '\0' && problem == nullptr)
    {
        while (expr[position] == ' ')
        {
            position++;
        }
        if (expr[position] == '\0')
        {
            break;
        }
        size_t first = position;
        while (expr[position] != '\0' && expr[position] != ' ')
        {
            position++;
        }
        size_t length = position - first;
        const char* start = &expr[first];
        Money value{};
        char op = expr[first];
        if (length == 1 && (op == '+' || op == '-' || op == '*'))
        {
            if (count < 2)
            {
                problem = "бракує чисел для операції";
                break;
            }

            Money b = popValue(top);
            Money a = popValue(top);
            count -= 2;
            if (op == '+')
            {
                value = a + b;
            }
            if (op == '-')
            {
                if (a < b)
                {
                    problem = "від'ємний проміжний результат";
                    break;
                }
                value = a - b;
            }
            if (op == '*')
            {
                if (b.kop || b.hrn < 1 || b.hrn > 100)
                {
                    problem = "множник має бути цілим від 1 до 100";
                    break;
                }
                value = a * b.hrn;
            }
        }
        else if (!parsePrice(start, length, value))
        {
            cout << "Некоректний токен «";
            cout.write(start, length) << "». ";
            problem = "очікується число або операція";
            break;
        }
        if (limit < value)
        {
            problem = "сума перевищує 100000.00 грн";
            break;
        }
        top = new ValueNode{value, top};
        ++count;
    }
    if (!problem)
    {
        if (!count)
        {
            problem = "порожній вираз";
        }
        else if (count != 1)
        {
            problem = "у стеку залишились зайві числа";
        }
        else if (!cents(top->value))
        {
            problem = "кінцева вартість дорівнює нулю";
        }
        else
        {
            res = top->value;
        }
    }
    while (top)
    {
        popValue(top);
    }
    if (problem)
    {
        cout << "Помилка у виразі: " << problem << ".\n";
    }
    return !problem;
}

OrderNode* append(OrderList& list, const Order& order)
{
    OrderNode* node = new OrderNode{order, list.tail, nullptr};
    if (list.tail)
    {
        list.tail->next = node;
    }
    else
    {
        list.head = node;
    }
    list.tail = node;
    ++list.size;
    return node;
}

OrderNode* findById(const OrderList& list, int id)
{
    for (OrderNode* p = list.head; p; p = p->next)
    {
        if (p->order.id == id)
        {
            return p;
        }
    }
    return nullptr;
}

void eraseNode(OrderList& list, OrderNode* p)
{
    if (p->prev)
    {
        p->prev->next = p->next;
    }
    else
    {
        list.head = p->next;
    }
    if (p->next)
    {
        p->next->prev = p->prev;
    }
    else
    {
        list.tail = p->prev;
    }
    delete p;
    --list.size;
}

void enqueue(QNode*& head, Order* order)
{
    QNode* node = new QNode{order, nullptr};
    if (head == nullptr || order->priority > head->order->priority)
    {
        node->next = head;
        head = node;
        return;
    }

    QNode* previous = head;
    while (previous->next != nullptr && previous->next->order->priority >= order->priority)
    {
        previous = previous->next;
    }
    node->next = previous->next;
    previous->next = node;
}

void removeFromQueue(QNode*& head, Order* order)
{
    QNode* previous = nullptr;
    QNode* current = head;
    while (current != nullptr && current->order != order)
    {
        previous = current;
        current = current->next;
    }
    if (current == nullptr)
    {
        return;
    }
    if (previous == nullptr)
    {
        head = current->next;
    }
    else
    {
        previous->next = current->next;
    }
    delete current;
}

int queueSize(const QNode* p)
{
    int count = 0;
    while (p != nullptr)
    {
        count++;
        p = p->next;
    }
    return count;
}

void restoreOrder(Center& c, const Order& o)
{
    OrderNode* node = append(c.log, o);
    enqueue(c.queue, &node->order);
}

void eraseWaiting(Center& c, OrderNode* p)
{
    removeFromQueue(c.queue, &p->order);
    eraseNode(c.log, p);
}

void remember(Center& c, ActionType type, const Order& o)
{
    c.history = new Action{type, o, c.history};
}

Action popAction(Action*& top)
{
    Action copy = *top;
    delete top;
    top = copy.next;
    return copy;
}

bool readMasters(Center& c)
{
    Line line;
    int count;
    if (!line.read("Кількість майстрів (1–5): "))
    {
        return false;
    }
    if (!integer(line.data, count) || count < 1 || count > 5)
    {
        return error("потрібно від 1 до 5 майстрів.");
    }
    if (!line.read("Імена майстрів через пробіл: "))
    {
        return false;
    }
    char names[5][24]{};
    int n = 0;
    for (char* token = strtok(line.data, " "); token; token = strtok(nullptr, " "))
    {
        if (n == count || !nameOK(token, 23))
        {
            return error("перевір кількість і формат імен.");
        }
        for (int i = 0; i < n; ++i)
        {
            if (!strcmp(names[i], token))
            {
                return error("імена майстрів повторюються.");
            }
        }
        strcpy(names[n++], token);
    }
    if (n != count)
    {
        return error("кількість імен не збігається.");
    }
    Master* tail = nullptr;
    for (int i = 0; i < count; ++i)
    {
        Master* p = new Master{};
        strcpy(p->name, names[i]);
        if (tail)
        {
            tail->next = p;
        }
        else
        {
            c.nextMaster = p;
        }
        tail = p;
        tail->next = c.nextMaster;
    }
    return true;
}

bool readOrder(Order& o)
{
    Line line;
    if (!line.read("Ім'я клієнта: "))
    {
        return false;
    }
    if (!nameOK(line.data, 15))
    {
        return error("ім'я має містити 1–15 латинських літер.");
    }
    strcpy(o.client.name, line.data);
    if (!line.read("Телефон: "))
    {
        return false;
    }
    if (!digits(line.data, 10) || line.data[0] != '0')
    {
        return error("потрібно 10 цифр, перша 0.");
    }
    strcpy(o.client.phone, line.data);
    if (!line.read("Дата прийому (ДД.ММ.РРРР): "))
    {
        return false;
    }
    if (!parseDate(line.data, o.date))
    {
        return error("некоректна дата.");
    }
    if (!line.read("Тип (1 телефон, 2 ноутбук, 3 телевізор): "))
    {
        return false;
    }
    int type;
    if (!integer(line.data, type) || type < 1 || type > 3)
    {
        return error("невідомий тип.");
    }
    o.type = static_cast<DeviceType>(type);
    switch (o.type)
    {
    case DeviceType::PHONE:
        if (!line.read("Останні 6 цифр IMEI: "))
        {
            return false;
        }
        if (!digits(line.data, 6))
        {
            return error("потрібно рівно 6 цифр.");
        }
        integer(line.data, o.info.imei);
        break;
    case DeviceType::LAPTOP:
        if (!line.read("Серійний номер: "))
        {
            return false;
        }
        if (line.data[0] == '\0' || strlen(line.data) > 11)
        {
            return error("довжина серійного номера 1–11.");
        }
        for (int i = 0; line.data[i] != '\0'; i++)
        {
            char symbol = line.data[i];
            if (!digit(symbol) && !(symbol >= 'A' && symbol <= 'Z'))
            {
                return error("дозволені лише A–Z і цифри.");
            }
        }
        o.info.serial[0] = '\0';
        strcpy(o.info.serial, line.data);
        break;
    case DeviceType::TV:
        if (!line.read("Діагональ у дюймах: "))
        {
            return false;
        }
        int inches;
        if (!integer(line.data, inches) || inches < 19 || inches > 100)
        {
            return error("діагональ має бути від 19 до 100.");
        }
        o.info.inches = inches;
    }
    if (!line.read("Опис несправності: "))
    {
        return false;
    }
    if (line.data[0] == '\0' || strlen(line.data) > 80)
    {
        return error("опис має містити 1–80 байтів.");
    }
    strcpy(o.problem, line.data);
    if (!line.read("Пріоритет (1–3): "))
    {
        return false;
    }
    if (!integer(line.data, o.priority) || o.priority < 1 || o.priority > 3)
    {
        return error("пріоритет має бути 1, 2 або 3.");
    }
    return line.read("Вартість (обернений польський запис): ") && evalRPN(line.data, o.price);
}

void addOrder(Center& c)
{
    Order o{};
    if (!readOrder(o))
    {
        return;
    }
    o.id = c.nextId++;
    o.status = Status::WAITING;
    restoreOrder(c, o);
    remember(c, ActionType::ADD, o);
    cout << "Додано №" << o.id << ", вартість " << o.price
         << " грн, у черзі: " << queueSize(c.queue) << '\n';
}

void journal(const Center& c)
{
    if (!c.log.head)
    {
        cout << "Журнал порожній.\n";
    }
    else
    {
        cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр "
                "| Статус  | Вартість  |\n";
        for (OrderNode* p = c.log.head; p; p = p->next)
        {
            cout << p->order << '\n';
        }
    }
    cout << "У журналі: " << c.log.size << ", у черзі: " << queueSize(c.queue) << '\n';
}

void assignOrder(Center& c)
{
    if (!c.queue)
    {
        cout << "Черга на ремонт порожня.\n";
        return;
    }
    Order& o = *c.queue->order;
    removeFromQueue(c.queue, &o);
    strcpy(o.master, c.nextMaster->name);
    c.nextMaster = c.nextMaster->next;
    o.status = Status::REPAIR;
    cout << "№" << o.id << " (пріоритет " << o.priority << ") передано майстру " << o.master
         << ".\nНесправність: " << o.problem << "\nУ черзі залишилось: " << queueSize(c.queue)
         << '\n';
}

OrderNode* requestOrder(const Center& c)
{
    Line line;
    int id;
    if (!line.read("Номер замовлення: "))
    {
        return nullptr;
    }
    if (!integer(line.data, id))
    {
        error("номер має бути цілим числом.");
        return nullptr;
    }
    OrderNode* p = findById(c.log, id);
    if (!p)
    {
        cout << "Замовлення №" << id << " не знайдено.\n";
    }
    return p;
}

void finishRepair(Center& c)
{
    OrderNode* p = requestOrder(c);
    if (!p)
    {
        return;
    }
    Order& o = p->order;
    if (o.status == Status::WAITING)
    {
        cout << "Замовлення ще не передано майстру.\n";
        return;
    }
    if (o.status == Status::DONE)
    {
        cout << "Замовлення вже завершено.\n";
        return;
    }
    Master* m = c.nextMaster;
    while (strcmp(m->name, o.master))
    {
        m = m->next;
    }
    o.status = Status::DONE;
    ++m->completed;
    m->earned = m->earned + o.price;
    cout << "Ремонт №" << o.id << " завершено. Майстер " << m->name << ": виконано " << m->completed
         << ", виручка " << m->earned << " грн.\n";
}

void deleteOrder(Center& c)
{
    OrderNode* p = requestOrder(c);
    if (!p)
    {
        return;
    }
    if (p->order.status != Status::WAITING)
    {
        error("видалити можна лише замовлення в черзі.");
        return;
    }
    remember(c, ActionType::REMOVE, p->order);
    eraseWaiting(c, p);
    cout << "Видалено №" << c.history->copy.id << ". У журналі: " << c.log.size
         << ", у черзі: " << queueSize(c.queue) << '\n';
}

void undo(Center& c)
{
    if (!c.history)
    {
        cout << "Немає дій для скасування.\n";
        return;
    }
    Action a = popAction(c.history);
    if (a.type == ActionType::REMOVE)
    {
        restoreOrder(c, a.copy);
        cout << "№" << a.copy.id << " повернуто в кінець журналу й у чергу.\n";
    }
    else
    {
        OrderNode* p = findById(c.log, a.copy.id);
        if (p && p->order.status == Status::WAITING)
        {
            eraseWaiting(c, p);
            cout << "Скасовано додавання №" << a.copy.id << ".\n";
        }
        else
        {
            cout << "Додавання №" << a.copy.id << " скасувати неможливо: вже передано майстру.\n";
        }
    }
}

Money revenue(const OrderNode* p)
{
    if (!p)
    {
        return {0, 0};
    }
    Money rest = revenue(p->next);
    if (p->order.status == Status::DONE)
    {
        return rest + p->order.price;
    }
    return rest;
}

bool comesFirst(const Order& a, const Order& b)
{
    if (b.price < a.price)
    {
        return true;
    }
    if (a.price < b.price)
    {
        return false;
    }
    return a.id < b.id;
}

void report(const Center& c)
{
    int n = c.log.size;
    if (n)
    {

        Order** sorted = new Order*[n];
        int index = 0;
        for (OrderNode* p = c.log.head; p; p = p->next)
        {
            sorted[index++] = &p->order;
        }
        for (int i = 1; i < n; ++i)
        {
            Order* current = sorted[i];
            int j = i;
            while (j > 0 && comesFirst(*current, *sorted[j - 1]))
            {
                sorted[j] = sorted[j - 1];
                --j;
            }
            sorted[j] = current;
        }
        cout << "Замовлення за вартістю:\n";
        for (int i = 0; i < n; ++i)
        {
            cout << "№" << sorted[i]->id << ' ' << setw(9) << sorted[i]->price << " грн  "
                 << statusName(sorted[i]->status) << '\n';
        }
        cout << "Різниця: " << sorted[0]->price - sorted[n - 1]->price << " грн\n";
        delete[] sorted;
    }
    else
    {
        cout << "Журнал порожній.\n";
    }
    cout << "Виручка за завершеними ремонтами: " << revenue(c.log.head) << " грн\n"
         << "Майстри, починаючи з наступного:\n";
    Master* m = c.nextMaster;
    do
    {
        cout << m->name << ": виконано " << m->completed << ", виручка " << m->earned << " грн\n";
        m = m->next;
    } while (m != c.nextMaster);
}

void reverseJournal(OrderList& list)
{
    if (!list.head)
    {
        cout << "Журнал порожній.\n";
        return;
    }
    OrderNode* p = list.head;
    while (p)
    {
        OrderNode* next = p->next;
        p->next = p->prev;
        p->prev = next;
        p = next;
    }
    OrderNode* oldHead = list.head;
    list.head = list.tail;
    list.tail = oldHead;
    cout << "Журнал розвернуто. Перший №" << list.head->order.id << ", останній №"
         << list.tail->order.id << ".\n";
}

void clearCenter(Center& c)
{
    while (c.queue)
    {
        removeFromQueue(c.queue, c.queue->order);
    }
    while (c.history)
    {
        popAction(c.history);
    }
    while (c.log.head)
    {
        eraseNode(c.log, c.log.head);
    }
    if (c.nextMaster)
    {
        Master* p = c.nextMaster->next;
        while (p != c.nextMaster)
        {
            Master* next = p->next;
            delete p;
            p = next;
        }
        delete c.nextMaster;
        c.nextMaster = nullptr;
    }
}

void menu(Center& c)
{
    Line line;
    while (cin.good())
    {
        cout << "\n1 Додати замовлення\n2 Журнал\n3 Видати майстру\n4 Завершити ремонт\n" << "5 Видалити\n6 Скасувати останню дію\n7 Звіт\n8 Розвернути журнал\n0 Вихід\n";
        if (!line.read("Ваш вибір: "))
        {
            return;
        }
        int choice;
        if (!integer(line.data, choice))
        {
            error("введіть номер пункту меню.");
            continue;
        }
        switch (choice)
        {
        case 0:
            return;
        case 1:
            addOrder(c);
            break;
        case 2:
            journal(c);
            break;
        case 3:
            assignOrder(c);
            break;
        case 4:
            finishRepair(c);
            break;
        case 5:
            deleteOrder(c);
            break;
        case 6:
            undo(c);
            break;
        case 7:
            report(c);
            break;
        case 8:
            reverseJournal(c.log);
            break;
        default:
            cout << "Пункту " << choice << " немає в меню.\n";
        }
    }
}

int main()
{
    Center center;
    if (readMasters(center))
    {
        menu(center);
    }
    clearCenter(center);
}
