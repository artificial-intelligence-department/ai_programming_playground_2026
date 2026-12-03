#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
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

struct Client
{
    char name[16];
    char phone[11];
};
struct Date
{
    int day, month, year;
};
struct Money
{
    int hrn, kop;
};

Money operator+(const Money &a, const Money &b)
{
    long long s = 100LL * a.hrn + a.kop + 100LL * b.hrn + b.kop;
    return {(int)(s / 100), (int)(s % 100)};
}
Money operator-(const Money &a, const Money &b)
{
    long long s = 100LL * a.hrn + a.kop - 100LL * b.hrn - b.kop;
    return {(int)(s / 100), (int)(s % 100)};
}
Money operator*(const Money &a, int n)
{
    long long s = (100LL * a.hrn + a.kop) * n;
    return {(int)(s / 100), (int)(s % 100)};
}
bool operator<(const Money &a, const Money &b)
{
    return a.hrn < b.hrn || (a.hrn == b.hrn && a.kop < b.kop);
}
ostream &operator<<(ostream &os, const Money &a)
{
    return os << a.hrn << '.' << setfill('0') << setw(2) << a.kop << setfill(' ');
}

// Зчитує цілий рядок занадто довге введення пропускає до кінця.
bool readLine(char *text, int size)
{
    if (cin.getline(text, size))
        return true;

    if (cin.eof())
        return false;

    cin.clear();
    cin.ignore(10000000, '\n');
    cout << "Помилка. занадто довгий рядок.\n";
    return false;
}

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

ostream &operator<<(ostream &os, const Order &o)
{
    char date[11], details[20], price[20];

    sprintf(date, "%02d.%02d.%04d",
            o.date.day, o.date.month, o.date.year);

    sprintf(price, "%d.%02d", o.price.hrn, o.price.kop);

    const char *type;

    if (o.type == DeviceType::PHONE)
    {
        type = "PHONE";
        sprintf(details, "IMEI %06d", o.info.imei);
    }
    else if (o.type == DeviceType::LAPTOP)
    {
        type = "LAPTOP";
        sprintf(details, "SN %s", o.info.serial);
    }
    else
    {
        type = "TV";
        sprintf(details, "%d inch", o.info.inches);
    }

    const char *status = "WAITING";

    if (o.status == Status::REPAIR)
        status = "REPAIR";

    if (o.status == Status::DONE)
        status = "DONE";

    os << right << setw(4) << o.id << " | "
       << left << setw(15) << o.client.name << " | "
       << setw(10) << o.client.phone << " | "
       << setw(10) << date << " | "
       << setw(6) << type << " | "
       << setw(15) << details << " | "
       << right << setw(2) << o.priority << " | "
       << left << setw(7) << status << " | "
       << right << setw(9) << price;

    return os;
}

struct OrderNode
{
    Order data;
    OrderNode *prev, *next;
};
struct OrderList
{
    OrderNode *head, *tail;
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
    int completed;
    Money revenue;
    Master *next;
};
struct NumNode
{
    Money value;
    NumNode *next;
};
enum class ActionType // зберігає дії
{
    ADD,
    DELETE
};

struct Action
{
    ActionType type; // Додавання або видалення
    Order order;     // Копія замовлення
    Action *next;    // Попередня дія в стеку
};
void initList(OrderList &list)
{
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}
void addToList(OrderList &list, const Order &order)
{
    OrderNode *node = new OrderNode;
    node->data = order;
    node->prev = list.tail;
    node->next = nullptr;
    if (list.tail != nullptr)
        list.tail->next = node;
    else
        list.head = node;
    list.tail = node;
    list.size++;
}
void deleteList(OrderList &list)
{
    while (list.head != nullptr)
    {
        OrderNode *p = list.head;
        list.head = p->next;
        delete p;
    }
    list.tail = nullptr;
    list.size = 0;
}

