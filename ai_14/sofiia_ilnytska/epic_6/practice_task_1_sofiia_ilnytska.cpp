/*
    Задача: Practice task
    Автор: Ільницька Софія
    Група: ШІ-14
*/
#include <iostream>
#include <cstring>
#include <iomanip>
#include <cstdio>
using namespace std;

struct Money { int hrn; int kop; };  // Структура для зберігання грошових сум
Money operator+(const Money &a, const Money &b) {
    long long total = a.hrn * 100LL + a.kop + b.hrn * 100LL + b.kop;
    Money result;
    result.hrn = total / 100;
    result.kop = total % 100;
    return result;
}
Money operator-(const Money &a, const Money &b) {
    long long total = (a.hrn * 100LL + a.kop) - (b.hrn * 100LL + b.kop);
    Money result;
    result.hrn = total / 100;
    result.kop = total % 100;
    return result;
}
Money operator*(const Money &a, int n) {
    long long total = (a.hrn * 100LL + a.kop) * n;
    Money result;
    result.hrn = total / 100;
    result.kop = total % 100;
    return result;
}
bool operator<(const Money &a, const Money &b) {
    return (a.hrn * 100LL + a.kop) < (b.hrn * 100LL + b.kop);
}
ostream &operator<<(ostream &out, const Money &a) {
    out << a.hrn << "." << setfill('0') << setw(2) << a.kop << setfill(' ');
    return out;
}
struct MoneyNode { Money value; MoneyNode *next; };  // Вузол стека для обчислення вартості у польському записі
void push(MoneyNode *&top, const Money &value) {  // Додаємо новий елемент на вершину стека
    MoneyNode *node = new MoneyNode;
    node->value = value;
    node->next = top;
    top = node;
}
bool pop(MoneyNode *&top, Money &value) {  // Забираємо верхній елемент, записуємо його значення у value та видаляємо вузол.
    if (top == NULL) {
        return false;
    } 
    MoneyNode *temp = top;
    value = top->value;
    top = top->next;
    delete temp;
    return true;
}
void freeStack(MoneyNode *&top) { // Видалення вузлів стека
    Money value;
    while (top != NULL) {
        pop (top, value);
    }
}
bool parseMoney(const char *token, Money &value) {  // Перетворення рядка на структуру Money
    int hrn = 0;
    int kop = 0;
    int hrnDigits = 0;
    int kopDigits = 0;
    bool dot = false;

    // Посимвольна обробка числа
    for (int i = 0; token[i] != '\0'; i++) {
        // Перевірка десяткової крапки
        if (token[i] == '.') {
            if (dot) {
                return false;
            }
            dot = true;
        }
        else if (token[i] >= '0' && token[i] <= '9') {
            int digit = token[i] - '0';

            // Формування цілої частини
            if (!dot) {
                hrnDigits++;

                if (hrnDigits > 6) {
                    return false;
                }
                hrn = hrn * 10 + digit;
            }
            // Формування дробової частини
            else {
                kopDigits++;
                if (kopDigits > 2) {
                    return false;
                }
                kop = kop * 10 + digit;
            }
        }
        else {
            return false;
        }
    }

    // Перевірка наявності необхідних цифр
    if (hrnDigits == 0 || (dot && kopDigits == 0)) {
        return false;
    }

    // Доповнення дробової частини до двох цифр
    if (kopDigits == 1) {
        kop *= 10;
    }

    Money result = {hrn, kop};
    Money maxPrice = {100000, 0};

    // Перевірка максимально допустимої суми
    if (maxPrice < result) {
        return false;
    }

    value = result;
    return true;
}
bool evalRPN(const char *expr, Money &res) { // Обчислення виразу в оберненому польському записі за допомогою стека
    MoneyNode *top = NULL;

    Money maxPrice = {100000, 0};
    Money zero = {0, 0};

    // Перевірка довжини виразу
    if (strlen(expr) >= 256) {
        return false;
    }

    // Створення копії виразу для strtok
    char expression[256];
    strcpy(expression, expr);

    char *token = strtok(expression, " ");

    while (token != NULL) {

        // Перевірка, чи є токен оператором
        if (strcmp(token, "+") == 0 || strcmp(token, "-") == 0 || strcmp(token, "*") == 0) {
            Money a, b, result;

            // Отримання двох операндів зі стека
            if (!pop(top, b) || !pop(top, a)) {
                freeStack(top);
                return false;
            }

            // Додавання
            if (strcmp(token, "+") == 0) {
                result = a + b;
            }

            // Віднімання
            else if (strcmp(token, "-") == 0) {
                if (a < b) {
                    freeStack(top);
                    return false;
                }
                result = a - b;
            }

            // Множення
            else {
                if (b.kop != 0 || b.hrn < 1 || b.hrn > 100) {
                    freeStack(top);
                    return false;
                }
                result = a * b.hrn;
            }

            // Перевірка максимальної суми
            if (maxPrice < result) {
                freeStack(top);
                return false;
            }

            // Повернення результату у стек
            push(top, result);
        }
        else {
            Money value;

            // Перетворення токена на число
            if (!parseMoney(token, value)) {
                freeStack(top);
                return false;
            }
            push(top, value);
        }

        // Перехід до наступного токена
        token = strtok(NULL, " ");
    }

    // У стеку має залишитися рівно один елемент
    if (top == NULL || top->next != NULL) {
        freeStack(top);
        return false;
    }

    // Отримання кінцевого результату
    Money result;
    pop(top, result);

    // Кінцева вартість має бути більшою за нуль
    if (!(zero < result)) {
        return false;
    }
    res = result;
    return true;
}
struct Master { char name[24]; int completed; Money revenue; Master *next; }; // Структура майстра — вузол кільцевого однозв'язного списку
enum class DeviceType { PHONE = 1, LAPTOP = 2, TV = 3 };
enum class Priority { NORMAL = 1, HIGH = 2, URGENT = 3};
enum class Status { WAITING, REPAIR, DONE };
enum class ActionType { ADD, DELETE };
union DeviceInfo { int imei; char serial[12]; int inches; };
struct Client { char name[16]; char phone[11]; };
struct Date { int day; int month; int year; };
// Повна інформація про одне замовлення.
struct Order { int number; Client client; Date date; DeviceType type; DeviceInfo info; char problem[81]; Priority priority; Money price; Status status; char nameMaster[24]; };
// Вузол двозв’язного списку журналу
struct OrderNode { Order order; OrderNode *prev; OrderNode *next; };
// Початок, кінець та кількість елементів журналуstruct OrderNode { Order order; OrderNode *prev; OrderNode *next; };
struct OrderList { OrderNode *head; OrderNode *tail; int size; };
// Черга містить адреси замовлень із журналу
struct QNode { Order *order; QNode *next; };
// Стек дій зберігає копії замовлень для подальшого скасування
struct ActionNode { ActionType type; Order order; ActionNode *next; };

