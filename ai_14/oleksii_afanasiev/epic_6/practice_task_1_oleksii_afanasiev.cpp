/*
Задача: Сервісний центр: черга ремонтів
Виконав: Афанасьєв Олексій (ШІ-14)
*/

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

union DeviceInfo
{
    int imei;
    char serial[12];
    int inches;
};

enum class Status
{
    WAITING,
    REPAIR,
    DONE
};

struct Money
{
    int hrn;
    int kop;
};

Money operator+(const Money& a, const Money& b)
{
    int kop = a.kop + b.kop;
    int hrn = a.hrn + b.hrn + kop/100;

    return {hrn, kop%100};
}

Money operator-(const Money& a, const Money& b)
{
    int kop = a.kop - b.kop;
    int hrn = a.hrn - b.hrn;

    if(kop < 0)
    {
        hrn--;
        kop+=100;
    }

    return {hrn, kop};
}

Money operator*(const Money&a, int n)
{
    long long total = ((long long)a.hrn * 100 + a.kop) * n;

    return {(int)(total/100), (int)(total%100)};
}

bool operator<(const Money& a, const Money& b)
{
    if(a.hrn != b.hrn) return a.hrn < b.hrn;
    return a.kop < b.kop;
}

ostream& operator<<(ostream& out, const Money& a)
{
    out << a.hrn << ".";
    if(a.kop < 10) out << "0";
    out << a.kop;

    return out;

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
    char masterName[24];
};

struct OrderNode
{
    Order order;
    OrderNode* next;
    OrderNode* prev;
};

struct OrderList
{
    OrderNode* head;
    OrderNode* tail;
    int size;
};

OrderNode* pushBack(OrderList& list, const Order& order)
{
    OrderNode* p = new OrderNode{order, nullptr, list.tail};
    
    if(list.tail != nullptr)
    {
        list.tail->next = p;
    }
    else list.head = p;

    list.tail = p;
    list.size++;

    return p;
}

OrderNode* findById(const OrderList& list, int id)
{
    OrderNode* p = list.head;

    while(p != nullptr)
    {
        if(p->order.id == id) return p;
        p = p->next;
    }

    return nullptr;
}

void deleteNode(OrderList& list, OrderNode* p)
{
    if(p == nullptr) return;

    if(p->prev != nullptr)
    {
        p->prev->next = p->next;
    }
    else list.head = p->next;

    if(p->next != nullptr)
    {
        p->next->prev = p->prev;
    }
    else list.tail = p->prev;

    delete p;
    list.size--;
}

void reverseList(OrderList& list)
{
    OrderNode* p = list.head;

    while(p != nullptr)
    {
        OrderNode* next = p->next;
        p->next = p->prev;
        p->prev = next;
        p = next;
    }

    OrderNode* t = list.head;
    list.head = list.tail;
    list.tail = t;
}

