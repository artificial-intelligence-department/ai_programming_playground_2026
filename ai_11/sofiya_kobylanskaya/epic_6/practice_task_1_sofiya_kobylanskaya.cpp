#include <iostream>
#include <cstring>
#include <iomanip>
#include <cstdio>
using namespace std;

struct Client
{
    char name[16];
    char phone[11];
};

struct Date
{
    int day;
    int month;
    int year;
};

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

struct Money
{
    int hrn;
    int kop;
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
    DELETE
};

struct Order
{
    int id;
    Client person;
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
    Order *repairOrder;
    QNode *next;
};

struct Master
{
    char name[24];
    int completed;
    Money revenue;
    Master *next;
};

struct Action
{
    ActionType type;
    Order savedOrder;
    Action *next;
};

struct StackNode
{
    Money value;
    StackNode *next;
};

// добавляет в стек
void push(StackNode *&top, const Money &number)
{
    StackNode *node = new StackNode; // Створюємо новий елемент
    node->value = number;            // Записуємо грошову суму
    node->next = top;                // Зберігаємо адресу попереднього елемента
    top = node;                      // Оновлюємо вершину стеку
}

// убирает из стека
bool pop(StackNode *&top, Money &number)
{
    if (top == nullptr)
    {
        return false;
    }
    number = top->value;
    StackNode *temp = top;
    top = top->next;
    delete temp;
    return true;
}

void clearStack(StackNode *&top)
{
    Money number;
    while (pop(top, number))
    {
    }
}

Money operator+(const Money &a, const Money &b)
{
    Money money;
    money.hrn = a.hrn + b.hrn;
    money.kop = a.kop + b.kop;

    money.hrn = money.hrn + (money.kop / 100);
    money.kop = money.kop % 100;

    return money;
}

Money operator-(const Money &a, const Money &b)
{
    Money money;
    money.hrn = a.hrn - b.hrn;
    money.kop = a.kop - b.kop;

    if (money.kop < 0)
    {
        money.hrn = money.hrn - 1;
        money.kop = money.kop + 100;
    }

    return money;
}

Money operator*(const Money &a, int b)
{
    Money money;
    money.hrn = a.hrn * b;
    money.kop = a.kop * b;

    money.hrn = money.hrn + (money.kop / 100);
    money.kop = money.kop % 100;

    return money;
}

bool operator<(const Money &a, const Money &b)
{
    bool result = false;
    if (a.hrn < b.hrn)
    {
        result = true;
    }
    if (a.hrn == b.hrn)
    {
        if (a.kop < b.kop)
        {
            result = true;
        }
    }
    return result;
}

ostream &operator<<(ostream &os, const Money &a)
{
    os << a.hrn << ".";

    if (a.kop < 10)
    {
        os << "0";
    }

    os << a.kop;

    return os;
}

ostream &operator<<(ostream &os, const Order &order)
{
    char dateText[11];
    sprintf(dateText, "%02d.%02d.%04d", order.date.day, order.date.month, order.date.year);

    const char *deviceName;
    char details[15];
    if (order.type == DeviceType::PHONE)
    {
        deviceName = "PHONE";
        sprintf(details, "IMEI %06d", order.info.imei);
    }
    else if (order.type == DeviceType::LAPTOP)
    {
        deviceName = "LAPTOP";
        sprintf(details, "SN %s", order.info.serial);
    }
    else
    {
        deviceName = "TV";
        sprintf(details, "%d inch", order.info.inches);
    }

    const char *statusName;
    if (order.status == Status::WAITING)
    {
        statusName = "WAITING";
    }
    else if (order.status == Status::REPAIR)
    {
        statusName = "REPAIR";
    }
    else
    {
        statusName = "DONE";
    }

    char priceText[10];
    sprintf(priceText, "%d.%02d", order.price.hrn, order.price.kop);

    os << "| " << left << setw(3) << order.id
       << " | " << setw(15) << order.person.name
       << " | " << setw(10) << order.person.phone
       << " | " << setw(10) << dateText
       << " | " << setw(6) << deviceName
       << " | " << setw(14) << details
       << " | " << setw(2) << order.priority
       << " | " << setw(7) << statusName
       << " | " << right << setw(9) << priceText
       << " |";

    return os;
}

