/*
    Задача: Сервісний центр: черга ремонтів
    Автор: Гайдук Маргарита
    Група: ШІ-12
*/
#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;
enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionType { ADD, REMOVE };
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
    Order data; 
    OrderNode *previous;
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
    Order *order; 
    QNode *next;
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
    ActionType type;
    Order order;
    Action *next;
};
Money operator+(const Money &a, const Money &b)
{
    Money r;
    r.hrn = a.hrn + b.hrn;
    r.kop = a.kop + b.kop;
    if (r.kop >= 100)
    {
        r.kop = r.kop - 100; 
        r.hrn++; 
    }
    return r;
}
Money operator-(const Money &a, const Money &b)
{
    Money r;
    r.hrn = a.hrn - b.hrn;
    r.kop = a.kop - b.kop;
    if (r.kop < 0) 
    {
        r.kop += 100;
        r.hrn--;
    }
    return r;
}
Money operator*(const Money &a, int count)
{
    Money r;
    r.hrn = a.hrn * count;
    r.kop = a.kop * count;
    r.hrn = r.hrn + r.kop / 100; 
    r.kop = r.kop % 100; 
    return r;
}
bool operator<(const Money &a, const Money &b) 
{
    if (a.hrn != b.hrn)
    {
        return a.hrn < b.hrn;
    }
    return a.kop < b.kop; 
}
ostream &operator<<(ostream &os, const Money &value)
{
    os << value.hrn << ".";
    if (value.kop < 10) 
    {
        os << "0";
    }
    os << value.kop; 
    return os;
}
ostream &operator<<(ostream &os, const Order &order)
{
    char dateText[20]; 
    sprintf(dateText, "%02d.%02d.%04d", order.date.day, order.date.month, order.date.year);
    const char *typeText; 
    char details[20];
    if (order.type == DeviceType::PHONE)
    {
        typeText = "PHONE";
        sprintf(details, "IMEI %06d", order.info.imei); 
    }
    else if (order.type == DeviceType::LAPTOP)
    {
        typeText = "LAPTOP";
        sprintf(details, "SN %s", order.info.serial);
    }
    else
    {
        typeText = "TV";
        sprintf(details, "%d inch", order.info.inches);
    }
    const char *statusText;
    if (order.status == Status::WAITING)
    {
        statusText = "WAITING";
    }
    else if (order.status == Status::REPAIR)
    {
        statusText = "REPAIR";
    }
    else
    {
        statusText = "DONE";
    }
    char priceText[20]; 
    sprintf(priceText, "%d.%02d", order.price.hrn, order.price.kop);
    os << left; 
    os << "| " << setw(3) << order.id << " | " << setw(15) << order.client.name << " | " << order.client.phone << " | " << dateText << " | " << setw(6) << typeText << " | " << setw(14) << details << " |  " << order.priority << " | " << setw(7) << statusText << " | " << right << setw(9) << priceText << " |";
    return os;
}
struct NumNode 
{
    Money value; 
    NumNode *next;
};
// Додавання числа на вершину стека
void pushNum(NumNode *&top, const Money &value) 
{
    NumNode *node = new NumNode; 
    node -> value = value; 
    node -> next = top; 
    top = node; 
}
// Забирання числа з вершини стека
Money popNum (NumNode *&top) 
{
    NumNode *old = top; 
    Money value = old -> value; 
    top = top -> next; 
    delete old;
    return value; 
}
// Очищення стека чисел
void clearNums(NumNode *&top)
{
    while (top != nullptr)
    {
        popNum(top); 
    }
}
// Перевірка імені клієнта
bool validName(const char *s)
{
    int len = strlen(s);
    if (len < 1 || len > 15)
    {
        return false;
    }
    for (int i = 0; i < len; i++)
    {
        if (!isalpha(s[i]))
        {
            return false;
        }
    }
    return true;
}
// Перевірка номера телефону
bool validPhone(const char *s)
{
    if (strlen(s) != 10 || s[0] != '0')
    {
        return false;
    }
    for (int i = 0; i < 10; i++)
    {
        if (!isdigit(s[i]))
        {
            return false;
        }
    }
    return true;
}
// Перевірка дати і запис її в структуру
bool validDate(const char *s, Date &d)
{
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.') 
    {
        return false;
    }
    for (int i = 0; i < 10; i++)
    {
        if (i != 2 && i != 5 && !isdigit(s[i])) 
        {
            return false;
        }
    }
    int day = (s[0] - '0') * 10 + (s[1] - '0'); 
    int month = (s[3] - '0') * 10 + (s[4] - '0'); 
    int year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0'); 
    if (year < 2000 || year > 2099 || month < 1 || month > 12 || day < 1)
    {
        return false;
    }
    int maxDay = 31;
    if (month == 4 || month == 6 || month == 9 || month == 11)
    {
        maxDay = 30;
    }
    if (month == 2)
    {
        maxDay = 28;
        if (year % 4 == 0) 
        {
            maxDay = 29;
        }
    }
    if (day > maxDay) 
    {
        return false;
    }
    d.day = day; 
    d.month = month;
    d.year = year;
    return true;
}
// Введення і перевірка даних пристрою
bool deviceInfo(Order &order) 
{
    char line[256]; 
    if (order.type == DeviceType::PHONE)
    {
        cout << "Останні 6 цифр IMEI: ";
        cin.getline(line, 256);
        if (strlen(line) != 6)
        {
            cout << "Помилка: потрібно рівно 6 цифр.\n";
            return false;
        }
        int imei = 0;
        for (int i = 0; i < 6; i++)
        {
            if (!isdigit(line[i]))
            {
                cout << "Помилка: потрібно рівно 6 цифр.\n";
                return false;
            }
            imei = imei * 10 + (line[i] - '0'); 
        }
        order.info.imei = imei; 
    }
    else if (order.type == DeviceType::LAPTOP)
    {
        cout << "Серійний номер: ";
        cin.getline(line, 256);
        if (strlen(line) < 1 || strlen(line) > 11)
        {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр.\n";
            return false;
        }
        for (int i = 0; line[i] != '\0'; i++)
        {
            if (!isupper(line[i]) && !isdigit(line[i]))
            {
                cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр.\n";
                return false;
            }
        }
        strcpy(order.info.serial, line); 
    }
    else
    {
        cout << "Діагональ (дюймів): ";
        cin.getline(line, 256);
        if (strlen(line) < 1 || strlen(line) > 3)
        {
            cout << "Помилка: діагональ має бути числом від 19 до 100.\n";
            return false;
        }
        int inches = 0;
        for (int i = 0; line[i] != '\0'; i++)
        {
            if (!isdigit(line[i]))
            {
                cout << "Помилка: діагональ має бути числом від 19 до 100.\n";
                return false;
            }
            inches = inches * 10 + (line[i] - '0'); 
        }
        if (inches < 19 || inches > 100)
        {
            cout << "Помилка: діагональ має бути числом від 19 до 100.\n";
            return false;
        }
        order.info.inches = inches; 
    }
    return true;
}
// Перетворення тексту на суму в гривнях і копійках
bool parseMoney(const char *word, Money &value) 
{
    int position = 0;
    int hrn = 0;
    int hrnDigits = 0; 
    while (isdigit(word[position])) 
    {
        hrn = hrn * 10 + (word[position] - '0'); 
        hrnDigits++;
        position++;
    }
    if (hrnDigits < 1 || hrnDigits > 6)
    {
        return false;
    }
    int kop = 0;
    if (word[position] == '.') 
    {
        position++;
        int kopDigits = 0; 
        while (isdigit(word[position]))
        {
            kop = kop * 10 + (word[position] - '0');
            kopDigits++;
            position++;
        }
        if (kopDigits < 1 || kopDigits > 2)
        {
            return false;
        }
        if (kopDigits == 1) 
        {
            kop = kop * 10;
        }
    }
    if (word[position] != '\0')
    {
        return false;
    }
    value.hrn = hrn; 
    value.kop = kop;
    return true;
}
// Обчислення вартості за виразом в оберненому польському записі
bool evalRPN(const char *expr, Money &res)
{
    char text[256];
    strcpy(text, expr); 
    NumNode *stackTop = nullptr; 
    int stackSize = 0; 
    char *word = strtok(text, " "); 
    while (word != NULL)
    {
        Money value;
        if (strcmp(word, "+") == 0 || strcmp(word, "-") == 0 || strcmp(word, "*") == 0) 
        {
            if (stackSize < 2)
            {
                cout << "Помилка у виразі: для операції «" << word << "» бракує чисел.\n";
                clearNums(stackTop); 
                return false;
            }
            Money right = popNum(stackTop); 
            Money left = popNum(stackTop); 
            stackSize = stackSize - 2; 
            if (strcmp(word, "+") == 0)
            {
                value = left + right;
            }
            else if (strcmp(word, "-") == 0)
            {
                if (left < right) 
                {
                    cout << "Помилка у виразі: проміжний результат від'ємний.\n";
                    clearNums(stackTop);
                    return false;
                }
                value = left - right;
            }
            else 
            {
                if (right.kop != 0 || right.hrn < 1 || right.hrn > 100) 
                { 
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                    clearNums(stackTop);
                    return false;
                }
                value = left * right.hrn; 
            }
        }
        else 
        {
            if (!parseMoney(word, value)) 
            {
                cout << "Помилка у виразі: «" << word << "» не є числом або операцією.\n";
                clearNums(stackTop);
                return false;
            }
        }
        if (value.hrn > 100000 || value.hrn == 100000 && value.kop > 0)
        {
            cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
            clearNums(stackTop);
            return false;
        }
        pushNum(stackTop, value); 
        stackSize++;
        word = strtok (NULL, " "); 
    }
    if (stackSize == 0) 
    {
        cout << "Помилка у виразі: порожній вираз.\n";
        return false;
    }
    if (stackSize > 1) 
    {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << stackSize << ", а має бути одне.\n";
        clearNums(stackTop);
        return false;
    }
    Money finalValue = popNum(stackTop); 
    if (finalValue.hrn == 0 && finalValue.kop == 0) 
    {
        cout << "Помилка у виразі: вартість не може дорівнювати 0.00 грн.\n";
        return false;
    }
    res = finalValue;
    return true;
}
// Додавання замовлення в кінець журналу
OrderNode *appendOrder(OrderList &list, const Order &order)
{
    OrderNode *newNode = new OrderNode;
    newNode ->data = order; 
    newNode ->previous = list.tail; 
    newNode ->next = nullptr;
    if (list.tail == nullptr) 
    {
        list.head = newNode; 
    }
    else
    {
        list.tail ->next = newNode; 
    }
    list.tail = newNode; 
    list.size++;
    return newNode;
}
// Додавання замовлення в чергу за пріоритетом
void insertQueue(QNode *&queue, Order *order) 
{
    QNode *newQNode = new QNode; 
    newQNode -> order = order; 
    newQNode -> next = nullptr;
    if (queue == nullptr || order ->priority > queue ->order-> priority) 
    {
        newQNode->next = queue; 
        queue = newQNode; 
        return;
    }
    QNode *current = queue; 
    while (current -> next != nullptr && current ->next->order->priority >= order -> priority) 
    {
        current = current ->next; 
    }
    newQNode ->next = current ->next; 
    current ->next = newQNode;
}
// Підрахунок замовлень у черзі
int countQueue(QNode *queue) 
{
    int count = 0;
    QNode *current = queue; 
    while (current != nullptr)
    {
        count++;
        current = current ->next;
    }
    return count;
}
// Додавання дії в стек історії
void pushAction(Action *&actions, ActionType type, const Order &order) 
{
    Action *newAction = new Action;
    newAction ->type = type; 
    newAction -> order = order; 
    newAction ->next = actions; 
    actions = newAction; 
}
// Додавання нового замовлення
void addOrder(OrderList &list, QNode *&queue, Action *&actions, int &nextId)
{
    char line[256];
    Order newOrder;
    cout << "Ім'я клієнта: ";
    cin.getline(line, 256);
    if (!validName(line))
    {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return;
    }
    strcpy(newOrder.client.name, line);
    cout << "Телефон (10 цифр): ";
    cin.getline(line,256);
    if (!validPhone(line))
    {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return;
    }
    strcpy(newOrder.client.phone, line);
    cout << "Дата прийому (ДД.ММ.РРРР): ";
    cin.getline(line, 256);
    if (!validDate(line, newOrder.date))
    {
        cout << "Помилка: некоректна дата.\n";
        return;
    }
    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    cin.getline(line, 256);
    if (strlen(line) != 1 || line[0] < '1' || line[0] > '3')
    {
        cout << "Помилка: тип має бути 1, 2 або 3.\n";
        return;
    }
    if (line[0] == '1')
    {
        newOrder.type = DeviceType::PHONE;
    }
    else if (line[0] == '2')
    {
        newOrder.type = DeviceType::LAPTOP;
    }
    else
    {
        newOrder.type = DeviceType::TV;
    }
    if (!deviceInfo(newOrder))
    {
        return;
    }
    cout << "Опис несправності: ";
    cin.getline(line,256);
    if (strlen(line) < 1 || strlen(line) > 80)
    {
        cout << "Помилка: опис має містити від 1 до 80 байтів.\n";
        return;
    }
    strcpy(newOrder.problem, line); 
    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    cin.getline(line, 256);
    if (strlen (line) != 1 || line[0] < '1' || line[0] > '3')
    {
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return;
    }
    newOrder.priority = line[0] - '0'; 
    cout << "Вартість (обернений польський запис): ";
    cin.getline(line, 256);
    if (!evalRPN(line, newOrder.price))
    {
        return;
    }
    newOrder.id = nextId; 
    nextId++;
    newOrder.status = Status::WAITING; 
    strcpy(newOrder.master, ""); 
    OrderNode *newNode = appendOrder(list, newOrder);
    insertQueue(queue, &newNode -> data);
    pushAction(actions, ActionType::ADD, newOrder);
    cout << "Замовлення №" << newOrder.id << " додано: вартість " << newOrder.price << " грн, у черзі на ремонт: " << countQueue(queue) << ".\n";
}
// Вивід журналу замовлень
void showJournal(const OrderList &list, QNode *queue)
{
    if (list.head == nullptr)
    {
        cout << "Журнал порожній.\n";
        return;
    }
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n";
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    OrderNode *current = list.head; 
    while (current != nullptr)
    {
        cout << current ->data << "\n"; 
        current = current -> next;
    }
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    int queueSize = 0; 
    QNode *queueNode = queue; 
    while (queueNode != nullptr)
    {
        queueSize++;
        queueNode = queueNode -> next;
    }
    cout << "Усього замовлень: " << list.size << ", у черзі на ремонт: " << queueSize << "\n"; 
}
// Створення кільцевого списку майстрів
Master *createRing(char names[5][24], int n) 
{ 
    Master *first = nullptr; 
    Master *last = nullptr;
    for (int i = 0; i < n; i++)
    {
        Master *newMaster = new Master; 
        strcpy(newMaster -> name, names[i]); 
        newMaster -> done = 0; 
        newMaster -> revenue.hrn = 0; 
        newMaster -> revenue.kop = 0;
        newMaster -> next = nullptr;
        if (first == nullptr) 
        {
            first = newMaster; 
        }
        else
        {
            last -> next = newMaster; 
        }
        last = newMaster;
    }
    last ->next = first; 
    return first; 
}
// Забирання першого замовлення з черги
Order *popQueue(QNode *&queue) 
{
    QNode *old = queue;  
    Order *order = old -> order; 
    queue = queue -> next;
    delete old;
    return order;
}
// Передача замовлення наступному майстру
void giveOrder(QNode *&queue, Master *&nextMaster)
{
    if (queue == nullptr)
    {
        cout << "Черга на ремонт порожня.\n";
        return;
    }
    Order *order = popQueue(queue); 
    order ->status = Status::REPAIR; 
    strcpy(order->master, nextMaster -> name); 
    nextMaster = nextMaster -> next;
    cout << "Замовлення №" << order-> id << " (пріоритет " << order -> priority << ") передано майстру " << order ->master << ". Несправність: " << order -> problem << "\n";
    cout << "У черзі залишилось: " << countQueue(queue) << "\n";
}
// Пошук замовлення в журналі за номером
OrderNode *findById(const OrderList &list, int id) 
{
    OrderNode *current = list.head; 
    while (current != nullptr)
    {
        if (current -> data.id == id) 
        {
            return current; 
        }
        current = current -> next;
    }
    return nullptr;
}
// Завершення ремонту замовлення
void finishRepair(OrderList &list, Master *ring)
{
    char line[256];
    cout << "Номер замовлення: ";
    cin.getline(line, 256);
    int len = strlen(line);
    if (len < 1 || len > 9) 
    {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return;
    }
    int id = 0;
    for (int i = 0; i < len; i++)
    {
        if (!isdigit(line[i]))
        {
            cout << "Помилка: номер замовлення має бути цілим числом.\n";
            return;
        }
        id = id * 10 + (line[i] - '0'); 
    }
    OrderNode *node = findById(list, id);
    if (node == nullptr)
    {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    if (node -> data.status == Status::WAITING) 
    {
        cout << "Замовлення №" << id << " ще не передано майстру.\n";
        return;
    }
    if (node -> data.status == Status::DONE)
    {
        cout << "Замовлення №" << id << " уже завершено.\n";
        return;
    }
    Master *master = ring;
    do
    {
        if (strcmp(master -> name, node -> data.master) == 0) 
        {
            break;
        }
        master = master ->next;
    } while (master != ring); 
    node -> data.status = Status::DONE; 
    master -> done++; 
    master -> revenue = master -> revenue + node -> data.price; 
    cout << "Ремонт замовлення №" << id << " завершено. Майстер " << master-> name << ": виконано " << master -> done << ", виручка " << master -> revenue << " грн.\n";
}
// Видалення замовлення з черги
void removeFromQueue(QNode *&queue, Order *order)
{
    if (queue == nullptr)
    {
        return;
    }
    if (queue -> order == order)
    {
        QNode *old = queue; 
        queue = queue -> next;
        delete old;
        return;
    }
    QNode *current = queue; 
    while (current -> next != nullptr && current -> next -> order != order) 
    {
        current = current -> next;
    }
    if (current -> next != nullptr) 
    {
        QNode *old = current ->next;
        current -> next = old ->next; 
        delete old;
    }
}
// Видалення вузла з журналу
void removeNode(OrderList &list, OrderNode *node) 
{
    if (node -> previous == nullptr) 
    {
        list.head = node -> next; 
    }
    else
    {
        node -> previous -> next = node -> next; 
    }
    if (node -> next == nullptr) 
    {
        list.tail = node -> previous; 
    }
    else
    {
        node -> next -> previous = node -> previous;
    }
    delete node;
    list.size--;
}
// Видалення замовлення за номером
void deleteOrder(OrderList &list, QNode *&queue, Action *&actions)
{
    char line[256];
    cout << "Номер замовлення: ";
    cin.getline(line, 256);
    int len = strlen(line);
    if (len < 1 || len > 9) 
    {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return;
    }
    int id = 0;
    for (int i = 0; i < len; i++)
    {
        if (!isdigit(line[i]))
        {
            cout << "Помилка: номер замовлення має бути цілим числом.\n";
            return;
        }
        id = id * 10 + (line[i] - '0');
    }
    OrderNode *node = findById(list, id);
    if (node == nullptr)
    {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    if (node -> data.status != Status::WAITING)
    {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return;
    }
    Order copy = node -> data; 
    removeFromQueue(queue, &node -> data); 
    pushAction(actions, ActionType::REMOVE, copy);
    removeNode(list, node); 
    cout << "Замовлення №" << id << " видалено. У журналі: " << list.size << ", у черзі: " << countQueue(queue) << ".\n";
}
// Скасування останньої дії
void undoAction(OrderList &list, QNode *&queue, Action *&actions)
{
    if (actions == nullptr)
    {
        cout << "Немає дій для скасування.\n";
        return;
    }
    Action *top = actions; 
    actions = actions -> next; 
    if (top -> type == ActionType::ADD) 
    {
        OrderNode *node = findById(list, top -> order.id); 
        if (node -> data.status != Status::WAITING) 
        {
            cout << "Додавання замовлення №" << top -> order.id << " скасувати неможливо: його вже передано майстру.\n";
        }
        else
        {
            removeFromQueue(queue, &node -> data); 
            removeNode(list, node);
            cout << "Скасовано додавання замовлення №" << top -> order.id << ": його вилучено з журналу і з черги.\n";
        }
    }
    else
    { 
        OrderNode *node = appendOrder(list, top -> order); 
        insertQueue(queue, &node -> data); 
        cout << "Скасовано видалення замовлення №" << top -> order.id << ": його повернуто в кінець журналу і в чергу.\n";
    }
    delete top;
}
// Рекурсивний підрахунок виручки за завершеними ремонтами
Money revenue(const OrderNode *p) 
{ 
    if (p == nullptr)
    {
        Money zero; 
        zero.hrn = 0;
        zero.kop = 0;
        return zero;
    }
    Money rest = revenue(p -> next); 
    if (p-> data.status == Status::DONE)
    {
        return rest + p -> data.price; 
    }
    return rest; 
}
// Вивід звіту
void report(const OrderList &list, Master *nextMaster)
{
    if (list.size == 0)
    {
        cout << "Журнал порожній.\n";
        return;
    }
    Order **arr = new Order*[list.size];
    OrderNode *current = list.head; 
    int index = 0;
    while (current != nullptr)
    {
        arr[index] = &current -> data; 
        index++; 
        current = current -> next;
    }
    for (int i = 0; i < list.size - 1; i++)
    {
        for (int j = 0; j < list.size - 1 - i; j++)
        {
            Order *first = arr[j]; 
            Order *second = arr[j + 1];
            bool needSwap = false;
            if (first -> price < second -> price) 
            {
                needSwap = true;
            }
            else if (first -> price.hrn == second -> price.hrn && first -> price.kop == second -> price.kop) 
            {
                if (first -> id > second -> id) 
                {
                    needSwap = true;
                }
            }
            if (needSwap)
            {
                arr[j] = second;
                arr[j + 1] = first;
            }
        }
    }
    cout << "Замовлення за вартістю:\n";
    for (int i = 0; i < list.size; i++)
    {
        cout << "№" << arr[i] -> id << " " << arr[i] -> price << " грн ";
        if (arr[i] -> status == Status::WAITING)
        {
            cout << "WAITING\n";
        }
        else if (arr[i] -> status == Status::REPAIR)
        {
            cout << "REPAIR\n";
        }
        else
        {
            cout << "DONE\n";
        }
    }
    Money difference = arr[0] -> price - arr[list.size - 1] -> price; 
    cout << "Різниця між найдорожчим і найдешевшим: " << difference << " грн\n";
    delete[] arr;
    cout << "Виручка за завершеними ремонтами: " << revenue(list.head) << " грн\n";
    cout << "Майстри, починаючи з наступного в черзі:\n";
    Master *master = nextMaster; 
    do
    {
        cout << master -> name << " виконано: " << master -> done << ", виручка: " << master -> revenue << " грн\n";
        master = master -> next;
    } while (master != nextMaster);
}
// Розворот журналу на місці
void reverseJournal(OrderList &list)
{
    if (list.head == nullptr)
    {
        cout << "Журнал порожній.\n";
        return;
    }
    OrderNode *current = list.head;
    while (current != nullptr)
    {
        OrderNode *oldNext = current -> next; 
        current -> next = current -> previous; 
        current -> previous = oldNext; 
        current = oldNext; 
    }
    OrderNode *temp = list.head; 
    list.head = list.tail; 
    list.tail = temp; 
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head -> data.id << ", останнім №" << list.tail -> data.id << ".\n";
}
// Очищення журналу
void clearJournal(OrderList &list)
{
    OrderNode *current = list.head;
    while (current != nullptr)
    {
        OrderNode *old = current; 
        current = current -> next; 
        delete old; 
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}
// Очищення черги
void clearQueue(QNode *&queue)
{
    while (queue != nullptr)
    {
        QNode *old = queue;
        queue = queue -> next;
        delete old;
    }
}
// Очищення стека дій
void clearActions(Action *&actions)
{
    while (actions != nullptr)
    {
        Action *old = actions;
        actions = actions -> next;
        delete old;
    }
}
// Очищення кільця майстрів
void clearRing(Master *&ring)
{
    Master *current = ring -> next;
    while (current != ring)
    {
        Master *old = current;
        current = current -> next;
        delete old;
    }
    delete ring;
    ring = nullptr;
}
int main() {
    char line[256];
    int n;
    cout << "Кількість майстрів (від 1 до 5): ";
    cin.getline(line, 256);
    if (strlen(line) != 1 || line[0] < '1' || line[0] > '5')
    {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5.\n";
        return 1;
    }
    n = line[0] - '0';
    char names[5][24]; 
    cout << "Імена майстрів через пробіл: ";
    cin.getline(line,256);
    int count = 0;
    char *word = strtok(line, " ");
    while (word != NULL) 
    {
        if (count == n || strlen(word) > 23) 
        {
            cout << "Помилка: кількість імен має дорівнювати " << n << ", кожне ім'я з латинських літер, до 23 символів.\n";
            return 1;
        }
        strcpy(names[count], word); 
        count++;
        word = strtok(NULL, " ");
    }
    if (count != n)
    {
        cout << "Помилка: кількість імен має дорівнювати " << n << ", кожне ім'я з латинських літер, до 23 символів.\n";
        return 1;
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; names[i][j] != '\0'; j++) 
        {
            if (!isalpha(names[i][j]))
            {
                cout << "Помилка: кількість імен має дорівнювати " << n << ", кожне ім'я з латинських літер, до 23 символів.\n";
                return 1;
            }
        }
    }
    for (int i = 0; i < n - 1; i++) 
    {
        for (int j = i + 1; j < n; j++) 
        {
            if (strcmp(names[i], names[j]) == 0)
            {
                cout << "Помилка: імена майстрів не повинні повторюватися.\n";
                return 1;
            }
        }
    }
    OrderList list;
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
    QNode *queue = nullptr;
    Action *actions = nullptr;
    Master *nextMaster = createRing(names, n);
    int nextId = 101;
    int choice;
    do
    {
        choice = -1;
        cout << "\n--- Меню ---\n" << endl;
        cout << "1 - Додати замовлення\n";
        cout << "2 - Журнал замовлень\n";
        cout << "3 - Видати замовлення майстру\n";
        cout << "4 - Завершити ремонт\n";
        cout << "5 - Видалити замовлення\n";
        cout << "6 - Скасувати останню дію\n";
        cout << "7 - Звіт\n";
        cout << "8 - Розвернути журнал\n";
        cout << "0 - Вийти\n";
        cout << "Ваш вибір: "; 
        if (!cin.getline(line, 256))
        {
            break;
        }
        if (!isdigit(line[0]))
        {
            cout << "Помилка: введіть номер пункту меню.\n";
        }
        else if (strlen(line) != 1 || line[0] > '8')
        {
            cout << "Помилка: пункту " << line << " немає в меню.\n";
        }
        else
        {
            choice = line[0] - '0';
        }
        switch (choice)
        {
            case 1: addOrder(list, queue, actions, nextId); break;
            case 2: showJournal(list, queue); break;
            case 3: giveOrder(queue, nextMaster); break;
            case 4: finishRepair(list, nextMaster); break;
            case 5: deleteOrder(list, queue, actions); break;
            case 6: undoAction(list, queue, actions); break;
            case 7: report(list, nextMaster); break;
            case 8: reverseJournal(list); break;
        }
    } while (choice !=0);
    clearJournal(list);
    clearQueue(queue);
    clearActions(actions);
    clearRing(nextMaster);
    return 0;
}