void clearList(OrderList& list)
{
    OrderNode* p = list.head;

    while(p != nullptr)
    {
        OrderNode* next = p->next;
        delete p;
        p = next;
    }

    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

struct QNode
{
    Order* order;
    QNode* next;
};

struct PriorityQueue
{
    QNode* head;
    int size;
};

void enqueue(PriorityQueue& queue, Order* order)
{
    QNode* p = new QNode{order, nullptr};

    if(queue.head == nullptr || queue.head->order->priority < order->priority)
    {
        p->next = queue.head;
        queue.head = p;
    }
    else
    {
        QNode* t = queue.head;

        while(t->next != nullptr && t->next->order->priority >= order->priority)
        {
            t = t->next;
        }

        p->next = t->next;
        t->next = p;
    }

    queue.size++;
}

Order* dequeue(PriorityQueue& queue)
{
    if(queue.head == nullptr)
        return nullptr;

    QNode* t = queue.head;
    Order* order = t->order;

    queue.head = t->next;

    delete t;
    queue.size--;

    return order;
}

bool removeFromQueue(PriorityQueue& queue, const Order* order)
{
    QNode* p = queue.head;
    QNode* prev = nullptr;

    while(p != nullptr && p->order != order)
    {
        prev = p;
        p = p->next;
    }

    if(p == nullptr) return false;

    if(prev != nullptr) prev->next = p->next;
    else queue.head = p->next;

    delete p;
    queue.size--;

    return true;
}


void clearQueue(PriorityQueue& queue)
{
    while(queue.head != nullptr)
    {
        QNode* t = queue.head;
        queue.head = queue.head->next;

        delete t;
    }

    queue.size = 0;
}

struct Master
{
    char name[24];
    int completed;
    Money income;
    Master* next;
};

struct MasterRing
{
    Master* head;
    Master* current;
    int size;
};

Master* findMaster(const MasterRing& ring, const char* name)
{
    if(ring.head == nullptr) return nullptr;
    Master* p = ring.head;

    do
    {
        if(strcmp(p->name, name) == 0) return p;

        p = p->next;

    } while(p != ring.head);

    return nullptr;
}

bool validLatinName(const char* text, int maxLength)
{
    int n = strlen(text);

    if(n < 1 || n > maxLength) return false;

    for(int i = 0; i < n; i++)
    {
        if(!((text[i] >= 'A' && text[i] <= 'Z') || (text[i] >= 'a' && text[i] <= 'z'))) return false;
    }

    return true;
}

bool validMasterName(const char* name)
{
    return validLatinName(name, 23);
}

bool addMaster(MasterRing& ring, const char* name)
{
    if(!validMasterName(name) || ring.size >= 5 || findMaster(ring, name) != nullptr) return false;

    Master* p = new Master;

    strcpy(p->name, name);
    p->completed = 0;
    p->income = {0, 0};

    if(ring.head == nullptr)
    {
        p->next = p;
        ring.head = p;
        ring.current = p;
    }
    else
    {
        Master* t = ring.head;

        while(t->next != ring.head)
        {
            t = t->next;
        }

        t->next = p;
        p->next = ring.head;
    }

    ring.size++;
    return true;
}

Master* nextMaster(MasterRing& ring)
{
    if(ring.current == nullptr) return nullptr;

    Master* p = ring.current;
    ring.current = ring.current->next;

    return p;
}

void printMasters(const MasterRing& ring)
{
    if(ring.current == nullptr)
    {
        cout << "Немає майстрів." << endl;
        return;
    }

    Master* p = ring.current;

    do
    {
        cout << "  " << left << setw(13) << p->name << right << " виконано: " << p->completed << ", виручка: " << p->income << " грн" << endl;
        p = p->next;

    } 
    while(p != ring.current);
}

void clearMasters(MasterRing& ring)
{
    if(ring.head == nullptr) return;

    Master* p = ring.head->next;

    while(p != ring.head)
    {
        Master* next = p->next;
        delete p;
        p = next;
    }

    delete ring.head;

    ring.head = nullptr;
    ring.current = nullptr;
    ring.size = 0;
}

enum class ActionType
{
    ADD,
    REMOVE
};

struct Action
{
    ActionType type;
    Order order;
    Action* next;
};

struct ActionStack
{
    Action* top;
};

void pushAction(ActionStack& stack, ActionType type, const Order& order)
{
    Action* p = new Action{type, order, stack.top};
    stack.top = p;
}

bool popAction(ActionStack& stack, Action& result)
{
    if(stack.top == nullptr) return false;

    Action* t = stack.top;

    result.type = t->type;
    result.order = t->order;
    result.next = nullptr;

    stack.top = t->next;

    delete t;

    return true;
}

void clearActions(ActionStack& stack)
{
    while(stack.top != nullptr)
    {
        Action* t = stack.top;
        stack.top = t->next;

        delete t;
    }
}

void undoLastAction(OrderList& journal, PriorityQueue& queue, ActionStack& history)
{
    Action action{};

    if(!popAction(history, action))
    {
        cout << "Немає дій для скасування." << endl;
        return;
    }

    if(action.type == ActionType::ADD)
    {
        OrderNode* p = findById(journal, action.order.id);

        if(p == nullptr)
        {
            cout << "Замовлення не знайдено." << endl;
            return;
        }

        if(p->order.status != Status::WAITING)
        {
            cout << "Додавання замовлення №" << action.order.id << " скасувати неможливо: його вже передано майстру." << endl;
            return;
        }

        if(!removeFromQueue(queue, &p->order))
        {
            cout << "Помилка: замовлення відсутнє в черзі." << endl;
            return;
        }
        deleteNode(journal, p);

        cout << "Скасовано додавання замовлення №" << action.order.id << "." << endl;
    }
    else if(action.type == ActionType::REMOVE)
    {
        OrderNode* p = pushBack(journal, action.order);
        enqueue(queue, &p->order);

        cout << "Скасовано видалення замовлення №" << action.order.id << ": його повернуто в кінець журналу і в чергу." << endl;
    }
}

struct ValueNode
{
    Money value;
    ValueNode* next;
};

struct ValueStack
{
    ValueNode* top;
    int count;
};

void pushValue(ValueStack& stack, const Money& value)
{
    ValueNode* p = new ValueNode;

    p->value = value;
    p->next = stack.top;

    stack.top = p;
    stack.count++;
}

bool popValue(ValueStack& stack, Money& value)
{
    if(stack.top == nullptr) return false;

    ValueNode* p = stack.top;

    value = p->value;
    stack.top = p->next;

    delete p;
    stack.count--;

    return true;
}

void clearValues(ValueStack& stack)
{
    Money value;

    while(popValue(stack, value)){}
}

long long toKop(const Money& x)
{
    return (long long)100 * x.hrn + x.kop;
}

bool parsePrice(const char* part, int len, Money& value, bool& tooBig)
{
    tooBig = false;

    int i = 0;
    int hrn = 0;

    while(i < len && part[i] >= '0' && part[i] <= '9')
    {
        if(i == 6) return false;
        hrn = hrn * 10 + part[i] - '0';
        i++;
    }

    if(i == 0) return false;

    int kop = 0;

    if(i < len && part[i] == '.')
    {
        i++;
        int kopDigits = 0;

        while(i < len && part[i] >= '0' && part[i] <= '9')
        {
            if(kopDigits == 2) return false;

            kop = kop * 10 + part[i] - '0';
            kopDigits++;
            i++;
        }

        if(kopDigits == 0) return false;

        if(kopDigits == 1) kop *= 10;
    }

    if(i != len) return false;

    value = {hrn, kop};

    if(toKop(value) > 10000000)
    {
        tooBig = true;
        return false;
    }

    return true;
}

bool rpnError(ValueStack& stack, const char* message)
{
    cout << "Помилка у виразі: " << message << endl;
    clearValues(stack);

    return false;
}

bool evalRPN(const char* expr, Money& res)
{
    ValueStack stack = {nullptr, 0};

    char text[256];
    if(strlen(expr) >= sizeof(text)) return rpnError(stack, "надто довгий вираз.");
    strcpy(text, expr);

    char* part = strtok(text, " ");

    if(part == nullptr) return rpnError(stack, "порожні вираз");

    while(part != nullptr)
    {
        int len = strlen(part);

        if(len == 1 && (part[0] == '+' || part[0] == '-' || part[0] == '*'))
        {
            char op = part[0];

            if(stack.count < 2)
            {
                cout << "Помилка у виразі: для операції '" << op << "' бракує чисел." << endl;
                clearValues(stack);
                return false;
            }

            Money right{}, left{}, result{};

            popValue(stack, right);
            popValue(stack, left);

            if(op == '+')
            {
                if(toKop(left) + toKop(right) > 10000000) return rpnError(stack, "сума перевищує 100000.00 грн.");
                result = left + right;
            }
            else if(op == '-')
            {
                if(left < right) return rpnError(stack, "проміжний результат від'ємний.");
                result = left - right;
            }
            else
            {
                if(right.kop != 0 || right.hrn < 1 || right.hrn > 100) return rpnError(stack, "множник має бути цілим числом від 1 до 100.");

                if(toKop(left) * right.hrn > 10000000) return rpnError(stack, "сума перевищує 100000.00 грн.");

                result = left * right.hrn;
            }

            pushValue(stack, result);
        }
        else
        {
            Money value{};
            bool tooBig = false;

            if(!parsePrice(part, len, value, tooBig))
            {
                if(tooBig) return rpnError(stack, "сума перевищує 100000.00 грн.");

                cout << "Помилка у виразі: '" << part << "' не є числом або операцією." << endl;

                clearValues(stack);
                return false;
            }

            pushValue(stack, value);
        }

        part = strtok(nullptr, " ");
    }

    if(stack.count != 1)
    {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << stack.count << ", а має бути одне." << endl;

        clearValues(stack);
        return false;
    }

    Money finalPrice{};
    popValue(stack, finalPrice);

    if(toKop(finalPrice) == 0)
    {
        cout << "Помилка у виразі: кінцевий результат не може бути 0.00 грн." << endl;
        return false;
    }

    res = finalPrice;
    return true;
}

bool readLine(char* text, int size)
{
    cin.getline(text, size);
    if(!cin.fail()) return true;

    cin.clear();
    char c;
    while(cin.get(c) && c != '\n'){}

    return false;
}

bool parseInt(const char* text, int& result)
{
    if(strlen(text) == 0) return false;

    long long number = 0;
    for(int i = 0; text[i] != '\0'; i++)
    {
        if(text[i] < '0' || text[i] > '9') return false;
        number = number * 10 + text[i] - '0';
        if(number > 2000000000) return false;
    }

    result = (int)number;
    return true;
}



bool onlyDigits(const char* text, int len)
{
    int n = strlen(text);
    if(n != len) return false;

    for(int i = 0; i < len; i++)
    {
        if(text[i] < '0' || text[i] > '9') return false;
    }

    return true;
}

bool validPhone(const char* phone)
{
    return onlyDigits(phone, 10) && phone[0] == '0';
}

bool validDate(const char* text)
{
    if(strlen(text) != 10 || text[2] != '.' || text[5] != '.') return false;

    for(int i = 0; i < 10; i++)
    {
        if(i == 2 || i == 5) continue;
        if(text[i] < '0' || text[i] > '9') return false;
    }

    int day = (text[0] - '0') * 10 + (text[1] - '0');
    int month = (text[3] - '0') * 10 + (text[4] - '0');
    int year = (text[6] - '0') * 1000 + (text[7] - '0') * 100 + (text[8] - '0') * 10 + (text[9] - '0');

    if(year < 2000 || year > 2099 || month < 1 || month > 12) return false;

    int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if(month == 2 && (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))) days[1] = 29;

    return day >= 1 && day <= days[month - 1];
}