// Обчислення вартості ремонту
bool evalRPN(const char *expression, Money &result)
{
    StackNode *top = nullptr;
    int i = 0;
    Money maxPrice = {100000, 0};
    Money zero = {0, 0};

    while (expression[i] != '\0')
    {
        if (expression[i] == ' ')
        {
            i++;
            continue;
        }

        if (expression[i] >= '0' && expression[i] <= '9')
        {
            Money number = {0, 0};
            int hrnDigits = 0;

            while (expression[i] >= '0' && expression[i] <= '9')
            {
                hrnDigits++;

                if (hrnDigits > 6)
                {
                    clearStack(top);
                    return false;
                }

                number.hrn = number.hrn * 10 + (expression[i] - '0');
                i++;
            }

            if (expression[i] == '.')
            {
                i++;
                int kopDigits = 0;

                while (expression[i] >= '0' && expression[i] <= '9')
                {
                    kopDigits++;

                    if (kopDigits > 2)
                    {
                        clearStack(top);
                        return false;
                    }

                    number.kop = number.kop * 10 + (expression[i] - '0');
                    i++;
                }

                if (kopDigits == 0)
                {
                    clearStack(top);
                    return false;
                }

                if (kopDigits == 1)
                {
                    number.kop = number.kop * 10;
                }
            }

            if (maxPrice < number)
            {
                clearStack(top);
                return false;
            }

            if (expression[i] != ' ' && expression[i] != '\0')
            {
                clearStack(top);
                return false;
            }

            push(top, number);
        }
        else if (expression[i] == '+' ||
                 expression[i] == '-' ||
                 expression[i] == '*')
        {
            char operation = expression[i];
            i++;

            if (expression[i] != ' ' && expression[i] != '\0')
            {
                clearStack(top);
                return false;
            }

            Money first;
            Money second;

            if (!pop(top, second) || !pop(top, first))
            {
                clearStack(top);
                return false;
            }

            Money calculation;

            if (operation == '+')
            {
                calculation = first + second;
            }
            else if (operation == '-')
            {
                calculation = first - second;
            }
            else if (operation == '*')
            {
                if (second.kop != 0 || second.hrn < 1 || second.hrn > 100)
                {
                    clearStack(top);
                    return false;
                }

                calculation = first * second.hrn;
            }
            if (calculation < zero || maxPrice < calculation)
            {
                clearStack(top);
                return false;
            }

            push(top, calculation);
        }
        else
        {
            clearStack(top);
            return false;
        }
    }

    Money finalPrice;

    if (!pop(top, finalPrice))
    {
        return false;
    }

    if (top != nullptr || (finalPrice.hrn == 0 && finalPrice.kop == 0))
    {
        clearStack(top);
        return false;
    }

    result = finalPrice;
    return true;
}

// Додавання нового замовлення в кінець журналу
void appendOrder(OrderList &journal, const Order &newOrder)
{
    // Створюємо новий вузол у динамічній пам'яті
    OrderNode *node = new OrderNode;

    node->data = newOrder;     // Копіюємо всі дані замовлення
    node->prev = journal.tail; // Попереднім вузлом буде останній вузол журналу
    node->next = nullptr;      // Після нового вузла поки немає інших вузлів

    // Перевіряємо, чи журнал порожній
    if (journal.tail == nullptr)
    {
        journal.head = node; // Новий вузол стає першим у журналі
    }
    else
    {
        journal.tail->next = node; // Вказівник next старого останнього вузла тепер вказує на новий вузол
    }

    journal.tail = node; // Новий вузол стає останнім у журналі
    journal.size++;
}

