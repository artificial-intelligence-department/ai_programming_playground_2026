#include <iostream> 
#include <iomanip>
#include <cstdio>
#include <cstring> 
#include <cctype>

using namespace std;

enum class DeviceType { PHONE = 1, LAPTOP, TV};

enum class Status { WAITING, REPAIR, DONE };

struct Money {
    int hrn; 
    int kop;
};
// Перевантаження операцій для Money
Money operator+(const Money &a, const Money &b) {
    Money sum;
    sum.kop = a.kop + b.kop;
    sum.hrn = a.hrn + b.hrn;

    if (sum.kop >= 100) {
        sum.kop -= 100;
        sum.hrn++;
    }
    return sum;
}

Money operator-(const Money &a, const Money &b) {
    Money subtr;
    subtr.kop = a.kop - b.kop;
    subtr.hrn = a.hrn - b.hrn;

    if (subtr.kop < 0) {
        subtr.kop += 100;
        subtr.hrn--;
    }
    return subtr;
}

Money operator*(const Money &a, int num) {
    Money multip;
    multip.kop = a.kop * num;
    multip.hrn = a.hrn * num + multip.kop / 100; // цілі гривні з копійок додаємо до гривень
    multip.kop = multip.kop % 100; // залишаємо тільки залишок копійок

    return multip;
}

bool operator<(const Money &a, const Money &b) {
    if (a.hrn < b.hrn || (a.hrn == b.hrn && a.kop < b.kop)) return true;
    else return false;
}

ostream& operator<<(ostream &os, const Money &m) {
    os << m.hrn << "." << setw(2) << setfill('0') << m.kop << setfill(' ');
    return os;
}

struct Date {
    int day;
    int month;
    int year;
};

struct Client {
    char name[16];
    char number[11];
};

union DeviceInfo { 
    int imei;
    char serial[12]; 
    int inches;
};
 // Головна структура замовлення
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
    char master[32];
};
// Перевантаження виводу одного замовлення у вигляді рядка таблиці
ostream& operator<<(ostream &os, const Order &ord) {
    char details[20];
    char row[256];
    const char *gadgetType = "";
    const char *orderStatus = "";
    char orderPrice[20];

    // Формуємо рядок деталей залежно від того яке поле union зараз активне
    switch (ord.type) {
        case DeviceType::PHONE:
            gadgetType = "PHONE";
            sprintf(details, "IMEI %06d", ord.info.imei);
            break;
        case DeviceType::LAPTOP:
            gadgetType = "LAPTOP";
            sprintf(details, "SN %s", ord.info.serial);
            break;
        case DeviceType::TV:
            gadgetType = "TV";
            sprintf(details, "%d inch", ord.info.inches);
            break;
    }
    // Переводимо enum статусу у текстовий вигляд
    switch (ord.status) {
        case Status::WAITING:
            orderStatus = "WAITING";
            break;
        case Status::REPAIR:
            orderStatus = "REPAIR";
            break;
        case Status::DONE:
            orderStatus = "DONE";
            break;
    }
    sprintf (orderPrice, "%d.%02d", ord.price.hrn, ord.price.kop);

    sprintf(row, "| %3d | %-15s | %-10s | %02d.%02d.%4d | %-6s | %-14s | %2d | %-7s | %9s |",
            ord.id, ord.client.name, ord.client.number, ord.date.day, ord.date.month, ord.date.year,
            gadgetType, details, ord.priority, orderStatus, orderPrice);
    
    os << row;
    return os;
}
// Безпечне зчитування рядка: якщо ввели забагато символів чистить буфер потоку
void readLine(char *buf, int size) {
    cin.getline(buf, size);
    if (cin.fail() && !cin.eof()) {
        cin.clear();
        cin.ignore(10000, '\n');
    }
}
// Перевірка чи є рядок коректним невід'ємним цілим числом
bool isCorrect(const char *line, int &res) {
    if (line[0] == '\0') {
        return false;
    }
    long long val = 0;
    for (int i = 0; line[i] != '\0'; i++) {
        if (!isdigit(line[i])) {
            return false;
        }
        int dig = line[i] - '0';
        val = val * 10 + dig;
        if (val > 1000000000) return false;
    }
    res = (int)val;
    return true;
}
// Валідація номера телефону: рівно 10 цифр, починається з '0'
bool isValPhone(const char *line) {
    if (strlen(line) != 10 || line[0] != '0') {
        return false;
    }
    for (int i = 1; i < 10; i++) {
        if (!isdigit(line[i])) {
            return false;
        }
    }
    return true;
}