bool validSerial(const char* serial)
{
    int n = strlen(serial);

    if(n < 1 || n > 11) return false;

    for(int i = 0; i < n; i++)
    {
        if(!((serial[i] >= 'A' && serial[i] <= 'Z') || (serial[i] >= '0' && serial[i] <= '9'))) return false;
    }

    return true;
}

bool validProblem(const char* problem)
{
    int n = strlen(problem);
    return n >= 1 && n <= 80;
}

bool readOrder(Order& order)
{
    Order temp{};
    char text[64];
    char dateText[11];
    int number;

    cout << "Ім'я клієнта: ";
    if(!readLine(temp.client.name, 16) || !validLatinName(temp.client.name, 15))
    {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
        return false;
    }

    cout << "Телефон (10 цифр): ";
    if(!readLine(temp.client.phone, 11) || !validPhone(temp.client.phone))
    {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
        return false;
    }

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if(!readLine(dateText, 11) || !validDate(dateText))
    {
        cout << "Помилка: некоректна дата." << endl;
        return false;
    }

    sscanf(dateText, "%2d.%2d.%4d", &temp.date.day, &temp.date.month, &temp.date.year);

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    if(!readLine(text, 64) || !parseInt(text, number) || number < 1 || number > 3)
    {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3." << endl;
        return false;
    }

    temp.type = (DeviceType)number;

    if(temp.type == DeviceType::PHONE)
    {
        char imeiText[7];

        cout << "Останні 6 цифр IMEI: ";
        if(!readLine(imeiText, 7) || !onlyDigits(imeiText, 6))
        {
            cout << "Помилка: потрібно рівно 6 цифр." << endl;
            return false;
        }

        parseInt(imeiText, temp.info.imei);
    }
    else if(temp.type == DeviceType::LAPTOP)
    {
        cout << "Серійний номер ноутбука: ";
        if(!readLine(temp.info.serial, 12) || !validSerial(temp.info.serial))
        {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер або цифр." << endl;
            return false;
        }
    }
    else
    {
        cout << "Діагональ телевізора (19-100): ";
        if(!readLine(text, 64) || !parseInt(text, number) || number < 19 || number > 100)
        {
            cout << "Помилка: діагональ має бути від 19 до 100." << endl;
            return false;
        }

        temp.info.inches = number;
    }

    cout << "Опис несправності: ";
    if(!readLine(temp.problem, 81) || !validProblem(temp.problem))
    {
        cout << "Помилка: опис має містити від 1 до 80 байтів." << endl;
        return false;
    }

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if(!readLine(text, 64) || !parseInt(text, number) || number < 1 || number > 3)
    {
        cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl;
        return false;
    }

    temp.priority = number;

    cout << "Вартість (обернений польський запис): ";
    char formula[256];

    if(!readLine(formula, 256)) return false;
    if(!evalRPN(formula, temp.price)) return false;

    temp.status = Status::WAITING;
    temp.masterName[0] = '\0';

    order = temp;
    return true;
}