OrderNode *findById(const OrderList &list, int id)
{
    OrderNode *current = list.head;
    while (current != nullptr)
    {
        if (current->data.id == id)
        {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

void removeFromJournal(OrderList &journal, OrderNode *node)
{
    if (node->prev != nullptr)
    {
        node->prev->next = node->next;
    }
    else
    {
        journal.head = node->next;
    }

    if (node->next != nullptr)
    {
        node->next->prev = node->prev;
    }
    else
    {
        journal.tail = node->prev;
    }

    delete node;
    journal.size--;
}

// Звільнення динамічної пам'яті журналу
void clearJournal(OrderList &journal)
{
    while (journal.head != nullptr)
    {
        // Зберігаємо адресу першого вузла
        OrderNode *temp = journal.head;

        // Переміщуємо голову журналу на наступний вузол
        journal.head = journal.head->next;

        // Звільняємо пам'ять попереднього вузла
        delete temp;
    }

    // Обнуляємо вказівник на останній вузол
    journal.tail = nullptr;

    // Обнуляємо кількість замовлень
    journal.size = 0;
}

// Додавання замовлення до черги з урахуванням його пріоритету
void addToQueue(QNode *&firstInQueue, int &ordersInQueue, Order *repairOrder)
{
    // Створюємо новий вузол черги в динамічній пам'яті
    QNode *node = new QNode;

    node->repairOrder = repairOrder; // Зберігаємо адресу замовлення з журналу
    node->next = nullptr;            // Наступного вузла поки немає

    // Якщо черга порожня або нове замовлення має вищий пріоритет за перше
    if (firstInQueue == nullptr ||
        repairOrder->priority > firstInQueue->repairOrder->priority)
    {
        node->next = firstInQueue; // З'єднуємо новий вузол зі старим першим вузлом
        firstInQueue = node;       // Новий вузол стає першим у черзі
    }
    else
    {
        // Створюємо вказівник для переміщення по черзі
        QNode *current = firstInQueue;

        // Рухаємося по черзі, поки наступне замовлення існує
        // та має вищий або однаковий пріоритет із новим замовленням
        while (current->next != nullptr &&
               current->next->repairOrder->priority >= repairOrder->priority)
        {
            current = current->next; // Переходимо до наступного вузла
        }

        // З'єднуємо новий вузол із наступним вузлом поточного
        node->next = current->next;

        // Вставляємо новий вузол після поточного
        current->next = node;
    }

    ordersInQueue++;
}

Order *takeFromQueue(QNode *&firstInQueue, int &ordersInQueue)
{
    if (firstInQueue == nullptr)
    {
        return nullptr;
    }

    Order *repairOrder = firstInQueue->repairOrder;

    QNode *temp = firstInQueue;
    firstInQueue = firstInQueue->next;

    delete temp;
    ordersInQueue--;

    return repairOrder;
}

void removeFromQueue(QNode *&firstInQueue, int &ordersInQueue, int id)
{
    QNode *current = firstInQueue;
    QNode *previous = nullptr;

    while (current != nullptr)
    {
        if (current->repairOrder->id == id)
        {
            if (previous == nullptr)
            {
                firstInQueue = current->next;
            }
            else
            {
                previous->next = current->next;
            }

            delete current;
            ordersInQueue--;
            return;
        }

        previous = current;
        current = current->next;
    }
}

// Звільнення динамічної пам'яті черги замовлень
void clearQueue(QNode *&firstInQueue, int &ordersInQueue)
{
    while (firstInQueue != nullptr)
    {
        // Зберігаємо адресу першого вузла черги
        QNode *temp = firstInQueue;

        // Переміщуємо вказівник на наступний вузол
        firstInQueue = firstInQueue->next;

        // Звільняємо пам'ять попереднього вузла
        delete temp;
    }

    ordersInQueue = 0;
}

void pushAction(Action *&lastAction, ActionType type, const Order &savedOrder)
{
    // Створення нового вузла стеку дій
    Action *node = new Action;

    // Збереження типу дії та копії замовлення
    node->type = type;
    node->savedOrder = savedOrder;

    // Зв'язування нового вузла з попередньою дією
    node->next = lastAction;

    // Оновлення вершини стеку
    lastAction = node;
}

bool takeLastAction(Action *&lastAction, ActionType &type, Order &savedOrder)
{
    // Перевірка, чи є у стеку збережені дії
    if (lastAction == nullptr)
    {
        return false;
    }

    // Копіювання типу останньої дії та збереженого замовлення
    type = lastAction->type;
    savedOrder = lastAction->savedOrder;

    // Збереження адреси вузла, який потрібно видалити
    Action *temp = lastAction;

    // Переміщення вершини стеку на попередню дію
    lastAction = lastAction->next;

    // Видалення вузла та звільнення пам'яті
    delete temp;

    return true;
}

// Звільнення динамічної пам'яті стеку дій
void clearActions(Action *&lastAction)
{
    // Видаляємо вузли, поки стек не стане порожнім
    while (lastAction != nullptr)
    {
        // Зберігаємо адресу верхнього вузла стеку
        Action *temp = lastAction;

        // Переміщуємо вказівник на наступну дію
        lastAction = lastAction->next;

        // Звільняємо пам'ять попереднього вузла
        delete temp;
    }
}

void addOrder(int &nextId, OrderList &journal, QNode *&firstInQueue, int &ordersInQueue, Action *&lastAction)
{
    Client person;

    cout << "Ім'я клієнта: " << endl;
    if (!cin.getline(person.name, 16))
    {
        cout << "Помилка! Ім'я занадто довге." << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }
    if (person.name[0] == '\0')
    {
        cout << "Помилка! Ім'я не може бути порожнім." << endl;
        return;
    }
    for (int i = 0; person.name[i] != '\0'; i++)
    {
        if ((person.name[i] < 'a' || person.name[i] > 'z') &&
            (person.name[i] < 'A' || person.name[i] > 'Z'))
        {
            cout << "Помилка! Ім'я має містити лише латинські літери." << endl;
            return;
        }
    }
    cout << "Телефон клієнта(10 цифр): " << endl;
    if (!cin.getline(person.phone, 11))
    {
        cout << "Помилка! Телефон занадто довгий." << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }
    if (strlen(person.phone) != 10)
    {
        cout << "Помилка! Телефон має містити рівно 10 цифр." << endl;
        return;
    }
    for (int i = 0; i < 10; i++)
    {
        if (person.phone[i] < '0' || person.phone[i] > '9')
        {
            cout << "Помилка! Телефон має містити лише цифри." << endl;
            return;
        }
    }
    if (person.phone[0] != '0')
    {
        cout << "Помилка! Телефон має починатися з нуля." << endl;
        return;
    }

    Date date;
    char inputDate[11];
    cout << "Дата прийому (ДД.ММ.РРРР): " << endl;
    if (!cin.getline(inputDate, 11))
    {
        cout << "Помилка! Дата занадто довга." << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }
    if (strlen(inputDate) != 10)
    {
        cout << "Помилка! Дата має містити рівно 10 символів." << endl;
        return;
    }
    if (inputDate[2] != '.' || inputDate[5] != '.' || inputDate[0] > '3' || inputDate[3] > '1' || inputDate[6] != '2' || inputDate[7] != '0')
    {
        cout << "Помилка! Некоректний формат дати." << endl;
        return;
    }
    if (inputDate[0] == '3')
    {
        if (inputDate[1] > '1')
        {
            cout << "Помилка! Некоректний формат дати." << endl;
            return;
        }
    }
    if (inputDate[3] == '1')
    {
        if (inputDate[4] > '2')
        {
            cout << "Помилка! Некоректний формат дати." << endl;
            return;
        }
    }
    if (inputDate[0] == '0')
    {
        if (inputDate[1] < '1')
        {
            cout << "Помилка! Некоректний формат дати." << endl;
            return;
        }
    }
    if (inputDate[3] == '0')
    {
        if (inputDate[4] < '1')
        {
            cout << "Помилка! Некоректний формат дати." << endl;
            return;
        }
    }
    for (int i = 0; i < 10; i++)
    {
        if (i != 2 && i != 5)
        {
            if (inputDate[i] < '0' || inputDate[i] > '9')
            {
                cout << "Дата має містити лише цифри." << endl;
                return;
            }
        }
    }

    date.day = (inputDate[0] - '0') * 10 + (inputDate[1] - '0');
    date.month = (inputDate[3] - '0') * 10 + (inputDate[4] - '0');
    date.year = (inputDate[6] - '0') * 1000 + (inputDate[8] - '0') * 10 + (inputDate[9] - '0');
    // int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (date.month == 4 || date.month == 6 || date.month == 9 || date.month == 11)
    {
        if (date.day > 30)
        {
            cout << "Помилка! Некоректний формат дати." << endl;
            return;
        }
    }
    if (date.month == 2)
    {
        if (date.day > 29 || (date.day == 29 && date.year % 4 != 0))
        {
            cout << "Помилка! Некоректна дата." << endl;
            return;
        }
    }

    DeviceType type;
    char inputType[2];

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): " << endl;
    if (!cin.getline(inputType, 2))
    {
        cout << "Помилка! Некоректний тип пристрою." << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }
    if (inputType[0] < '1' || inputType[0] > '3')
    {
        cout << "Помилка! Некоректний тип пристрою." << endl;
        return;
    }
    if (inputType[0] == '1')
    {
        type = DeviceType::PHONE;
    }
    if (inputType[0] == '2')
    {
        type = DeviceType::LAPTOP;
    }
    if (inputType[0] == '3')
    {
        type = DeviceType::TV;
    }

    DeviceInfo info;
    if (type == DeviceType::PHONE)
    {
        char inputImei[7];
        cout << "Введіть IMEI телефона (6 цифр):" << endl;
        if (!(cin.getline(inputImei, 7)))
        {
            cout << "Помилка! Некоректний IMEI." << endl;
            cin.clear();
            cin.ignore(1000, '\n');
            return;
        }
        if (strlen(inputImei) != 6)
        {
            cout << "Помилка! IMEI має бути довжиною 6 цифр." << endl;
            return;
        }
        for (int i = 0; i < 6; i++)
        {
            if (inputImei[i] < '0' || inputImei[i] > '9')
            {
                cout << "Помилка! В IMEI має бути тільки цифри." << endl;
                return;
            }
        }
        info.imei = 0;

        for (int i = 0; i < 6; i++)
        {
            info.imei = info.imei * 10 + (inputImei[i] - '0');
        }
    }

    if (type == DeviceType::LAPTOP)
    {
        info.serial[0] = '\0';
        cout << "Введіть серійний номер ноутбука: " << endl;
        if (!(cin.getline(info.serial, 12)))
        {
            cout << "Помилка! Некоректний серійний номер." << endl;
            cin.clear();
            cin.ignore(1000, '\n');
            return;
        }
        if (strlen(info.serial) < 1 || strlen(info.serial) > 11)
        {
            cout << "Помилка! Серійний номер має містити від 1 до 11 символів." << endl;
            return;
        }
        for (int i = 0; i < strlen(info.serial); i++)
        {
            if ((info.serial[i] < '0' || info.serial[i] > '9') &&
                (info.serial[i] < 'A' || info.serial[i] > 'Z'))
            {
                cout << "Помилка! Серійний номер має містити лише великі латинські літери та цифри." << endl;
                return;
            }
        }
    }

    if (type == DeviceType::TV)
    {
        char inputInches[4];
        cout << "Введіть діагональ телевізора (19-100 дюймів): " << endl;
        if (!(cin.getline(inputInches, 4)))
        {
            cout << "Помилка! Некоректна діагональ телевізора." << endl;
            cin.clear();
            cin.ignore(1000, '\n');
            return;
        }
        for (int i = 0; i < strlen(inputInches); i++)
        {
            if (inputInches[i] < '0' || inputInches[i] > '9')
            {
                cout << "Помилка! Діагональ має бути тільки цифрами." << endl;
                return;
            }
        }
        info.inches = 0;
        for (int i = 0; i < strlen(inputInches); i++)
        {
            info.inches = info.inches * 10 + (inputInches[i] - '0');
        }
        if (info.inches < 19 || info.inches > 100)
        {
            cout << "Помилка! Діагональ телевізора має бути від 19 до 100." << endl;
            return;
        }
    }

    char problem[81];
    cout << "Опишіть несправність:" << endl;
    if (!(cin.getline(problem, 81)))
    {
        cout << "Помилка! Некоректна кількість байтів." << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }
    if (strlen(problem) < 1 || strlen(problem) > 80)
    {
        cout << "Помилка! Некоректна кількість байтів." << endl;
        return;
    }

    int priority;
    char inputPriority[2];
    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): " << endl;
    if (!(cin.getline(inputPriority, 2)))
    {
        cout << "Помилка! Некоректне значення." << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }
    if (strlen(inputPriority) != 1)
    {
        cout << "Помилка! Некоректне значення." << endl;
        return;
    }
    if (inputPriority[0] < '1' || inputPriority[0] > '3')
    {
        cout << "Помилка! Некоректне значення." << endl;
        return;
    }
    priority = inputPriority[0] - '0';

    char expression[256];
    Money price;

    cout << "Введіть вартість ремонту: " << endl;

    if (!cin.getline(expression, 256))
    {
        cout << "Помилка введення." << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }

    if (!evalRPN(expression, price))
    {
        cout << "Помилка! Некоректний вираз." << endl;
        return;
    }

    Order newOrder;
    newOrder.person = person;
    newOrder.date = date;
    newOrder.type = type;
    newOrder.info = info;
    strcpy(newOrder.problem, problem);
    newOrder.priority = priority;
    newOrder.price = price;
    newOrder.status = Status::WAITING;
    newOrder.master[0] = '\0';
    newOrder.id = nextId;
    nextId++;

    appendOrder(journal, newOrder);
    addToQueue(firstInQueue, ordersInQueue, &journal.tail->data);
    pushAction(lastAction, ActionType::ADD, newOrder);
    cout << "Замовлення №" << newOrder.id << " додано." << endl;
    cout << "Вартість ремонту: " << newOrder.price << " грн" << endl;
    cout << "Кількість замовлень у черзі: " << ordersInQueue << endl;
}

void showJournal(const OrderList &journal, int ordersInQueue)
{
    if (journal.head == nullptr)
    {
        cout << "Журнал замовлень порожній." << endl;
        return;
    }
    const char *line = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";

    cout << line << endl;
    cout << "| №   | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  | Вартість  |" << endl;

    cout << line << endl;

    const OrderNode *current = journal.head;
    while (current != nullptr)
    {
        cout << current->data << endl;
        current = current->next;
    }
    cout << line << endl;

    cout << "Усього замовлень: " << journal.size << ", у черзі на ремонт: " << ordersInQueue << endl;
}

Master *createMasters(char masters[5][24], int n)
{
    Master *first = nullptr;
    Master *last = nullptr;

    for (int i = 0; i < n; i++)
    {
        Master *node = new Master;

        strcpy(node->name, masters[i]);
        node->completed = 0;
        node->revenue = {0, 0};
        node->next = nullptr;
        if (first == nullptr)
        {
            first = node;
        }
        else
        {
            last->next = node;
        }
        last = node;
    }
    last->next = first;
    return first;
}

// Звільнення динамічної пам'яті кільця майстрів
void clearMasters(Master *&nextMaster)
{
    if (nextMaster == nullptr)
    {
        return;
    }

    Master *current = nextMaster->next;

    // Видаляємо всіх майстрів, крім початкового
    while (current != nextMaster)
    {
        Master *temp = current;
        current = current->next;
        delete temp;
    }

    // Видаляємо початкового майстра
    delete nextMaster;
    nextMaster = nullptr;
}

void assignOrder(QNode *&firstInQueue, int &ordersInQueue, Master *&nextMaster)
{
    Order *repairOrder = takeFromQueue(firstInQueue, ordersInQueue);

    if (repairOrder == nullptr)
    {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }

    repairOrder->status = Status::REPAIR;
    strcpy(repairOrder->master, nextMaster->name);
    cout << "Замовлення №" << repairOrder->id << " (пріоритет " << repairOrder->priority << ") передано майстру " << repairOrder->master << "." << endl;

    cout << "Несправність: " << repairOrder->problem << endl;

    cout << "У черзі залишилось: " << ordersInQueue << endl;
    nextMaster = nextMaster->next;
}

Master *findMaster(Master *nextMaster, const char *name)
{
    Master *current = nextMaster;

    do
    {
        if (strcmp(current->name, name) == 0)
        {
            return current;
        }

        current = current->next;

    } while (current != nextMaster);

    return nullptr;
}

bool readOrderId(int &id, int nextId)
{
    char inputId[11];

    cout << "Введіть номер замовлення: " << endl;

    if (!cin.getline(inputId, 11))
    {
        cout << "Помилка! Некоректний номер замовлення." << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        return false;
    }

    if (inputId[0] == '\0')
    {
        cout << "Помилка! Номер не може бути порожнім." << endl;
        return false;
    }

    id = 0;

    for (int i = 0; inputId[i] != '\0'; i++)
    {
        if (inputId[i] < '0' || inputId[i] > '9')
        {
            cout << "Помилка! Номер має містити лише цифри." << endl;
            return false;
        }

        int digit = inputId[i] - '0';

        if (id > (nextId - 1 - digit) / 10)
        {
            cout << "Помилка! Замовлення не знайдено." << endl;
            return false;
        }

        id = id * 10 + digit;
    }

    return true;
}

void completeOrder(OrderList &journal, Master *nextMaster, int nextId)
{
    int id;

    if (!readOrderId(id, nextId))
    {
        return;
    }

    OrderNode *foundOrder = findById(journal, id);

    if (foundOrder == nullptr)
    {
        cout << "Помилка! Замовлення не знайдено." << endl;
        return;
    }

    if (foundOrder->data.status == Status::WAITING)
    {
        cout << "Замовлення №" << id
             << " ще не передано майстру." << endl;
        return;
    }

    if (foundOrder->data.status == Status::DONE)
    {
        cout << "Замовлення №" << id
             << " уже завершено." << endl;
        return;
    }

    Master *master = findMaster(nextMaster, foundOrder->data.master);
    if (master == nullptr)
    {
        cout << "Помилка! Майстра не знайдено." << endl;
        return;
    }

    foundOrder->data.status = Status::DONE;
    master->completed++;
    master->revenue = master->revenue + foundOrder->data.price;
    cout << "Ремонт замовлення №" << id << " завершено." << endl;
    cout << "Майстер " << master->name << ": виконано " << master->completed << ", виручка " << master->revenue << " грн." << endl;
}

void deleteOrder(OrderList &journal, QNode *&firstInQueue, int &ordersInQueue, Action *&lastAction, int nextId)
{
    int id;

    // Введення та перевірка номера замовлення
    if (!readOrderId(id, nextId))
    {
        return;
    }

    // Пошук замовлення в журналі за його номером
    OrderNode *foundOrder = findById(journal, id);

    // Перевірка наявності замовлення в журналі
    if (foundOrder == nullptr)
    {
        cout << "Помилка! Замовлення не знайдено." << endl;
        return;
    }
    if (foundOrder->data.status != Status::WAITING)
    {
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }

    pushAction(lastAction, ActionType::DELETE, foundOrder->data); // Збереження копії замовлення в стеку дій для можливого скасування видалення
    removeFromQueue(firstInQueue, ordersInQueue, id);             // Видалення вузла з пріоритетної черги
    removeFromJournal(journal, foundOrder);                       // Видалення замовлення з журналу та звільнення пам'яті
    cout << "Замовлення №" << id << " видалено." << " У журналі: " << journal.size << ", у черзі: " << ordersInQueue << "." << endl;
}

void cancelLastAction(OrderList &journal, QNode *&firstInQueue, int &ordersInQueue, Action *&lastAction)
{
    ActionType type;
    Order savedOrder;

    if (!takeLastAction(lastAction, type, savedOrder))
    {
        cout << "Немає дій для скасування." << endl;
        return;
    }

    if (type == ActionType::ADD)
    {
        OrderNode *foundOrder = findById(journal, savedOrder.id);

        if (foundOrder == nullptr)
        {
            cout << "Замовлення не знайдено." << endl;
            return;
        }

        if (foundOrder->data.status != Status::WAITING)
        {
            cout << "Додавання замовлення №" << savedOrder.id << " скасувати неможливо: його вже передано майстру." << endl;
            return;
        }

        removeFromQueue(firstInQueue, ordersInQueue, savedOrder.id);
        removeFromJournal(journal, foundOrder);

        cout << "Скасовано додавання замовлення №" << savedOrder.id << "." << endl;
    }
    else if (type == ActionType::DELETE)
    {
        appendOrder(journal, savedOrder);

        addToQueue(firstInQueue, ordersInQueue, &journal.tail->data);

        cout << "Скасовано видалення замовлення №" << savedOrder.id << ": його повернуто в кінець журналу і в чергу." << endl;
    }
}

void sortOrders(Order **orders, int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - 1 - i; j++)
        {
            if (orders[j]->price < orders[j + 1]->price ||
                (!(orders[j]->price < orders[j + 1]->price) &&
                 !(orders[j + 1]->price < orders[j]->price) &&
                 orders[j]->id > orders[j + 1]->id))
            {
                Order *temp = orders[j];
                orders[j] = orders[j + 1];
                orders[j + 1] = temp;
            }
        }
    }
}