ostream &operator<<(ostream &out, const Order &o) { // Форматоване виведення одного замовлення у таблиці.
    // Номер замовлення
    out << "| " << right << setw(4) << o.number;

    // Дані клієнта
    out << " | " << left << setw(15) << o.client.name;
    out << " | " << setw(10) << o.client.phone;

    // Дата прийому
    out << " | " << right << setfill('0')
        << setw(2) << o.date.day << "."
        << setw(2) << o.date.month << "."
        << o.date.year << setfill(' ');

    // Тип пристрою та його деталі
    out << left;
    switch (o.type) {
    case DeviceType::PHONE:
        out << " | " << setw(6) << "PHONE";
        out << " | IMEI " << right << setfill('0')
            << setw(6) << o.info.imei
            << setfill(' ') << "   ";
        break;

    case DeviceType::LAPTOP:
        out << " | " << setw(6) << "LAPTOP";
        out << " | SN " << left << setw(11) << o.info.serial;
        break;

    case DeviceType::TV:
        out << " | " << setw(6) << "TV";
        out << " | " << o.info.inches << left << setw(14 - (o.info.inches == 100 ? 3 : 2)) << " inch";
        break;
    }

    // Пріоритет у числовому вигляді
    out << " | " << right << setw(2) << static_cast<int>(o.priority);

    // Статус замовлення
    out << left;
    switch (o.status) {
        case Status::WAITING:
            out << " | " << setw(7) << "WAITING";
            break;

        case Status::REPAIR:
            out << " | " << setw(7) << "REPAIR";
            break;

        case Status::DONE:
            out << " | " << setw(7) << "DONE";
            break;
    }

    // Форматування вартості
    out << " | " << right << setw(6) << o.price << " |";
    return out;
}
// Функція створення кільцевого списку майстрів. Повертає вказівник на першого майстра списку
Master *createMasters(char individualNames[5][24], int n) {
    Master *head = NULL;
    Master *tail = NULL;
    // Створюємо окремий вузол для кожного майстра
    for (int i = 0; i < n; i++) {
        Master *node = new Master;  // Виділяємо динамічну пам'ять для нового майстра
        strcpy(node->name, individualNames[i]);
        node->completed = 0;
        node->revenue.hrn = 0;
        node->revenue.kop = 0;
        node->next = NULL;

        if(head == NULL) {
            head = node;
            tail = node;
        } else {
            tail->next = node; 
            tail = node;
        }
    }
    tail->next = head;  // Замикаємо список у кільце
    return head;  // Повертаємо адресу першого майстра, щоб мати доступ до всього списку в main
}
// Функція звільнення пам'яті кільцевого списку
void freeMasters(Master *&masters) {
    if (masters == NULL) {
        return;
    }
    // Починаємо видалення з другого майстра, першого залишаємо до кінця, щоб визначити, коли завершиться обхід кільця
    Master *current = masters->next;
    while (current != masters) {
        Master *next = current->next;  // Зберігаємо адресу наступного вузла перед видаленням
        delete current;  // Звільняємо пам'ять поточного майстра
        current = next;  // Переходимо до наступного майстра
    }
    delete masters;  // Видаляємо першого майстра
    masters = NULL;
}
void showMenu() {
    cout << endl;
    cout << "Пункт    " << "Операція" << endl;
    cout << "1        " << "Додати замовлення" << endl;
    cout << "2        " << "Журнал замовлень" << endl;
    cout << "3        " << "Видати замовлення майстру" << endl;
    cout << "4        " << "Завершити ремонт" << endl;
    cout << "5        " << "Видалити замовлення" << endl;
    cout << "6        " << "Скасувати останню дію" << endl;
    cout << "7        " << "Звіт" << endl;
    cout << "8        " << "Розвернути журнал" << endl;
    cout << "0        " << "Вийти" << endl;
    cout << "Ваш вибір: ";
}
void enqueue(QNode *&queue, Order *order) {  // Вставлення замовлення у чергу за спаданням пріоритету.
    // Створюємо новий вузол черги
    QNode *node = new QNode;
    node->order = order;
    node->next = NULL;

    // Вставлення на початок черги
    if (queue == NULL || order->priority > queue->order->priority) {
        node->next = queue;
        queue = node;
        return;
    }

    // Пошук потрібного місця для вставлення
    QNode *current = queue;

    // Пропускаємо також рівні пріоритети, щоб зберегти порядок надходження.
    while (current->next != NULL && current->next->order->priority >= order->priority) {
        current = current->next;
    }

    // Вставлення нового вузла
    node->next = current->next;
    current->next = node;
}
Order *dequeue(QNode *&queue) {  // Вилучаємо перший вузол черги, але саме замовлення залишається в журналі
    if (queue == NULL) {
        return NULL;
    }
    QNode *temp = queue;
    Order *order = queue->order;
    queue = queue->next;
    delete temp;
    return order;
}
void removeFromQueue(QNode *&queue, int number) { // Видалення вузла черги за номером замовлення
    QNode *current = queue;
    QNode *prev = NULL;
    // Шукаємо потрібне замовлення
    while (current != NULL) {
        if (current->order->number == number) {
            // Якщо видаляємо перший вузол
            if (prev == NULL) {
                queue = current->next;
            } else {
                prev->next = current->next;
            }
            delete current;
            return;
        }

        prev = current;
        current = current->next;
    }
}
int countQueue(const QNode *queue) { // Підрахунок кількості замовлень у черзі.
    int count = 0;
    const QNode *current = queue;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}