void addOrder(OrderList& journal, PriorityQueue& queue, ActionStack& history, int& nextId)
{
    Order order{};

    if(!readOrder(order)) return;

    order.id = nextId;
    nextId++;

    OrderNode* p = pushBack(journal, order);

    enqueue(queue, &p->order);
    pushAction(history, ActionType::ADD, p->order);

    cout << "Замовлення №" << p->order.id << " додано: вартість " << p->order.price << " грн, у черзі на ремонт: " << queue.size << "." << endl;
}
ostream& operator<<(ostream& out, const Order& order)
{
    const char* type = "PHONE";
    if(order.type == DeviceType::LAPTOP) type = "LAPTOP";
    else if(order.type == DeviceType::TV) type = "TV";

    const char* status = "WAITING";
    if(order.status == Status::REPAIR) status = "REPAIR";
    else if(order.status == Status::DONE) status = "DONE";

    char details[20], price[20], row[200];

    if(order.type == DeviceType::PHONE) sprintf(details, "IMEI %06d", order.info.imei);
    else if(order.type == DeviceType::LAPTOP) sprintf(details, "SN %s", order.info.serial);
    else sprintf(details, "%d inch", order.info.inches);

    sprintf(price, "%d.%02d", order.price.hrn, order.price.kop);
    sprintf(row, "| %3d | %-15s | %-10s | %02d.%02d.%04d | %-6s | %-14s | %2d | %-7s | %9s |", 
        order.id, order.client.name, order.client.phone, order.date.day, 
        order.date.month, order.date.year, type, details, order.priority, status, price);

    out << row << endl;
    return out;
}
void printJournal(const OrderList& journal, const PriorityQueue& queue)
{
    if(journal.head == nullptr)
    {
        cout << "Журнал порожній." << endl;
        return;
    }

    const char* border = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";

    cout << border << endl;
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |" << endl;
    cout << border << endl;

    for(const OrderNode* p = journal.head; p != nullptr; p = p->next) cout << p->order;

    cout << border << endl;
    cout << "Усього замовлень: " << journal.size << ", у черзі на ремонт: " << queue.size << endl;
}