bool isValName(const char *line, int size) {
    int len = strlen(line);
    if (len == 0 || len > size) return false;
    for (int i = 0; i < len; i++) {
        if (!isalpha(line[i])) {
            return false;
        }
    }
    return true;
}

bool isValSer(const char *line) {
    int len = strlen(line);
    if (len == 0 || len > 11) {
        return false;
    }
    for (int i = 0; i < len; i++) {
        if (!isupper(line[i]) && !isdigit(line[i])) {
            return false;
        }
    }
    return true;
}

bool isValDate(const char *line, Date &res) {
    int len = strlen(line);
    if (len != 10 || line[2] != '.' || line[5] != '.') {
        return false;
    }
    for (int i = 0; i < len; i++) {
        if (i == 2 || i == 5) {
            continue;
        }
        if (!isdigit(line[i])) {
            return false;
        }
    }
    // Перетворюємо відповідні символи у день місяць та рік
    int d = (line[0] - '0') * 10 + (line[1] - '0');
    int m = (line[3] - '0') * 10 + (line[4] - '0');
    int y = (line[6] - '0') * 1000 + (line[7] - '0') * 100 + (line[8] - '0') * 10 + (line[9] - '0');

    if (y < 2000 || y > 2099) {
        return false;
    }
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (y % 4 == 0) days[1] = 29;
    
    if (m < 1 || m > 12) return false;

    if (d < 1 || d > days[m - 1]) return false;

    res = {d, m, y};
    return true;
}
// Вузол числового стеку для обчислення оберненого польського запису
struct NumSt {
    long long val;
    NumSt *next;
};

void push(NumSt *&top, long long val) {
    NumSt *node = new NumSt;
    node->val = val;
    node->next = top;
    top = node;
}

bool pop(NumSt *&top, long long &val) {
    if (top == nullptr) return false;

    NumSt *tmp = top;
    val = top->val;
    top = top->next;
    delete tmp;
    return true;
}