Money revenue(const OrderNode *p)
{
    if (p == nullptr)
    {
        return {0, 0};
    }

    if (p->data.status == Status::DONE)
    {
        return p->data.price + revenue(p->next);
    }

    return revenue(p->next);
}

void showReport(const OrderList &journal, Master *nextMaster)
{
    if (journal.size > 0)
    {
        // Створення динамічного масиву вказівників на замовлення
        Order **orders = new Order *[journal.size];

        // Вказівник на перший вузол журналу
        OrderNode *current = journal.head;

        // Заповнення масиву адресами замовлень із журналу
        for (int i = 0; i < journal.size; i++)
        {
            orders[i] = &current->data;

            // Перехід до наступного вузла журналу
            current = current->next;
        }
        sortOrders(orders, journal.size);

        cout << "Замовлення за вартістю:" << endl;

        for (int i = 0; i < journal.size; i++)
        {
            const char *statusName;

            if (orders[i]->status == Status::WAITING)
            {
                statusName = "WAITING";
            }
            else if (orders[i]->status == Status::REPAIR)
            {
                statusName = "REPAIR";
            }
            else
            {
                statusName = "DONE";
            }

            cout << "№" << orders[i]->id << " " << orders[i]->price << " грн " << statusName << endl;
        }

        Money difference = orders[0]->price - orders[journal.size - 1]->price;

        cout << "Різниця між найдорожчим і найдешевшим: " << difference << " грн" << endl;

        // Звільнення пам'яті, виділеної під масив вказівників
        delete[] orders;
    }
    else
    {
        cout << "Журнал замовлень порожній." << endl;
    }

    Money totalRevenue = revenue(journal.head);

    cout << "Виручка за завершеними ремонтами: " << totalRevenue << " грн" << endl;

    cout << "Майстри, починаючи з наступного в черзі:" << endl;

    Master *currentMaster = nextMaster;

    do
    {
        cout << currentMaster->name << " виконано: " << currentMaster->completed << ", виручка: " << currentMaster->revenue << " грн" << endl;

        currentMaster = currentMaster->next;

    } while (currentMaster != nextMaster);
}