void assignOrderToMaster(PriorityQueue& queue, MasterRing& masters)
{
    if(queue.head == nullptr)
    {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }

    if(masters.current == nullptr)
    {
        cout << "Помилка: майстрів немає." << endl;
        return;
    }

    Order* order = dequeue(queue);
    Master* master = nextMaster(masters);

    order->status = Status::REPAIR;
    strcpy(order->masterName, master->name);

    cout << "Замовлення №" << order->id << " (пріоритет " << order->priority << ") передано майстру " << master->name << "." << endl;
    cout << "Несправність: " << order->problem << endl;
    cout << "У черзі залишилось: " << queue.size << endl;
}

void completeOrder(OrderList& journal, const MasterRing& masters)
{
    char text[64];
    int id;

    cout << "Номер замовлення: ";
    if(!readLine(text, 64) || !parseInt(text, id))
    {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }

    OrderNode* p = findById(journal, id);

    if(p == nullptr)
    {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }

    if(p->order.status == Status::WAITING)
    {
        cout << "Замовлення №" << id << " ще не передано майстру." << endl;
        return;
    }

    if(p->order.status == Status::DONE)
    {
        cout << "Замовлення №" << id << " уже завершено." << endl;
        return;
    }

    Master* master = findMaster(masters, p->order.masterName);

    if(master == nullptr)
    {
        cout << "Помилка: майстра не знайдено." << endl;
        return;
    }

    p->order.status = Status::DONE;
    master->completed++;
    master->income = master->income + p->order.price;

    cout << "Ремонт замовлення №" << id << " завершено. Майстер " << master->name << ": виконано " << master->completed << ", виручка " << master->income << " грн." << endl;
}