void clearStack(NumSt *&top) {
    long long clear;
    while (top != nullptr) {
        pop(top, clear);
    }
}
// Парсинг одного грошового числа
bool isValMoney(const char *line, long long &kop) {
    int i = 0;
    long long hrn = 0;
    int hrnDig = 0;
    // Зчитуємо цілу частину (гривні) до крапки або кінця рядка
    while(line[i] != '\0' && line[i] != '.') {
        if (!isdigit(line[i])) return false;

        hrn = hrn * 10 + (line[i] - '0');
        hrnDig++;
        i++;
        if (hrnDig > 6) return false;
    }
    if (hrnDig == 0) return false;

    long long cent = 0;
    int kopDig = 0;
    // Якщо є крапка — зчитуємо дробову частину (1 або 2 цифри копійок)
    if (line[i] == '.') {
        i++;
        while(line[i] != '\0') {
            if (!isdigit(line[i])) return false;

            cent = cent * 10 + (line[i] - '0');
            kopDig++;
            i++;
            if (kopDig > 2) return false;
        }
        if (kopDig == 0) return false;
    }
    if (kopDig == 1) cent = cent * 10;
    kop = hrn * 100 + cent;
    return true;
}
// Обчислення вартості за виразом в оберненому польському записі
bool evalRPN(const char *expr, Money &res) {
    NumSt *top = nullptr;
    const long long maxkop = 10000000;
    
    char copy[256];
    strcpy(copy, expr);
    char *tok = strtok(copy, " ");

    if (tok == nullptr) {
        cout << "Помилка: порожній вираз\n";
        return false;
    }

    while (tok != nullptr) {

        if (strlen(tok) == 1 && (*tok == '+' || *tok == '-' || *tok == '*')) {
            long long a, b;

            if (!pop(top, b) || !pop(top, a)) {
                clearStack(top);
                cout << "Помилка: для операції '" << *tok << "'бракує чисел\n";
                return false;
            }

            if (*tok == '+') {
                long long sum = a + b;

                if (sum > maxkop) {
                    clearStack(top);
                    cout << "Помилка: сума перевищує 100000.00 грн\n";
                    return false;
                }
                push(top, sum);

            } else if (*tok == '-') {
                long long diff = a - b;

                if (a < b) {
                    clearStack(top);
                    cout << "Помилка: проміжний результат від'ємний\n";
                    return false;
                }
                push(top, diff);

            } else if(*tok == '*') {
                if (b % 100 != 0 || b / 100 < 1 || b / 100 > 100) {
                    clearStack(top);
                    cout << "Помилка: множник має бути цілим числом від 1 до 100\n";
                    return false;
                }

                long long multip = a * (b / 100);
                if (multip > maxkop) {
                    clearStack(top);
                    cout << "Помилка: добуток перевищує 100000.00\n";
                    return false;
                }
                push(top, multip);
            }
        } else {
            long long val;
            if (!isValMoney(tok, val)) {
                clearStack(top);
                cout << "Помилка: <<" << tok << ">> не є числом або операцією\n";
                return false;
            }
            if (val > maxkop) {
                clearStack(top);
                cout << "Помилка: число перевищує 100000.00\n";
                return false;
            }
            push(top, val);
        }
        tok = strtok(nullptr, " ");
    }
    long long ans;
    pop(top, ans);
    // Якщо після обчислень у стеку лишилися зайві операнди то вираз некоректний
    if (top != nullptr) {
        int count = 1;
        long long random;

        while (pop(top, random)) {
            count++;
        }
        cout << "Помилка: у стеку залишилось чисел: " << count << ", а має бути одне\n";
        return false;
    }
    if (ans == 0) {
        clearStack(top);
        cout << "Помилка: кінцевий результат 0.00\n";
        return false;
    }
    res.hrn = ans / 100;
    res.kop = ans % 100;
    return true;
}

struct OrderNode {
    Order data;
    OrderNode *prew;
    OrderNode *next;
};