void reverseJournal(OrderList &journal)
{
    if (journal.head == nullptr)
    {
        cout << "Журнал замовлень порожній." << endl;
        return;
    }

    OrderNode *current = journal.head;

    while (current != nullptr)
    {
        OrderNode *temp = current->next;

        current->next = current->prev;
        current->prev = temp;

        current = temp;
    }
    OrderNode *temp = journal.head;
    journal.head = journal.tail;
    journal.tail = temp;

    cout << "Журнал розвернуто: тепер першим іде замовлення №" << journal.head->data.id << ", останнім №" << journal.tail->data.id << "." << endl;
}

int main()
{
    int n;
    cout << "Кількість майстрів (від 1 до 5):" << endl;

    if (!(cin >> n) || n < 1 || n > 5)
    {
        cout << "Помилка! Введіть число від 1 до 5." << endl;
        return 0;
    }

    cin.ignore(1000, '\n');

    char names[128];
    cout << "Імена майстрів через пробіл: " << endl;
    if (!cin.getline(names, 128))
    {
        cout << "Помилка введення імен майстрів." << endl;
        return 0;
    }

    bool valid = true;

    // Перевірка латинських літер
    for (int i = 0; names[i] != '\0'; i++)
    {
        if (names[i] != ' ' &&
            (names[i] < 'a' || names[i] > 'z') &&
            (names[i] < 'A' || names[i] > 'Z'))
        {
            valid = false;
            break;
        }
    }

    // Перевірка довжини імен
    if (valid)
    {
        int length = 0;

        for (int i = 0; names[i] != '\0'; i++)
        {
            if (names[i] != ' ')
            {
                length++;
            }
            else
            {
                if (length < 1 || length > 23)
                {
                    valid = false;
                    break;
                }

                length = 0;
            }
        }

        if (length < 1 || length > 23)
        {
            valid = false;
        }
    }

    // Перевірка кількості імен
    if (valid)
    {
        int words = 1;

        for (int i = 0; names[i] != '\0'; i++)
        {
            if (names[i] == ' ')
            {
                words++;
            }
        }

        if (words != n)
        {
            valid = false;
        }
    }

    if (!valid)
    {
        cout << "Помилка! Некоректні імена майстрів." << endl;
        return 0;
    }

    char masters[5][24];
    char *p = names;

    for (int k = 0; k < n; k++)
    {
        int i = 0;

        while (*p != ' ' && *p != '\0')
        {
            masters[k][i] = *p;
            i++;
            p++;
        }

        masters[k][i] = '\0';

        if (*p == ' ')
        {
            p++;
        }
    }

    // Перевірка повторення імен
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (strcmp(masters[i], masters[j]) == 0)
            {
                cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
                return 0;
            }
        }
    }

    OrderList journal = {nullptr, nullptr, 0};

    QNode *firstInQueue = nullptr;
    int ordersInQueue = 0;

    Action *lastAction = nullptr;
    int nextId = 101;
    Master *nextMaster = createMasters(masters, n);
    int choice;
    do
    {
        cout << "\n=========== МЕНЮ ===========" << endl;
        cout << "1. Додати замовлення" << endl;
        cout << "2. Журнал замовлень" << endl;
        cout << "3. Видати замовлення майстру" << endl;
        cout << "4. Завершити ремонт" << endl;
        cout << "5. Видалити замовлення" << endl;
        cout << "6. Скасувати останню дію" << endl;
        cout << "7. Звіт" << endl;
        cout << "8. Розвернути журнал" << endl;
        cout << "0. Вийти" << endl;
        cout << "Ваш вибір: ";

        while (!(cin >> choice) || choice < 0 || choice > 8)
        {
            cout << "Помилка! Введіть значення від 0 до 8: " << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }
        cin.ignore(1000, '\n');

        switch (choice)
        {
        case 1:
            addOrder(nextId, journal, firstInQueue, ordersInQueue, lastAction);
            break;

        case 2:
            showJournal(journal, ordersInQueue);
            break;

        case 3:
            assignOrder(firstInQueue, ordersInQueue, nextMaster);
            break;

        case 4:
            completeOrder(journal, nextMaster, nextId);
            break;

        case 5:
            deleteOrder(journal, firstInQueue, ordersInQueue, lastAction, nextId);
            break;

        case 6:
            cancelLastAction(journal, firstInQueue, ordersInQueue, lastAction);
            break;

        case 7:
            showReport(journal, nextMaster);
            break;

        case 8:
            reverseJournal(journal);
            break;

        case 0:
            break;

        default:
            cout << "Помилка: такого пункту немає в меню." << endl;
        }

    } while (choice != 0);

    // Звільнення всієї динамічної пам'яті
    clearQueue(firstInQueue, ordersInQueue);
    clearJournal(journal);
    clearActions(lastAction);
    clearMasters(nextMaster);

    return 0;
}