void deleteOrder(OrderList& journal, PriorityQueue& queue, ActionStack& history)
{
    char text[64];
    int id;

    cout << "Номер замовлення: ";
    if(!readLine(text, 64) || !parseInt(text, id))
    {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }

    OrderNode* p = findById(journal, id);

    if(p == nullptr)
    {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }

    if(p->order.status != Status::WAITING)
    {
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }

    Order copy = p->order;

    if(!removeFromQueue(queue, &p->order))
    {
        cout << "Помилка: замовлення відсутнє в черзі." << endl;
        return;
    }

    deleteNode(journal, p);
    pushAction(history, ActionType::REMOVE, copy);

    cout << "Замовлення №" << id << " видалено. У журналі: " << journal.size << ", у черзі: " << queue.size << "." << endl;
}
Money revenue(const OrderNode* p)
{
    if(p == nullptr) return {0, 0};

    Money total = revenue(p->next);

    if(p->order.status == Status::DONE) return p->order.price + total;

    return total;
}
void printReport(const OrderList& journal, const MasterRing& masters)
{
    if(journal.head == nullptr) cout << "Замовлень немає." << endl;
    else
    {
        Order** arr = new Order*[journal.size];
        OrderNode* p = journal.head;

        for(int i = 0; i < journal.size; i++)
        {
            arr[i] = &p->order;
            p = p->next;
        }

        for(int i = 0; i < journal.size - 1; i++)
        {
            for(int j = 0; j < journal.size - i - 1; j++)
            {
                if(arr[j]->price < arr[j + 1]->price || (toKop(arr[j]->price) == toKop(arr[j + 1]->price) && arr[j]->id > arr[j + 1]->id))
                {
                    Order* t = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = t;
                }
            }
        }

        cout << "Замовлення за вартістю:" << endl;

        for(int i = 0; i < journal.size; i++)
        {
            const char* status = arr[i]->status == Status::WAITING ? "WAITING" : arr[i]->status == Status::REPAIR ? "REPAIR" : "DONE";

            cout << "№" << arr[i]->id << " " << arr[i]->price << " грн " << status << endl;
        }

        Money diff = arr[0]->price - arr[journal.size - 1]->price;

        cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн" << endl;

        delete[] arr;
    }

    cout << "Виручка за завершеними ремонтами: " << revenue(journal.head) << " грн" << endl;

    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    printMasters(masters);
}