struct OrderList {
    OrderNode *head = nullptr;
    OrderNode *tail = nullptr;
    int size = 0;
};
// Додавання нового замовлення в кінець журналу за O(1)
void addOrder(const Order &ord, OrderList &list) {
    OrderNode *node = new OrderNode;
    node->data = ord;
    node->next = nullptr;

    if (list.head == nullptr) {
        node->prew = nullptr;
        list.head = node;
        list.tail = node;
        list.size++;
    } else {
        node->prew = list.tail;
        list.tail->next = node;
        list.tail = node;
        list.size++;
    }
}
// Пошук вузла замовлення в журналі за його унікальним номером
OrderNode *findById(const OrderList &list, int id) {
    OrderNode *cur = list.head;
    while (cur != nullptr) {
        if (cur->data.id == id) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

void printJournal(const OrderList &list, int queueSize) {
    if (list.head == nullptr) {
        cout << "Журнал порожній\n";
        return;
    }
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n";
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";

    OrderNode *cur = list.head;
    while (cur != nullptr) {
        cout << cur->data << "\n";
        cur = cur->next;
    }
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    cout << "Усього замовлень: " << list.size << ", у черзі на ремонт " << queueSize << "\n";
}
// Видалення конкретного вузла з двозв'язного списку з перез'єднанням сусідів
void removeOrder(OrderList &list, OrderNode *node) {
    if (node == nullptr) return;

    if (node->next != nullptr) {
        node->next->prew = node->prew;
    } else {
        list.tail = node->prew;
    }
    if (node->prew != nullptr) {
        node->prew->next = node->next;
    } else {
        list.head = node->next;
    }
    delete node;
    list.size--;
}
// Розворот двозв'язного списку на місці без створення нових вузлів
void reverseJournal(OrderList &list) {
    OrderNode *cur = list.head;
    while (cur != nullptr) {
        OrderNode *next = cur->next;
        // Міняємо місцями вказівники вперед і назад для поточного вузла
        OrderNode *temp = cur->next;
        cur->next = cur->prew;
        cur->prew = temp;
        cur = next;
    }
    OrderNode *temp = list.head;
    list.head = list.tail;
    list.tail = temp;
}
// Повне очищення журналу перед завершенням програми
void clearJournal(OrderList &list) {
    while(list.head != nullptr) {
        removeOrder(list, list.head);
    }
}
// Вузол однозв'язного списку для пріоритетної черги на ремонт
struct QNode {
    Order *order;
    QNode *next;
};
// Вставка в пріоритетну чергу чим вищий приорітет тим ближче до основи
void enqueue(QNode *&head, Order *ord) {
    QNode *node = new QNode;
    node->order = ord;
    node->next = nullptr;
    if (head == nullptr || ord->priority > head->order->priority) {
        node->next = head;
        head = node;
        return;
    } 
    // Знак >= гарантує що серед однакових пріоритетів першим піде той хто прийшов раніше
    QNode *cur = head;
    while (cur->next != nullptr && cur->next->order->priority >= ord->priority) {
        cur = cur->next;
    }
    node->next = cur->next;
    cur->next = node;
}
// Вилучення найпріоритетнішого замовлення з початку черги
Order *dequeue(QNode *&head) {
    if (head == nullptr) return nullptr;

    QNode *temp = head;
    Order *ord = head->order;
    head = head->next;
    delete temp;
    return ord; 
}
// Видалення конкретного замовлення з довільної позиції черги (при скасуванні або видаленні)
void removeQueue(QNode *&head, const Order *target) {
    if (head == nullptr) return;

    if (head->order == target) {
        QNode *temp = head;
        head = head->next;
        delete temp;
        return;
    }

    QNode *cur = head;
    while (cur->next != nullptr && cur->next->order != target) {
        cur = cur->next;
    }
    if (cur->next != nullptr) {
        QNode *temp = cur->next;
        cur->next = temp->next;
        delete temp;
    }

}
// Підрахунок кількості елементів у черзі на ремонт
int QueueSize(const QNode *head) {
    int count = 0;
    while (head != nullptr) {
        head = head->next;
        count++;
    }
    return count;
}
// Повне очищення черги перед виходом із програми
void clearQueue(QNode *&head) {
    while(dequeue(head) != nullptr) {

    }
}
// Вузол кільцевого однозв'язного списку майстрів
struct Master {
    char name[24];
    int completed;
    Money earn;
    Master *next;
};

void freeMasters(Master *head) {
    while (head != nullptr) {
        Master *tmp = head;
        head = head->next;
        delete tmp;
    }
}
// Зчитування та ініціалізація кільцевого списку майстрів на старті програми
bool initMasters(Master *&curMaster) {
    int n;
    char buf[256];

    cout << "Кількість майстрів (від 1 до 5): ";
    readLine(buf, 256);
    if (!isCorrect(buf, n) || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5\n";
        return false;
    }

    cout << "Імена майстрів через пробіл: ";
    readLine(buf, 256);

    Master *head = nullptr;
    Master *tail = nullptr;
    int count = 0;

    char *tok = strtok(buf, " ");
    while (tok != nullptr) {
        if (!isValName(tok, 23)) {
            freeMasters(head);
            cout << "Помилка: кількість імен має дорівнювати " << n
                 << ", кожне ім'я з латинських літер, до 23 символів\n";
            return false;
        }
        // Перевіряємо, щоб імена майстрів не дублювалися
        for (Master *p = head; p != nullptr; p = p->next) {
            if (strcmp(p->name, tok) == 0) {
                freeMasters(head);
                cout << "Помилка: імена майстрів не повинні повторюватися\n";
                return false;
            }
        }

        Master *node = new Master;
        strcpy(node->name, tok);
        node->completed = 0;
        node->earn = {0, 0};
        node->next = nullptr;

        if (head == nullptr) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
        count++;

        tok = strtok(nullptr, " ");
    }

    if (count != n) {
        freeMasters(head);
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів\n";
        return false;
    }
    // Замикаємо останнього майстра на першого, утворюючи кільцевий список
    tail->next = head;
    curMaster = head;
    return true;
}
// Обхід кільцевого списку майстрів через do-while, починаючи з наступного в черзі
void printMasters(const Master *curMaster) {
    if (curMaster == nullptr) return;

    cout << "Майстри, починаючи з наступного в черзі:\n";
    const Master *p = curMaster;
    do {
        cout << "  " << left << setw(13) << p->name << right
             << "виконано: " << p->completed
             << ", виручка: " << p->earn << " грн\n";
        p = p->next;
    } while (p != curMaster);
}
// Очищення кільцевого списку майстрів
void clearMasters(Master *&curMaster) {
    if (curMaster == nullptr) return;

    Master *head = curMaster->next;
    curMaster->next = nullptr;
    freeMasters(head);
    curMaster = nullptr;
}

enum class ActionType { ADD, REMOVE };
// Вузол стеку історії дій
struct Action {
    ActionType type;
    Order order;
    Action *next;
};
// Запис нової дії на верхівку стеку історії
void pushAction(Action *&top, ActionType type, const Order &ord) {
    Action *node = new Action;
    node->type = type;
    node->order = ord;
    node->next = top;
    top = node;
}
// Зняття останньої дії зі стеку історії
bool popAction(Action *&top, ActionType &type, Order &ord) {
    if (top == nullptr) return false;

    Action *tmp = top;
    type = top->type;
    ord = top->order;

    top = top->next;
    delete tmp;
    return true;
}
// Очищення стеку історії при виході з програми
void clearActions(Action *&top) {
    ActionType smth;
    Order something;
    while (popAction(top, smth, something)) {
    }
}
// Пункт 1: Прийом і валідація нового замовлення
void choice_1(OrderList &list, QNode *&qHead, Action *&actionTop, int &nextId) {
    Order ord;
    char buf[256];

    cout << "Ім'я клієнта: ";
    readLine(buf, 256);
    if (!isValName(buf, 15)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер\n";
        return;
    }
    strcpy(ord.client.name, buf);

    cout << "Телефон (10 цифр): ";
    readLine(buf, 256);
    if (!isValPhone(buf)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0\n";
        return;
    }
    strcpy(ord.client.number, buf);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    readLine(buf, 256);
    if (!isValDate(buf, ord.date)) {
        cout << "Помилка: некоректна дата\n";
        return;
    }

    int typeNum;
    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    readLine(buf, 256);
    if (!isCorrect(buf, typeNum) || typeNum < 1 || typeNum > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3\n";
        return;
    }
    if (typeNum == 1) ord.type = DeviceType::PHONE;
    else if (typeNum == 2) ord.type = DeviceType::LAPTOP;
    else ord.type = DeviceType::TV;

    if (ord.type == DeviceType::PHONE) {
        cout << "Останні 6 цифр IMEI: ";
        readLine(buf, 256);
        if (strlen(buf) != 6 || !isCorrect(buf, ord.info.imei)) {
            cout << "Помилка: потрібно рівно 6 цифр\n";
            return;
        }
    } else if (ord.type == DeviceType::LAPTOP) {
        cout << "Серійний номер: ";
        readLine(buf, 256);
        if (!isValSer(buf)) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер або цифр\n";
            return;
        }
        strcpy(ord.info.serial, buf);
    } else if (ord.type == DeviceType::TV) {
        cout << "Діагональ (дюйми): ";
        readLine(buf, 256);
        if (!isCorrect(buf, ord.info.inches) || ord.info.inches < 19 || ord.info.inches > 100) {
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100\n";
            return;
        }
    }

    cout << "Опис несправності: ";
    readLine(buf, 256);
    int probLen = strlen(buf);
    if (probLen < 1 || probLen > 80) {
        cout << "Помилка: опис несправності має містити від 1 до 80 символів\n";
        return;
    }
    strcpy(ord.problem, buf);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    readLine(buf, 256);
    if (!isCorrect(buf, ord.priority) || ord.priority < 1 || ord.priority > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3\n";
        return;
    }

    cout << "Вартість (обернений польський запис): ";
    readLine(buf, 256);
    if (!evalRPN(buf, ord.price)) {
        return;
    }

    ord.id = nextId++;
    ord.status = Status::WAITING;
    ord.master[0] = '\0';

    addOrder(ord, list);
    enqueue(qHead, &list.tail->data);
    pushAction(actionTop, ActionType::ADD, ord);

    cout << "Замовлення №" << ord.id << " додано: вартість "
    << ord.price << " грн, у черзі на ремонт: " << QueueSize(qHead) << "\n";


}
// Пункт 3: Видача найпріоритетнішого замовлення поточному майстру по колу
void choice_3(QNode *&qHead, Master *&curMaster) {
    Order *ord = dequeue(qHead);
    if (ord == nullptr) {
        cout << "Черга на ремонт порожня\n";
        return;
    }
    ord->status = Status::REPAIR;
    strcpy(ord->master, curMaster->name);

    cout << "Замовлення №" << ord->id << " (пріоритет " << ord->priority
    << ") передано майстру " << curMaster->name << ".\n";
    cout << "Несправність: " << ord->problem << "\n";
    cout << "У черзі залишилось: " << QueueSize(qHead) << "\n";

    curMaster = curMaster->next;
}
// Пункт 4: Позначення замовлення як виконаного і нарахування виручки майстру
void choice_4(OrderList &list, Master *curMaster) {
    char buf[256];
    int id;

    cout << "Номер замовлення: ";
    readLine(buf, 256);
    if (!isCorrect(buf, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом\n";
        return;
    }

    OrderNode *node = findById(list, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено\n";
        return;
    }

    if (node->data.status == Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру\n";
        return;
    }
    if (node->data.status == Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено\n";
        return;
    }

    node->data.status = Status::DONE;

    if (curMaster != nullptr) {
        Master *p = curMaster;
        do {
            if (strcmp(p->name, node->data.master) == 0) {
                p->completed++;
                p->earn = p->earn + node->data.price;
                cout << "Ремонт замовлення №" << id << " завершено. Майстер " << p->name
                << ": виконано " << p->completed << ", виручка " << p->earn << " грн\n";
                break;
            }
            p = p->next;
        } while (p != curMaster);
    }
}
// Шукаємо майстра закріпленого за цим замовленням і оновлюємо його статистику
void choice_5(OrderList &list, QNode *&qHead, Action *&actionTop) {
    char buf[256];
    int id;

    cout << "Номер замовлення: ";
    readLine(buf, 256);
    if (!isCorrect(buf, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом\n";
        return;
    }

    OrderNode *node = findById(list, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено\n";
        return;
    }

    if (node->data.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення яке очікує в черзі\n";
        return;
    }

    pushAction(actionTop, ActionType::REMOVE, node->data);

    removeQueue(qHead, &node->data);

    removeOrder(list, node);

    cout << "Замовлення №" << id << " видалено. У журналі: "
    << list.size << ", у черзі: " << QueueSize(qHead) << "\n";
}
// Пункт 6: Скасування останньої дії додавання або видалення
void choice_6(OrderList &list, QNode *&qHead, Action *&actionTop) {
    ActionType type;
    Order ord;
    if (!popAction(actionTop, type, ord)) {
        cout << "Немає дій для скасування\n";
        return;
    }

    if (type == ActionType::ADD) {
        OrderNode *node = findById(list, ord.id);
        if (node != nullptr && node->data.status == Status::WAITING) {
            removeQueue(qHead, &node->data);
            removeOrder(list, node);

            cout << "Скасовано додавання замовлення №" << ord.id 
            << ": його вилучено з журналу та черги\n";
            return;
        } else {
            cout << "Додавання замовлення №" << ord.id 
            << " скасувати неможливо: його вже передано майстру\n";
        }
    } else if(type == ActionType::REMOVE) {
        addOrder(ord, list);
        enqueue(qHead, &list.tail->data);

        cout << "Скасовано видалення замовлення №" << ord.id 
        << ": його повернуто в кінець журналу і в чергу\n";
    }
}
// Рекурсивний підрахунок загальної виручки за всіма завершеними ремонтами
Money revenue(const OrderNode *p) {
    if (p == nullptr) return {0, 0};

    Money rest = revenue(p->next);

    if (p->data.status == Status::DONE) {
        return p->data.price + rest; 
    }
    return rest;
}
// Сортування масиву вказівників на замовлення за спаданням ціни
void sortOrders(Order **arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            bool needSwap = false;

            if (arr[j]->price < arr[j + 1]->price) {
                needSwap = true;
            } else if (arr[j + 1]->price < arr[j]->price) {
                needSwap = false;
            } else {
                if (arr[j]->id > arr[j + 1]->id) {
                    needSwap = true;
                }
            }

            if (needSwap) {
                Order *tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
        }
    }
}
// Пункт 7: Формування фінансового та аналітичного звіту
void choice_7(const OrderList &list, const Master *curMaster) {
    if (list.size == 0) {
        cout << "Журнал порожній\n";
        printMasters(curMaster);
        return;
    }

    Order **arr = new Order*[list.size];
    OrderNode *cur = list.head;
    for (int i = 0; cur != nullptr; i++) {
        arr[i] = &cur->data;
        cur = cur->next;
    }
    sortOrders(arr, list.size);

    cout << "Замовлення за вартістю:\n";
    for (int i = 0; i < list.size; i++) {
        char priceBuf[20];
        sprintf(priceBuf, "%d.%02d", arr[i]->price.hrn, arr[i]->price.kop);

        const char *st = "";
        if (arr[i]->status == Status::WAITING) st = "WAITING";
        else if (arr[i]->status == Status::REPAIR) st = "REPAIR";
        else st = "DONE";

        cout << "  №" << arr[i]->id << "  "
        << right << setw(9) << priceBuf << " грн  " << st << "\n";
    }

    Money answ = arr[0]->price - arr[list.size - 1]->price;
    delete[] arr;
    cout << "Різниця між найдорожчим і найдешевшим: " << answ << " грн\n";
    cout << "Виручка за завершеними ремонтами: " << revenue(list.head) << " грн\n";
    printMasters(curMaster);
}
// Пункт 8: Розворот порядку записів у журналі
void choice_8(OrderList &list) {
    if (list.head == nullptr) {
        cout << "Журнал порожній\n";
        return;
    }

    reverseJournal(list);

    cout << "Журнал розвернуто: тепер першим іде замовлення №"
    << list.head->data.id << ", останнім №" << list.tail->data.id << ".\n";
}

int main () {
    OrderList list;
    QNode *qHead = nullptr;
    Master *curMaster = nullptr;
    Action *actionTop = nullptr;
    int nextId = 101;

    if (!initMasters(curMaster)) return 0;
    int choice = -1;
    while(choice != 0) {

        cout << "================Меню================\n";
        cout << "1\tДодати замовлення\n";
        cout << "2\tЖурнал замовлень\n";
        cout << "3\tВидати замовлення майстру\n";
        cout << "4\tЗавершити ремонт\n";
        cout << "5\tВидалити замовлення\n";
        cout << "6\tСкасувати останню дію\n";
        cout << "7\tЗвіт\n";
        cout << "8\tРозвернути журнал\n";
        cout << "0\tВийти\n";

        cout << "Виберіть пункт: ";
        char buf[256];
        readLine(buf, 256);

        if (cin.eof()) break;

        if (!isCorrect(buf, choice)) {
            cout << "Помилка: введіть номер пункту меню\n";
            continue;
        }

        switch (choice) {
            case 1:
                choice_1(list, qHead, actionTop, nextId);
                break;
            case 2:
                printJournal(list, QueueSize(qHead));
                break;
            case 3:
                choice_3(qHead, curMaster);
                break;
            case 4:
                choice_4(list, curMaster);
                break;
            case 5:
                choice_5(list, qHead, actionTop);
                break;
            case 6:
                choice_6(list, qHead, actionTop);
                break;
            case 7:
                choice_7(list, curMaster);
                break;
            case 8:
                choice_8(list);
                break;
            case 0:
                break;
            default:
                cout << "Помилка: пункту " << choice << " немає в меню\n";
                break;
        }
    }

    clearJournal(list);
    clearQueue(qHead);
    clearActions(actionTop);
    clearMasters(curMaster);

    return 0;
}