void addToQueue(QNode *&head, Order *order)
{
    QNode *node = new QNode;
    node->order = order;
    node->next = nullptr;
    if (head == nullptr || order->priority > head->order->priority)
    {
        node->next = head;
        head = node;
        return;
    } //Якщо черга порожня  або пріоритет нового замовлення строго більший за пріоритет першого в черзі
    //  новий вузол стає новою головою черги
    QNode *p = head;
    while (p->next != nullptr && p->next->order->priority >= order->priority)
        p = p->next;
    node->next = p->next;
    p->next = node;
}
void deleteQueue(QNode *&head)
{
    while (head != nullptr)
    {
        QNode *p = head;
        head = head->next;
        delete p;
    }
}

bool isLatinLetter(char c)
{
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

bool readMasters(Master *&first, Master *&nextMaster)
{
    char input[32], line[256], names[5][24];
    printf("Кількість майстрів (від 1 до 5): ");

    if (!readLine(input, 32))
        return false;

    if (strlen(input) != 1 || input[0] < '1' || input[0] > '5')
    {
        printf("Помилка: кількість майстрів має бути від 1 до 5.\n");
        return false;
    }
    int n = input[0] - '0';
    printf("Імена майстрів через пробіл: ");
    if (!readLine(line, 256))
        return false;

    int count = 0;
    char *word = strtok(line, " ");
    while (word != nullptr)
    {
        int len = strlen(word);
        if (count == n || len > 23)
        {
            printf("Помилка: неправильна кількість імен або довжина.\n");
            return false;
        }
        for (int i = 0; i < len; i++)
            if (!isLatinLetter(word[i]))
            {
                printf("Помилка: ім'я має містити лише латинські літери.\n");
                return false;
            }
        for (int i = 0; i < count; i++)
            if (strcmp(names[i], word) == 0)
            {
                printf("Помилка: імена повторюються.\n");
                return false;
            }
        strcpy(names[count], word);
        count++;
        word = strtok(nullptr, " ");
    }
    if (count != n)
    {
        printf("Помилка: неправильна кількість імен.\n");
        return false;
    }

    first = nullptr;
    Master *last = nullptr;
    for (int i = 0; i < n; i++)
    {
        Master *p = new Master;
        strcpy(p->name, names[i]);
        p->completed = 0;
        p->revenue = {0, 0};
        p->next = nullptr;
        if (first == nullptr)
            first = p;
        else
            last->next = p;
        last = p;
    }
    last->next = first;
    nextMaster = first;
    return true;
}

void deleteMasters(Master *&first)
{
    if (first == nullptr)
        return;
    Master *p = first->next;
    while (p != first)
    {
        Master *temp = p;
        p = p->next;
        delete temp;
    }
    delete first;
    first = nullptr;
}

bool newClient(Client &client)
{
    char input[256];
    printf("Ім'я клієнта: ");
    if (!readLine(input, 256))
        return false;
    int len = strlen(input);
    if (len < 1 || len > 15)
    {
        printf("Помилка: ім'я має містити від 1 до 15 латинських літер.\n");
        return false;
    }
    for (int i = 0; i < len; i++)
        if (!isLatinLetter(input[i]))
        {
            printf("Помилка: ім'я має містити лише латинські літери.\n");
            return false;
        }
    strcpy(client.name, input);

    printf("Телефон (10 цифр): ");
    if (!readLine(input, 256))
        return false;
    if (strlen(input) != 10 || input[0] != '0')
    {
        printf("Помилка: телефон має містити 10 цифр і починатися з 0.\n");
        return false;
    }
    for (int i = 0; i < 10; i++)
        if (input[i] < '0' || input[i] > '9')
        {
            printf("Помилка: телефон має складатися тільки з цифр.\n");
            return false;
        }
    strcpy(client.phone, input);
    return true;
}

bool newDate(Date &date)
{
    char s[256];
    printf("Дата прийому (ДД.ММ.РРРР): ");
    if (!readLine(s, 256))
        return false;
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.')
    {
        printf("Помилка: некоректна дата.\n");
        return false;
    }
    for (int i = 0; i < 10; i++)
        if (i != 2 && i != 5 && (s[i] < '0' || s[i] > '9'))
        {
            printf("Помилка: некоректна дата.\n");
            return false;
        }
    date.day = (s[0] - '0') * 10 + s[1] - '0';
    date.month = (s[3] - '0') * 10 + s[4] - '0';
    date.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + s[9] - '0';
    if (date.year < 2000 || date.year > 2099 || date.month < 1 || date.month > 12)
    {
        printf("Помилка: некоректна дата.\n");
        return false;
    }
    int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (date.year % 4 == 0)
        days[1] = 29;
    if (date.day < 1 || date.day > days[date.month - 1])
    {
        printf("Помилка: некоректна дата.\n");
        return false;
    }
    return true;
}

bool newDevice(Order &order)
{
    char input[256];
    printf("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ");
    if (!readLine(input, 256))
        return false;
    if (strlen(input) != 1 || input[0] < '1' || input[0] > '3')
        return false;
    order.type = (DeviceType)(input[0] - '0');

    if (order.type == DeviceType::PHONE)
    {
        printf("Останні 6 цифр IMEI: ");
        if (!readLine(input, 256) || strlen(input) != 6)
            return false;
        int number = 0;
        for (int i = 0; i < 6; i++)
        {
            if (input[i] < '0' || input[i] > '9')
                return false;
            number = number * 10 + input[i] - '0';
        }
        order.info.imei = number;
    }
    else if (order.type == DeviceType::LAPTOP)
    {
        printf("Серійний номер: ");
        if (!readLine(input, 256))
            return false;
        int len = strlen(input);
        if (len < 1 || len > 11)
            return false;
        for (int i = 0; i < len; i++)
            if (!((input[i] >= 'A' && input[i] <= 'Z') ||
                  (input[i] >= '0' && input[i] <= '9')))
                return false;
        strcpy(order.info.serial, input);
    }
    else
    {
        printf("Діагональ телевізора: ");
        if (!readLine(input, 256) || strlen(input) == 0)
            return false;
        int inches = 0;
        for (int i = 0; input[i] != '\0'; i++)
        {
            if (input[i] < '0' || input[i] > '9')
                return false;
            inches = inches * 10 + input[i] - '0';
            if (inches > 100)
                return false;
        }
        if (inches < 19)
            return false;
        order.info.inches = inches;
    }
    return true;
}
void pushAction(Action *&top, ActionType type, const Order &order)
{
    Action *p = new Action;

    p->type = type;
    p->order = order;
    p->next = top;
    top = p;
}

void deleteActions(Action *&top)
{
    while (top != nullptr)
    {
        Action *p = top;
        top = top->next;
        delete p;
    }
}

bool evalRPN(const char *expr, Money &res)
{
    if (strlen(expr) >= 256)
        return false;
    char text[256];
    strcpy(text, expr);
    NumNode *top = nullptr;
    const char *error = nullptr;
    char *token = strtok(text, " ");
    if (token == nullptr)
        error = "порожній вираз";

    while (token != nullptr && error == nullptr)
    {
        if (strlen(token) == 1 &&
            (token[0] == '+' || token[0] == '-' || token[0] == '*'))
        {
            if (top == nullptr || top->next == nullptr)
            {
                error = "бракує чисел для операції";
                break;
            }
            Money b = top->value;
            Money a = top->next->value;
            Money result = {0, 0};

            if (token[0] == '+')
                result = a + b;
            if (token[0] == '-')
            {
                if (a < b)
                {
                    error = "від'ємний результат";
                    break;
                }
                result = a - b;
            }
            if (token[0] == '*')
            {
                if (b.kop != 0 || b.hrn < 1 || b.hrn > 100)
                {
                    error = "множник має бути цілим від 1 до 100";
                    break;
                }
                // Перевірка перед множенням захищає int від переповнення.
                if (a.hrn * 100 + a.kop > 10000000 / b.hrn)
                {
                    error = "сума перевищує 100000.00 грн";
                    break;
                }
                result = a * b.hrn;
            }
            if (result.hrn > 100000 || (result.hrn == 100000 && result.kop > 0))
            {
                error = "сума перевищує 100000.00 грн";
                break;
            }
            NumNode *old = top;
            top = top->next;
            delete old;
            top->value = result;
        }
        else
        {
            int hrn = 0, kop = 0, before = 0, after = 0;
            bool dot = false, valid = true;
            for (int i = 0; token[i] != '\0'; i++)
            {
                if (token[i] == '.' && !dot)
                {
                    dot = true;
                    continue;
                }
                if (token[i] < '0' || token[i] > '9')
                {
                    valid = false;
                    break;
                }
                if (!dot)
                {
                    before++;
                    if (before > 6)
                    {
                        valid = false;
                        break;
                    }
                    hrn = hrn * 10 + token[i] - '0';
                }
                else
                {
                    after++;
                    if (after > 2)
                    {
                        valid = false;
                        break;
                    }
                    kop = kop * 10 + token[i] - '0';
                }
            }
            if (before == 0 || (dot && after == 0))
                valid = false;
            if (!valid)
            {
                error = "неправильне число або операція";
                break;
            }
            if (after == 1)
                kop *= 10;
            if (hrn > 100000 || (hrn == 100000 && kop > 0))
            {
                error = "сума перевищує 100000.00 грн";
                break;
            }
            NumNode *node = new NumNode;
            node->value = {hrn, kop};
            node->next = top;
            top = node;
        }
        token = strtok(nullptr, " ");
    }

    if (error == nullptr)
    {
        if (top == nullptr || top->next != nullptr)
            error = "у стеку має залишитися одне число";
        else if (top->value.hrn == 0 && top->value.kop == 0)
            error = "вартість не може бути нульовою";
        else
            res = top->value;
    }
    while (top != nullptr)
    {
        NumNode *p = top;
        top = top->next;
        delete p;
    }
    if (error != nullptr)
    {
        printf("Помилка у виразі: %s.\n", error);
        return false;
    }
    return true;
}

void showOrderCase2(const OrderList &list, QNode *queueHead)
{
    if (list.head == nullptr)
    {
        cout << "Журнал порожній.\n";
        return;
    }

    cout << "  №  | Клієнт         | Телефон    | Дата       | Тип    | Деталі          | Пр | Статус  |  Вартість\n";

    // Проходимо від першого замовлення до останнього
    OrderNode *p = list.head;

    while (p != nullptr)
    {
        cout << p->data << endl;
        p = p->next;
    }

    int count = 0; // рахуємо замовлення в черзі
    QNode *q = queueHead;

    while (q != nullptr)
    {
        count++;
        q = q->next;
    }

    cout << "Усього замовлень: " << list.size
         << ", у черзі на ремонт: " << count << endl;
}

void menu(int &option)
{
    printf("\n1 Додати замовлення\n2 Журнал замовлень\n");
    printf("3 Видати майстру\n4 Завершити ремонт\n");
    printf("5 Видалити замовлення\n6 Скасувати останню дію\n");
    printf("7 Звіт\n8 Розвернути журнал\n0 Вийти\nВаш вибір: ");
    char text[32];
    if (!readLine(text, 32))
    {
        option = cin.eof() ? 0 : -1;
        return;
    }
    if (strlen(text) != 1 || text[0] < '0' || text[0] > '9')
    {
        printf("Помилка: введіть номер пункту меню.\n");
        option = -1;
        return;
    }
    if (text[0] == '9')
    {
        printf("Помилка: пункту 9 немає в меню.\n");
        option = -1;
        return;
    }
    option = text[0] - '0';
}

void giveToMaster(QNode *&queueHead, Master *&nextMaster)
{
    //  черга порожня
    if (queueHead == nullptr)
    {
        cout << "Черга на ремонт порожня.\n";
        return;
    }

    // Беремо перше замовлення
    QNode *p = queueHead;
    Order *order = p->order;

    // Забираємо вузол із черги
    queueHead = p->next;
    delete p;

    // Оновлюємо замовлення
    order->status = Status::REPAIR;
    strcpy(order->master, nextMaster->name);

    cout << "Замовлення №" << order->id
         << " (пріоритет " << order->priority
         << ") передано майстру " << nextMaster->name << ".\n";

    cout << "Несправність: " << order->problem << endl;

    // йдемо до наступного майстра
    nextMaster = nextMaster->next;

    // Рахуємо замовлення, які залишились
    int count = 0;
    for (QNode *q = queueHead; q != nullptr; q = q->next)
        count++;

    cout << "У черзі залишилось: " << count << endl;
}

OrderNode *findById(const OrderList &list, int id)
{
    OrderNode *p = list.head;

    while (p != nullptr)
    {
        if (p->data.id == id)
            return p;

        p = p->next;
    }

    return nullptr;
}

bool readId(int &id)
{
    char input[32];
    cout << "Номер замовлення: ";
    if (!readLine(input, 32))
        return false;

    if (input[0] == '\0')
    {
        cout << "Помилка. номер замовлення має бути цілим числом.\n";
        return false;
    }

    id = 0;
    for (int i = 0; input[i] != '\0'; i++)
    {
        if (input[i] < '0' || input[i] > '9')
        {
            cout << "Помилка. номер замовлення має бути цілим числом.\n";
            return false;
        }

        int digit = input[i] - '0';
        if (id > (1000000 - digit) / 10)
        {
            cout << "Помилка. занадто великий номер.\n";
            return false;
        }
        id = id * 10 + digit;
    }
    return true;
}

// Видалення вузла пріоритетної черги за адресою замовлення.
bool removeFromQueue(QNode *&head, const Order *order)
{
    QNode *p = head, *prev = nullptr;
    while (p != nullptr && p->order != order)
    {
        prev = p;
        p = p->next;
    }
    if (p == nullptr)
        return false;
    if (prev == nullptr)
        head = p->next;
    else
        prev->next = p->next;
    delete p;
    return true;
}

// Видалення одного вузла двозв'язного журналу.
void removeFromList(OrderList &list, OrderNode *p)
{
    if (p->prev == nullptr)
        list.head = p->next;
    else
        p->prev->next = p->next;

    if (p->next == nullptr)
        list.tail = p->prev;
    else
        p->next->prev = p->prev;

    delete p;
    list.size--;
}

void finishRepair(OrderList &list, Master *masters)
{
    int id;
    if (!readId(id))
        return;

    OrderNode *p = findById(list, id);
    if (p == nullptr)
    {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    if (p->data.status == Status::WAITING)
    {
        cout << "Замовлення №" << id << " ще не передано майстру.\n";
        return;
    }
    if (p->data.status == Status::DONE)
    {
        cout << "Замовлення №" << id << " уже завершено.\n";
        return;
    }

    // Майстри утворюють кільцевий список.
    Master *m = masters;
    do
    {
        if (strcmp(m->name, p->data.master) == 0)
        {
            p->data.status = Status::DONE;
            m->completed++;
            m->revenue = m->revenue + p->data.price;
            cout << "Ремонт замовлення №" << id << " завершено. "
                 << "Майстер " << m->name << ": виконано " << m->completed
                 << ", виручка " << m->revenue << " грн.\n";
            return;
        }
        m = m->next;
    } while (m != masters);

    cout << "Помилка: майстра для замовлення не знайдено.\n";
}

void deleteOrder(OrderList &list, QNode *&queueHead, Action *&actions)
{
    int id;
    if (!readId(id))
        return;

    OrderNode *p = findById(list, id);
    if (p == nullptr)
    {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    if (p->data.status != Status::WAITING)
    {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return;
    }
    if (!removeFromQueue(queueHead, &p->data))
    {
        cout << "Помилка: замовлення відсутнє в черзі.\n";
        return;
    }

    pushAction(actions, ActionType::DELETE, p->data);
    removeFromList(list, p);

    int count = 0;
    for (QNode *q = queueHead; q != nullptr; q = q->next)
        count++;

    cout << "Замовлення №" << id << " видалено. У журналі: "
         << list.size << ", у черзі: " << count << ".\n";
}

void undoAction(OrderList &list, QNode *&queueHead, Action *&actions)
{
    if (actions == nullptr)
    {
        cout << "Немає дій для скасування.\n";
        return;
    }

    Action *temp = actions;
    Order order = temp->order;
    ActionType type = temp->type;
    actions = temp->next;
    delete temp;

    if (type == ActionType::DELETE)
    {
        addToList(list, order);
        addToQueue(queueHead, &list.tail->data);
        cout << "Скасовано видалення замовлення №" << order.id
             << ": повернуто в кінець журналу і в чергу.\n";
    }
    else
    {
        OrderNode *p = findById(list, order.id);
        if (p == nullptr)
        {
            cout << "Додавання замовлення №" << order.id
                 << " скасувати неможливо: замовлення не знайдено.\n";
            return;
        }
        if (p->data.status != Status::WAITING)
        {
            cout << "Додавання замовлення №" << order.id
                 << " скасувати неможливо: його вже передано майстру.\n";
            return;
        }
        if (!removeFromQueue(queueHead, &p->data))
        {
            cout << "Помилка.Замовлення відсутнє в черзі.\n";
            return;
        }
        removeFromList(list, p);
        cout << "Скасовано додавання замовлення №" << order.id << ".\n";
    }
}

Money revenue(const OrderNode *p)
{
    // Якщо список закінчився
    if (p == nullptr)
        return {0, 0};

    Money sum = revenue(p->next);

    if (p->data.status == Status::DONE) // Додаєм лише завершені ремонти
        sum = sum + p->data.price;

    return sum;
}

void showReport(const OrderList &list, Master *nextMaster)
{
    if (list.size == 0)
    {
        cout << "Журнал порожній.\n";
    }
    else
    {
        // Створюємо масив адрес замовлень
        Order **a = new Order *[list.size];

        OrderNode *p = list.head;

        for (int i = 0; i < list.size; i++)
        {
            a[i] = &p->data;
            p = p->next;
        }

        for (int i = 0; i < list.size - 1; i++) // Сортуєм за спаданням вартості
        {
            for (int j = 0; j < list.size - i - 1; j++)
            {
                bool change = a[j]->price < a[j + 1]->price;

                // Якщо ціни однакові - за номером
                if (a[j]->price.hrn == a[j + 1]->price.hrn &&
                    a[j]->price.kop == a[j + 1]->price.kop &&
                    a[j]->id > a[j + 1]->id)
                {
                    change = true;
                }

                if (change)
                {
                    Order *temp = a[j];
                    a[j] = a[j + 1];
                    a[j + 1] = temp;
                }
            }
        }

        cout << "\nЗамовлення за вартістю:\n";

        for (int i = 0; i < list.size; i++)
        {
            const char *status = "WAITING";

            if (a[i]->status == Status::REPAIR)
                status = "REPAIR";

            if (a[i]->status == Status::DONE)
                status = "DONE";

            cout << "№" << a[i]->id << "  "
                 << a[i]->price << " грн  "
                 << status << endl;
        }

        // Різниця між найбільшою та найменшою ціною
        Money difference = a[0]->price - a[list.size - 1]->price;

        cout << "Різниця між найдорожчим і найдешевшим: "
             << difference << " грн\n";

        // Загальна виручка
        cout << "Виручка за завершеними ремонтами: "
             << revenue(list.head) << " грн\n";

        delete[] a;
    }

    //  Статистика майстрів
    cout << "\nМайстри, починаючи з наступного в черзі:\n";

    Master *m = nextMaster;

    do
    {
        cout << m->name
             << " | Виконано: " << m->completed
             << " | Виручка: " << m->revenue
             << " грн\n";

        m = m->next;

    } while (m != nextMaster);
}

void reverseList(OrderList &list)
{
    if (list.head == nullptr)
    {
        cout << "Журнал порожній.\n";
        return;
    }

    OrderNode *p = list.head;

    while (p != nullptr)
    {
        OrderNode *temp = p->next;

        p->next = p->prev;
        p->prev = temp;

        p = temp;
    }

    // Міняємо місцями початок і кінець списку
    OrderNode *temp = list.head;
    list.head = list.tail;
    list.tail = temp;

    cout << "Журнал розвернуто.\n";
    cout << "Перше замовлення: №" << list.head->data.id << endl;
    cout << "Останнє замовлення: №" << list.tail->data.id << endl;
}

void addOrder(OrderList &orders, QNode *&queueHead, Action *&actions, int &nextId)
{
    Order order{};
    char input[256];
    if (!newClient(order.client))
        return;
    if (!newDate(order.date))
        return;
    if (!newDevice(order))
    {
        printf("Помилка. Неправильні дані пристрою.\n");
        return;
    }
    printf("Опис несправності: ");
    if (!readLine(input, 256))
        return;
    if (strlen(input) < 1 || strlen(input) > 80)
    {
        printf("Помилка. опис має містити від 1 до 80 байтів.\n");
        return;
    }
    strcpy(order.problem, input);
    printf("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ");
    if (!readLine(input, 256))
        return;
    if (strlen(input) != 1 || input[0] < '1' || input[0] > '3')
    {
        printf("Помилка. пріоритет має бути 1, 2 або 3.\n");
        return;
    }
    order.priority = input[0] - '0';
    printf("Вартість (обернений польський запис): ");
    if (!readLine(input, 256))
        return;
    if (!evalRPN(input, order.price))
        return;

    order.id = nextId;
    order.status = Status::WAITING;
    order.master[0] = '\0'; // Майстра ще немає

    addToList(orders, order);

    addToQueue(queueHead, &orders.tail->data);

    // Запам'ятовуємо дію додавання
    pushAction(actions, ActionType::ADD, order);

    nextId++;

    // Рахуємо замовлення в черзі
    int count = 0;

    for (QNode *p = queueHead; p != nullptr; p = p->next)
        count++;

    cout << "Замовлення №" << order.id
         << " додано: вартість " << order.price
         << " грн, у черзі на ремонт: " << count << ".\n";
}
int main()
{
    OrderList orders;
    initList(orders);
    QNode *queueHead = nullptr;
    Action *actions = nullptr; // Історія дій
    int nextId = 101;          // Номер нового замовлення
    Master *masters = nullptr, *nextMaster = nullptr;
    if (!readMasters(masters, nextMaster))
        return 0;

    int option;
    do
    {
        menu(option);
        switch (option)
        {
        case 1:
            addOrder(orders, queueHead, actions, nextId);
            break;

        case 2:
            showOrderCase2(orders, queueHead);
            break;

        case 3:
            giveToMaster(queueHead, nextMaster);
            break;

        case 4:
            finishRepair(orders, masters);
            break;

        case 5:
            deleteOrder(orders, queueHead, actions);
            break;
        case 6:
            undoAction(orders, queueHead, actions);
            break;

        case 7:
            showReport(orders, nextMaster);
            break;

        case 8:
            reverseList(orders);
            break;
        case 0:
            printf("Ви вийшли.\n");
            break;
        default:
            break;
        }
    } while (option != 0);
    deleteActions(actions);
    deleteQueue(queueHead);
    deleteList(orders);
    deleteMasters(masters);
    return 0;
}