bool readMasters(MasterRing& masters)
{
    char text[256];
    char names[5][24];
    int n, count = 0;

    cout << "Кількість майстрів (від 1 до 5): ";
    if(!readLine(text, 256) || !parseInt(text, n) || n < 1 || n > 5)
    {
        cout << "Помилка: кількість майстрів має бути від 1 до 5." << endl;
        return false;
    }

    cout << "Імена майстрів через пробіл: ";
    if(!readLine(text, 256)) return false;

    char* part = strtok(text, " ");
    while(part != nullptr)
    {
        if(count >= n || !validMasterName(part))
        {
            cout << "Помилка: кількість імен має дорівнювати " << n << ", кожне ім'я з латинських літер, до 23 символів." << endl;
            return false;
        }

        for(int i = 0; i < count; i++)
        {
            if(strcmp(names[i], part) == 0)
            {
                cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
                return false;
            }
        }

        strcpy(names[count], part);
        count++;
        part = strtok(nullptr, " ");
    }

    if(count != n)
    {
        cout << "Помилка: кількість імен має дорівнювати " << n << ", кожне ім'я з латинських літер, до 23 символів." << endl;
        return false;
    }

    for(int i = 0; i < n; i++) addMaster(masters, names[i]);

    return true;
}

void printMenu()
{
    cout << endl;
    cout << "Меню:" << endl;
    cout << "1 - Додати замовлення" << endl;
    cout << "2 - Журнал замовлень" << endl;
    cout << "3 - Видати замовлення майстру" << endl;
    cout << "4 - Завершити ремонт" << endl;
    cout << "5 - Видалити замовлення" << endl;
    cout << "6 - Скасувати останню дію" << endl;
    cout << "7 - Звіт" << endl;
    cout << "8 - Розвернути журнал" << endl;
    cout << "0 - Вийти" << endl;
    cout << "Ваш вибір: ";
}



int main()
{

    OrderList journal = {nullptr, nullptr, 0};
    PriorityQueue queue = {nullptr, 0};
    MasterRing masters = {nullptr, nullptr, 0};
    ActionStack history = {nullptr};

    int nextId = 101;
    char text[64];
    int choice = -1;

    if(!readMasters(masters))
    {
        clearMasters(masters);
        return 0;
    }

    do
    {
        printMenu();

        if(!readLine(text, 64)) break;

        if(!parseInt(text, choice))
        {
            cout << "Помилка: введіть номер пункту меню" << endl;
            continue;
        }

        switch(choice)
        {
            case 1:
                addOrder(journal, queue, history, nextId);
                break;
            case 2:
                printJournal(journal, queue);
                break;
            case 3:
                assignOrderToMaster(queue, masters);
                break;
            case 4:
                completeOrder(journal, masters);
                break;
            case 5:
                deleteOrder(journal, queue, history);
                break;
            case 6:
                undoLastAction(journal, queue, history);
                break;
            case 7:
                printReport(journal, masters);
                break;
            case 8:
                if(journal.head == nullptr) cout << "Журнал порожній. " << endl;
                else
                {
                    reverseList(journal);
                    cout << "Журнал розвернуто: тепер першим іде замовлення №" << journal.head->order.id << ", останнім №" << journal.tail->order.id << "." << endl;
                }
                break;

            case 0:
                cout << "Вихід з програми..." << endl;
                break;
                
            default:
                cout << "Помилка: оберіть правильний пункт меню." << endl;

        }
    }
    while(choice != 0);

    clearActions(history);
    clearMasters(masters);
    clearQueue(queue);
    clearList(journal);

    return 0;
}