void freeQueue(QNode *&queue) { // Звільняємо вузли черги, не видаляючи замовлення журналу
    while (queue != NULL) {
        QNode *temp = queue;
        queue = queue->next;
        delete temp;
    }
}
void pushAction(ActionNode *&actions, ActionType type, const Order &order) { // Зберігаємо тип дії та копію замовлення на вершині стека
    ActionNode *node = new ActionNode;
    node->type = type;
    node->order = order;
    node->next = actions;
    actions = node;
}
bool popAction(ActionNode *&actions, ActionType &type, Order &order) { // Отримуємо дані останньої дії та видаляємо її зі стека
    if (actions == NULL) {
        return false;
    }
    ActionNode *temp = actions;
    // Зберігаємо дані останньої дії
    type = actions->type;
    order = actions->order;
    // Видаляємо верхній вузол стека
    actions = actions->next;
    delete temp;
    return true;
}
void freeActions(ActionNode *&actions) { // Звільнення всіх вузлів стека дій
    while (actions != NULL) {
        ActionNode *temp = actions;
        actions = actions->next;
        delete temp;
    }
}
// Пункт 1. Введення, перевірка та додавання нового замовлення
void addOrder(OrderList &list, int &nextNumber, QNode *&queue, ActionNode *&actions) {
    // Створюємо вузол, до журналу додаємо його лише після перевірки всіх полів
    OrderNode *node = new OrderNode;
    node->order.number = nextNumber;
    node->order.status = Status::WAITING;
    node->order.nameMaster[0] = '\0';

    node->next = NULL;
    node->prev = NULL;

    char input[256];
    bool valid;
    cout << "Ім'я клієнта: ";
    cin.getline(input, 16);

    valid = strlen(input) >= 1 && strlen(input) <= 15;
    for (int i = 0; input[i] != '\0'; i++) {
        if (!((input[i] >= 'A' && input[i] <= 'Z') || (input[i] >= 'a' && input[i] <= 'z'))) {
            valid = false;
            break;
        }
    }
    if (!valid) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
        delete node;
        return;
    }
    strcpy(node->order.client.name, input);

    cout << "Телефон (10 цифр): ";
    cin.getline(input, 11);
    valid = strlen(input) == 10 && input[0] == '0';
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] < '0' || input[i] > '9') {
            valid = false;
            break;
        }
    }
    if (!valid) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
        delete node;
        return;
    }
    strcpy(node->order.client.phone, input);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    cin.getline(input, 11);

    valid = strlen(input) == 10 && input[2] == '.' && input[5] == '.';
    for (int i = 0; input[i] != '\0'; i++) {
        if (i != 2 && i != 5) {
            if (input[i] < '0' || input[i] > '9') {
                valid = false;
                break;
            }
        }
    }

    if (!valid) {
        cout << "Помилка: некоректний формат дати." << endl;
        delete node;
        return;
    }
    // Розділення дати на день, місяць та рік
    int day, month, year;
    sscanf(input, "%d.%d.%d", &day, &month, &year);

    // Перевірка року та місяця
    if (year < 2000 || year > 2099 || month < 1 || month > 12) {
        cout << "Помилка: некоректна дата." << endl;
        delete node;
        return;
    }

    // Кількість днів у кожному місяці
    int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // Врахування високосного року
    if (year % 4 == 0) {
        daysInMonth[1] = 29;
    }

    // Перевірка дня
    if (day < 1 || day > daysInMonth[month - 1]) {
        cout << "Помилка: некоректна дата." << endl;
        delete node;
        return;
    }

    // Збереження дати
    node->order.date.day = day;
    node->order.date.month = month;
    node->order.date.year = year;

    cout << "Тип пристрою (1 - телефон, 2 - ноутбук, 3 - телевізор): ";
    cin.getline(input, 2);

    valid = strlen(input) == 1 && input[0] >= '1' && input[0] <= '3';
    if (!valid) {
        cout << "Помилка: некоректний тип пристрою." << endl;
        delete node;
        return;
    }
    node->order.type = static_cast<DeviceType>(input[0] - '0');

    // Введення даних залежно від типу пристрою
    switch (node->order.type) {
        case DeviceType::PHONE: {
            cout << "IMEI (6 цифр): ";
            cin.getline(input, 7);
            valid = strlen(input) == 6;

            for (int i = 0; input[i] != '\0'; i++) {
                if (input[i] < '0' || input[i] > '9') {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                sscanf(input, "%d", &node->order.info.imei);
            }
            break;
        }

        case DeviceType::LAPTOP: {
            cout << "Серійний номер: ";
            cin.getline(input, 12);
            valid = strlen(input) >= 1 && strlen(input) <= 11;

            for (int i = 0; input[i] != '\0'; i++) {
                if (!((input[i] >= 'A' && input[i] <= 'Z') || (input[i] >= '0' && input[i] <= '9'))) {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                strcpy(node->order.info.serial, input);
            }
            break;
        }

        case DeviceType::TV: {
            cout << "Діагональ телевізора (19-100): ";
            cin.getline(input, 4);
            valid = strlen(input) >= 2 && strlen(input) <= 3;

            for (int i = 0; input[i] != '\0'; i++) {
                if (input[i] < '0' || input[i] > '9') {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                int inches;
                sscanf(input, "%d", &inches);

                valid = inches >= 19 && inches <= 100;

                if (valid) {
                    node->order.info.inches = inches;
                }
            }
            break;
        }
    }

    // Спільна обробка помилки для всіх типів пристроїв
    if (!valid) {
        cout << "Помилка: некоректні дані пристрою." << endl;
        delete node;
        return;
    }

    // Введення та перевірка опису несправності
    cout << "Опис несправності: ";
    cin.getline(input, 81);

    valid = strlen(input) >= 1 && strlen(input) <= 80;
    if (!valid) {
        cout << "Помилка: некоректний опис несправності." << endl;  
        delete node;
        return;
    }
    strcpy(node->order.problem, input);

    cout << "Пріоритет (1 - звичайний, 2 - підвищений, 3 - терміновий): ";
    cin.getline(input, 2);

    valid = strlen(input) == 1 && input[0] >= '1' && input[0] <= '3';
    if (!valid) {
        cout << "Помилка: некоректний пріоритет." << endl;
        delete node;
        return;
    }
    node->order.priority = static_cast<Priority>(input[0] - '0');

    // Введення виразу для обчислення вартості ремонту
    cout << "Вартість (обернений польський запис): ";
    cin.getline(input, 256);

    // Перевірка введення та обчислення вартості
    if (!evalRPN(input, node->order.price)) {
        cout << "Помилка: некоректний вираз вартості." << endl;
        delete node;
        return;
    }

    // Приєднуємо перевірене замовлення до кінця двозв’язного списку.
    if (list.head == NULL) {
        list.head = node;
        list.tail = node;
    } else {
        list.tail->next = node;
        node->prev = list.tail;
        list.tail = node;
    }
    // Оновлюємо розмір журналу, чергу та історію дій
    list.size++;
    enqueue(queue, &node->order);
    pushAction(actions, ActionType::ADD, node->order);
    cout << "Замовлення №" << node->order.number << " додано: вартість " << node->order.price << " грн, у черзі на ремонт: " << countQueue(queue) << "." << endl;
    nextNumber++;
}
void freeOrders(OrderList &list) { // Звільнення всіх вузлів журналу
    while (list.head != NULL) {
        OrderNode *temp = list.head;
        list.head = list.head->next;
        delete temp;
    }

    list.tail = NULL;
    list.size = 0;
}
// Пункт 2. Виведення журналу
void showOrders(const OrderList &list, const QNode *queue) {
    // Перевірка, чи журнал порожній
    if (list.head == NULL) {
        cout << "Журнал замовлень порожній." << endl;
        return;
    }

    const char *line = "+------+-----------------+------------+------------+--------+----------------+----+---------+-----------+";

    // Виведення заголовка таблиці
    cout << line << endl;
    cout << "|    № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |" << endl;
    cout << line << endl;

    // Починаємо обхід з першого замовлення
    const OrderNode *current = list.head;

    // Виведення всіх замовлень
    while (current != NULL) {
        cout << current->order << endl;
        current = current->next;
    }
    cout << line << endl;

    // Виведення кількості замовлень
    cout << "Усього замовлень: " << list.size << ", у черзі на ремонт: " << countQueue(queue) << endl;
}
// Пункт 3. Передача першого замовлення з черги наступному майстру
void assignOrder(QNode *&queue, Master *&masters) {
    if (queue == NULL) {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }
    // Отримуємо перше замовлення з черги
    Order *order = dequeue(queue);
    order->status = Status::REPAIR;
    strcpy(order->nameMaster, masters->name);

    // Виведення інформації про видане замовлення
    cout << "Замовлення №" << order->number << " (пріоритет " << static_cast<int>(order->priority)
         << ") передано майстру " << masters->name << "." << endl;
    cout << "Несправність: " << order->problem << endl;
    cout << "У черзі залишилось: " << countQueue(queue) << endl;
    // Переходимо до наступного майстра
    masters = masters->next;
}
// Пошук замовлення за номером, повертаємо адресу оригіналу в журналі
Order *findOrder(const OrderList &list, int number) {
    OrderNode *current = list.head;
    while (current != NULL) {
        if (current->order.number == number) {
            return &current->order;
        }
        current = current->next;
    }
    // Замовлення не знайдено
    return NULL;
}
// Пошук майстра за іменем шляхом одного повного обходу кільця
Master *findMaster(Master *masters, const char *name) {
    if (masters == NULL) {
        return NULL;
    }
    Master *current = masters;
    do {
        if (strcmp(current->name, name) == 0) {
            return current;
        }
        current = current->next;
    } while (current != masters);
    return NULL;
}
// Пункт 4. Завершення ремонту та оновлення статистики майстра
void completeOrder(OrderList &list, Master *masters) {
    char input[256];
    int number;
    cout << "Введіть номер замовлення: ";
    cin.getline(input, 256);
    // Перевірка введеного номера
    bool valid = strlen(input) > 0 && strlen(input) <= 9;

    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] < '0' || input[i] > '9') {
            valid = false;
            break;
        }
    }

    if (!valid) {
        cout << "Помилка: некоректний номер." << endl;
        return;
    }
    sscanf(input, "%d", &number);

    // Пошук замовлення
    Order *order = findOrder(list, number);
    if (order == NULL) {
        cout << "Замовлення не знайдено." << endl;
        return;
    }

    // Перевірка статусу замовлення
    if (order->status != Status::REPAIR) {
        cout << "Помилка: замовлення не перебуває в ремонті." << endl;
        return;
    }

    // Пошук майстра
    Master *master = findMaster(masters, order->nameMaster);
    if (master == NULL) {
        cout << "Майстра не знайдено." << endl;
        return;
    }
    // Завершення ремонту
    order->status = Status::DONE;
    // Оновлення статистики майстра
    master->completed++;
    master->revenue = master->revenue + order->price;

    // Виведення результату
    cout << "Замовлення №" << order->number << " завершено.";
    cout << "Майстер: " << master->name << ": виконано " << master->completed << ", виручка " << order->price << " грн" << endl;
}
// Вилучення вузла з двозв’язного списку з оновленням head і tail.
void removeOrderNode(OrderList &list, OrderNode *node) {
    // Відновлюємо зв'язок з попереднім вузлом
    if (node->prev != NULL) {
        node->prev->next = node->next;
    } else {
        list.head = node->next;
    }
    // Відновлюємо зв'язок з наступним вузлом
    if (node->next != NULL) {
        node->next->prev = node->prev;
    } else {
        list.tail = node->prev;
    }
    delete node;
    list.size--;
}
// Пункт 5. Видалення замовлення
void deleteOrder(OrderList &list, QNode *&queue, ActionNode *&actions) {
    char input[256];
    int number;
    cout << "Номер замовлення: ";
    cin.getline(input, 256);
    bool valid = strlen(input) > 0 && strlen(input) <= 9;
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] < '0' || input[i] > '9') {
            valid = false;
            break;
        }
    }
    if (!valid) {
        cout << "Помилка: некоректний номер." << endl;
        return;
    }
    sscanf(input, "%d", &number);

    // Пошук вузла замовлення
    OrderNode *current = list.head;
    while (current != NULL && current->order.number != number) {
        current = current->next;
    }
    // Якщо замовлення не знайдено
    if (current == NULL) {
        cout << "Замовлення не знайдено." << endl;
        return;
    }
    // Перевірка статусу
    if (current->order.status != Status::WAITING) {
        cout << "Помилка: видалити можна лише замовлення зі статусом WAITING." << endl;
        return;
    }

    // Зберігаємо копію замовлення у стеку дій
    pushAction(actions, ActionType::DELETE, current->order);
    // Видаляємо замовлення з черги
    removeFromQueue(queue, number);
    // Видаляємо замовлення з журналу
    removeOrderNode(list, current);
    cout << "Замовлення №" << number << " видалено. У журналі: " << list.size << ", у черзі: " << countQueue(queue) << "." << endl;
}
// Пункт 6. Скасування останнього додавання або видалення
void undoAction(OrderList &list, QNode *&queue, ActionNode *&actions) {
    if (actions == NULL) {
        cout << "Немає дій для скасування." << endl;
        return;
    }
    ActionType type;
    Order order;
    // Скасування додавання замовлення
    if (actions->type == ActionType::ADD) {
        OrderNode *current = list.head;
        // Пошук замовлення в журналі
        while (current != NULL && current->order.number != actions->order.number) {
            current = current->next;
        }
        if (current == NULL) {
            cout << "Замовлення не знайдено." << endl;
            return;
        }
        if (current->order.status != Status::WAITING) {
            cout << "Неможливо скасувати додавання." << endl;
            return;
        }
        // Видалення останньої дії зі стека
        popAction(actions, type, order);
        // Видалення замовлення з черги та журналу
        removeFromQueue(queue, order.number);
        removeOrderNode(list, current);
        cout << "Скасовано додавання замовлення №" << order.number << "." << endl;
    } else if (actions->type == ActionType::DELETE) { // Скасування видалення замовлення
        popAction(actions, type, order);
        // Створення нового вузла зі збереженими даними
        OrderNode *node = new OrderNode;

        node->order = order;
        node->next = NULL;
        node->prev = list.tail;

        // Додавання замовлення в кінець журналу
        if (list.head == NULL) {
            list.head = node;
            list.tail = node;
        } else {
            list.tail->next = node;
            list.tail = node;
        }
        list.size++;
        // Повернення замовлення в чергу
        enqueue(queue, &node->order);
        cout << "Скасовано видалення замовлення №" << order.number << ": його повернуто в кінець журналу і в чергу." << endl;
    }
}
// Пункт 7. Звіт за вартістю замовлень і статистикою майстрів
void showReport(const OrderList &list, Master *masters) {
    Money revenue = {0, 0};
    if (list.size == 0) {
        cout << "Журнал замовлень порожній." << endl;
    } else {
        // Створюємо динамічний масив вказівників на замовлення
        Order **orders = new Order*[list.size];
        OrderNode *current = list.head;
        // Заповнюємо масив адресами замовлень
        for (int i = 0; i < list.size; i++) {
            orders[i] = &current->order;
            current = current->next;
        }

        // Сортування вибором за спаданням вартості
        for (int i = 0; i < list.size - 1; i++) {
            int maxIndex = i;
            for (int j = i + 1; j < list.size; j++) {
                if (orders[maxIndex]->price < orders[j]->price) {
                    maxIndex = j;
                }
            }
            Order *temp = orders[i];
            orders[i] = orders[maxIndex];
            orders[maxIndex] = temp;
        }

        // Виведення відсортованих замовлень
        cout << "Замовлення за вартістю:" << endl;
        for (int i = 0; i < list.size; i++) {
            cout << "  №" << orders[i]->number << "    " << right << setw(6)
                 << orders[i]->price << " грн  ";
            switch (orders[i]->status) {
                case Status::WAITING:
                    cout << "WAITING";
                    break;
                case Status::REPAIR:
                    cout << "REPAIR";
                    break;
                case Status::DONE:
                    cout << "DONE";
                    break;
            }
            cout << endl;
            // Підрахунок виручки за завершеними ремонтами
            if (orders[i]->status == Status::DONE) {
                revenue = revenue + orders[i]->price;
            }
        }
        Money difference = orders[0]->price - orders[list.size - 1]->price;
        cout << "Різниця між найдорожчим і найдешевшим: " << difference << " грн" << endl;
        // Звільнення пам'яті масиву
        delete[] orders;
    }

    cout << "Виручка за завершеними ремонтами: " << revenue << " грн" << endl;

    // Виведення статистики майстрів
    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    if (masters != NULL) {
        Master *current = masters;
        do {
            cout << "  " << left << setw(13) << current->name << "виконано: " << current->completed
                 << ", виручка: " << current->revenue << " грн" << endl;
            current = current->next;
        } while (current != masters);
    }
}
// Пункт 8. Розворот двозв’язного списку без переміщення самих замовлень
void reverseOrders(OrderList &list) {
    if (list.head == NULL) {
        cout << "Журнал замовлень порожній." << endl;
        return;
    }
    OrderNode *current = list.head;
    // Обхід усіх вузлів журналу
    while (current != NULL) {
        OrderNode *temp = current->next; // Зберігаємо адресу наступного вузла
        current->next = current->prev;  // Міняємо місцями next і prev
        current->prev = temp;
        current = temp; // Переходимо до наступного вузла
    }
    // Міняємо місцями початок і кінець списку
    OrderNode *temp = list.head;
    list.head = list.tail;
    list.tail = temp;
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head->order.number << ", останнім №" << list.tail->order.number << "." << endl;
}
int main() {
    // Введення кількості майстрів
    int n;
    char input[2];
    cout << "Кількість майстрів (від 1 до 5): ";
    cin.getline(input, 2);
    if (strlen(input) != 1 || input[0] < '1' || input[0] > '5') {
        cout << "Помилка: некоректна кількість майстрів." << endl;
        return 0;
    }
    n = input[0] - '0';

    // Введення імен майстрів
    char names[256];
    char individualNames[5][24];
    int count = 0;
    cout << "Імена майстрів через пробіл: ";
    cin.getline(names, 256);
    // Розділяємо введений рядок на окремі слова
    char *name = strtok(names, " ");
    while (name != NULL) {
        if (count >= n || strlen(name) > 23) {
            cout << "Помилка: некоректні імена майстрів." << endl;
            return 0;
        }
        for (int i = 0; name[i] != '\0'; i++) {
            char c = name[i];
            if (!(c >= 'A' && c <= 'Z' || c >= 'a' && c <= 'z')) {
                cout << "Помилка: ім'я повинно складатися лише з латинських літер" << endl;
                return 0;
            }
        }
        for (int i = 0; i < count; i++) {
            if (strcmp(name, individualNames[i]) == 0) {
                cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
                return 0;
            }
        }
        strcpy(individualNames[count], name);
        count++;
        name = strtok(NULL, " ");
    }
    if (count != n) {
        cout << "Помилка: кількість імен має дорівнювати " << n << endl;
        return 0;
    }

    // Створення кільцевого списку
    Master *masters = createMasters(individualNames, n);

    OrderList list = {NULL, NULL, 0};
    int nextNumber = 101;
    QNode *queue = NULL;
    ActionNode *actions = NULL;

    int choice;
    char menuInput[2];

    do {
        showMenu();
        cin.getline(menuInput, 2);
        while (cin.fail() || strlen(menuInput) != 1 || menuInput[0] < '0' || menuInput[0] > '8') {
            if (cin.eof()) {
                freeMasters(masters);
                return 0;
            }   
            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
            }
            cout << "Помилка. Введіть число від 0 до 8: ";
            cin.getline(menuInput, 2);
        }
        choice = menuInput[0] - '0';

        switch (choice) {
            case 1: addOrder(list, nextNumber, queue, actions); break;
            case 2: showOrders(list, queue); break;
            case 3: assignOrder(queue, masters); break;
            case 4: completeOrder(list, masters); break;
            case 5: deleteOrder(list, queue, actions); break;
            case 6: undoAction(list, queue, actions); break;
            case 7: showReport(list, masters); break;
            case 8: reverseOrders(list); break;
            case 0: break;
        }
    } while (choice != 0);
    
    // Видаляємо всі вузли кільцевого списку майстрів, щоб уникнути витоку динамічної пам'яті
    freeQueue(queue);
    freeActions(actions);
    freeOrders(list);
    freeMasters(masters);  
    return 0;
}