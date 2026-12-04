/*
Задача: Сервісний центр(черга ремонтів)
Автор: Третяк Вероніка
Група: ШІ-13
*/
#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

struct Money {
    int hrn;
    int kop;
};

enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionType { ADD, REMOVE };

struct Client {
    char name[16];
    char phone[11];
};

struct Date {
    int day, month, year;
};

// Залежно від типу пристрою зберігається лише одне з трьох полів
union DeviceInfo {
    int imei;
    char serial[12];
    int inches;
};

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
    char master[24];
};

// Вузол двозв'язного списку: журнал усіх замовлень
struct OrderNode {
    Order data;
    OrderNode *prev, *next;
};

struct OrderList {
    OrderNode *head, *tail;
    int size;
};

// Вузол черги на ремонт: зберігає вказівник на замовлення з журналу
struct QNode {
    Order *order;
    QNode *next;
};

// Вузол кільцевого списку майстрів
struct Master {
    char name[24];
    int completed;
    Money revenue;
    Master *next;
};

// Вузол стека дій для скасування
struct Action {
    ActionType type;
    Order order;
    Action *next;
};

// Вузол стека чисел для обчислення оберненого польського запису
struct NumNode {
    int cents;
    NumNode *next;
};


Money normalizeMoney(int cents);                    // копійки -> {гривні, копійки}
int centsOf(const Money &m);                        // {гривні, копійки} -> копійки
Money operator+(const Money &a, const Money &b);    // сума двох сум
Money operator-(const Money &a, const Money &b);    // різниця двох сум
Money operator*(const Money &a, int n);            // сума, помножена на ціле число
bool operator<(const Money &a, const Money &b);     // порівняння сум
ostream &operator<<(ostream &os, const Money &m);   // вивід у форматі 12.05
const char *statusName(Status s);                   // статус словом
const char *typeName(DeviceType t);                 // тип пристрою словом
ostream &operator<<(ostream &os, const Order &o);   // один рядок таблиці журналу
void initList(OrderList &l);                        // створює порожній список
OrderNode *appendOrder(OrderList &l, const Order &o);// додає замовлення в кінець
OrderNode *findById(const OrderList &l, int id);     // шукає вузол за номером замовлення
void unlinkOrderNode(OrderList &l, OrderNode *p);    // вилучає вузол зі списку і звільняє його
void reverseList(OrderList &l);                      // розвертає список на місці
void freeList(OrderList &list);                      // знищує весь список
void enqueue(QNode *&head, Order *o);                // вставляє за пріоритетом (рівні: за порядком надходження)
bool removeFromQueue(QNode *&head, Order *o);        // вилучає конкретне замовлення з черги
Order *dequeue(QNode *&head);                        // забирає замовлення з голови черги
int queueSize(QNode *p);                             // кількість елементів у черзі
void freeQueue(QNode *&p);                          // знищує чергу (замовлення лишаються в журналі)
void pushAction(Action *&top, ActionType type, const Order &o);     // кладе дію на стек
Action *popAction(Action *&top);                                    // знімає дію зі стека
void freeActions(Action *&top);                                     // знищує стек
void pushNum(NumNode *&top, int cents);                     // кладе число на стек
bool popNum(NumNode *&top, int &v);                         // знімає число; false, якщо стек порожній
void freeNums(NumNode *&top);                               // знищує стек
bool parseNumber(const char *s, int &cents);                // "12.5" -> 1250 копійок; false, якщо не число
bool evalRPN(const char *expr, Money &res, char *error, int errorSize); // обчислює вираз, при помилці пише причину в error
bool readLine(const char *prompt, char *buf, int size);     // зчитує рядок; false, якщо ввід закінчився
bool parseInt(const char *s, int &v);                       // рядок -> ціле; false, якщо не ціле
bool lettersOnly(const char *s, int minLen, int maxLen);    // лише латинські літери, довжина в межах
bool validDate(const char *s, Date &d);                     // перевіряє ДД.ММ.РРРР і заповнює Date
bool validPhone(const char *s);                             // 10 цифр, починається з 0
bool readOrder(Order &o);                                   // діалог введення нового замовлення
bool readOrderId(int &id);                                  // зчитує номер замовлення
Master *createMasters(int n, const char *line);            // будує кільце з імен; nullptr або (Master*)1 при помилці
void freeMasters(Master *head);                             // знищує кільце
void addOrder(OrderList &list, QNode *&queue, Action *&history, int &nextId);   // 1. додати замовлення
void showJournal(const OrderList &list, QNode *queue);                           // 2. вивести журнал
void giveOrder(QNode *&queue, Master *&nextMaster);                              // 3. передати майстру
void finishRepair(OrderList &list, Master *masters);                             // 4. завершити ремонт
void deleteOrder(OrderList &list, QNode *&queue, Action *&history);              // 5. видалити замовлення
void undo(OrderList &list, QNode *&queue, Action *&history);                     // 6. скасувати останню дію
Money revenue(const OrderNode *p);                                               // рекурсивно: виручка за завершеними
void report(const OrderList &list, Master *nextMaster);                          // 7. звіт
void reverseJournal(OrderList &list);                                            // 8. розвернути журнал

int main() {
    char line[1024];
    int n;

    if (!readLine("Кількість майстрів (від 1 до 5): ", line, sizeof(line))
        || !parseInt(line, n) || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути від 1 до 5.\n";
        return 0;
    }
    if (!readLine("Імена майстрів через пробіл: ", line, sizeof(line)))
        return 0;

    Master *masters = createMasters(n, line);
    if (masters == reinterpret_cast<Master *>(1))
        return 0;
    if (!masters) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів.\n";
        return 0;
    }

    Master *nextMaster = masters;
    OrderList list;
    initList(list);
    QNode *queue = nullptr;
    Action *history = nullptr;
    int nextId = 101;

    bool running = true;
    while (running) {
        cout << "\n1. Додати замовлення"
                "\n2. Журнал замовлень"
                "\n3. Видати замовлення майстру"
                "\n4. Завершити ремонт"
                "\n5. Видалити замовлення"
                "\n6. Скасувати останню дію"
                "\n7. Звіт"
                "\n8. Розвернути журнал"
                "\n0. Вийти\n";
        if (!readLine("Ваш вибір: ", line, sizeof(line)))
            break;

        int choice;
        if (!parseInt(line, choice)) {
            cout << "Помилка: введіть номер пункту меню.\n";
            continue;
        }

        switch (choice) {
            case 1: addOrder(list, queue, history, nextId); 
            break;
            case 2: showJournal(list, queue); 
            break;
            case 3: giveOrder(queue, nextMaster); 
            break;
            case 4: finishRepair(list, masters); 
            break;
            case 5: deleteOrder(list, queue, history); 
            break;
            case 6: undo(list, queue, history); 
            break;
            case 7: report(list, nextMaster); 
            break;
            case 8: reverseJournal(list); 
            break;
            case 0: running = false; 
            break;
            default: cout << "Помилка: пункту " << choice << " немає в меню.\n"; break;
        }
    }

    freeQueue(queue);
    freeList(list);
    freeActions(history);
    freeMasters(masters);
    return 0;
}

Money normalizeMoney(int cents) {
    Money m;
    m.hrn = cents / 100;
    m.kop = cents % 100;
    return m;
}

int centsOf(const Money &m) {
    return m.hrn * 100 + m.kop;
}

Money operator+(const Money &a, const Money &b) {
    return normalizeMoney(centsOf(a) + centsOf(b));
}

Money operator-(const Money &a, const Money &b) {
    return normalizeMoney(centsOf(a) - centsOf(b));
}

Money operator*(const Money &a, int n) {
    return normalizeMoney(centsOf(a) * n);
}

bool operator<(const Money &a, const Money &b) {
    return centsOf(a) < centsOf(b);
}

ostream &operator<<(ostream &os, const Money &m) {
    os << m.hrn << '.' << setw(2) << setfill('0') << m.kop << setfill(' ');
    return os;
}

const char *statusName(Status s) {
    if (s == Status::WAITING)
        return "WAITING";
    if (s == Status::REPAIR)
        return "REPAIR";
    return "DONE";
}

const char *typeName(DeviceType t) {
    if (t == DeviceType::PHONE)
        return "PHONE";
    if (t == DeviceType::LAPTOP)
        return "LAPTOP";
    return "TV";
}

ostream &operator<<(ostream &os, const Order &o) {
    char details[32];
    if (o.type == DeviceType::PHONE)
        snprintf(details, sizeof(details), "IMEI %06d", o.info.imei);
    else if (o.type == DeviceType::LAPTOP)
        snprintf(details, sizeof(details), "SN %s", o.info.serial);
    else
        snprintf(details, sizeof(details), "%d inch", o.info.inches);

    char price[24], date[16];
    snprintf(price, sizeof(price), "%d.%02d", o.price.hrn, o.price.kop);
    snprintf(date, sizeof(date), "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);

    os << "| " << setw(3) << o.id
       << " | " << left << setw(15) << o.client.name
       << " | " << setw(10) << o.client.phone
       << " | " << setw(10) << date
       << " | " << setw(6) << typeName(o.type)
       << " | " << setw(14) << details
       << " | " << right << setw(2) << o.priority
       << " | " << setw(7) << statusName(o.status)
       << " | " << setw(9) << price << " |";
    return os;
}

void initList(OrderList &l) {
    l.head = l.tail = nullptr;
    l.size = 0;
}

OrderNode *appendOrder(OrderList &l, const Order &o) {
    OrderNode *p = new OrderNode;
    p->data = o;
    p->next = nullptr;
    p->prev = l.tail;
    if (l.tail)
        l.tail->next = p;
    else
        l.head = p;
    l.tail = p;
    ++l.size;
    return p;
}

OrderNode *findById(const OrderList &l, int id) {
    OrderNode *p = l.head;
    while (p) {
        if (p->data.id == id)
            return p;
        p = p->next;
    }
    return nullptr;
}

void unlinkOrderNode(OrderList &l, OrderNode *p) {
    if (!p)
        return;
    if (p->prev)
        p->prev->next = p->next;
    else
        l.head = p->next;
    if (p->next)
        p->next->prev = p->prev;
    else
        l.tail = p->prev;
    delete p;
    --l.size;
}

void reverseList(OrderList &l) {
    OrderNode *p = l.head;
    while (p) {
        OrderNode *tmp = p->next;
        p->next = p->prev;
        p->prev = tmp;
        p = tmp;
    }
    OrderNode *tmp = l.head;
    l.head = l.tail;
    l.tail = tmp;
}

void freeList(OrderList &list) {
    while (list.head)
        unlinkOrderNode(list, list.head);
}

void enqueue(QNode *&head, Order *o) {
    QNode *n = new QNode;
    n->order = o;
    n->next = nullptr;
    if (!head || o->priority > head->order->priority) {
        n->next = head;
        head = n;
        return;
    }
    QNode *p = head;
    while (p->next && p->next->order->priority >= o->priority)
        p = p->next;
    n->next = p->next;
    p->next = n;
}

bool removeFromQueue(QNode *&head, Order *o) {
    QNode *p = head, *prev = nullptr;
    while (p) {
        if (p->order == o) {
            if (prev)
                prev->next = p->next;
            else
                head = p->next;
            delete p;
            return true;
        }
        prev = p;
        p = p->next;
    }
    return false;
}

Order *dequeue(QNode *&head) {
    if (!head)
        return nullptr;
    QNode *p = head;
    Order *o = p->order;
    head = p->next;
    delete p;
    return o;
}

int queueSize(QNode *p) {
    int n = 0;
    while (p) {
        ++n;
        p = p->next;
    }
    return n;
}

void freeQueue(QNode *&p) {
    while (p) {
        QNode *t = p;
        p = p->next;
        delete t;
    }
}
void pushAction(Action *&top, ActionType type, const Order &o) {
    Action *a = new Action;
    a->type = type;
    a->order = o;
    a->next = top;
    top = a;
}
Action *popAction(Action *&top) {
    if (!top)
        return nullptr;
    Action *a = top;
    top = top->next;
    return a;
}
void freeActions(Action *&top) {
    while (top) {
        Action *a = popAction(top);
        delete a;
    }
}
void pushNum(NumNode *&top, int cents) {
    NumNode *n = new NumNode;
    n->cents = cents;
    n->next = top;
    top = n;
}
bool popNum(NumNode *&top, int &v) {
    if (!top)
        return false;
    NumNode *n = top;
    v = n->cents;
    top = n->next;
    delete n;
    return true;
}
void freeNums(NumNode *&top) {
    int x;
    while (popNum(top, x)) {
    }
}
bool parseNumber(const char *s, int &cents) {
    if (!s || !*s)
        return false;

    int i = 0, whole = 0, frac = 0, digits = 0, fd = 0;
    while (s[i] && isdigit((unsigned char)s[i])) {
        if (++digits > 6)
            return false;
        whole = whole * 10 + s[i++] - '0';
    }
    if (digits == 0)
        return false;

    if (s[i] == '.') {
        ++i;
        while (s[i] && isdigit((unsigned char)s[i])) {
            if (++fd > 2)
                return false;
            frac = frac * 10 + s[i++] - '0';
        }
        if (fd == 0)
            return false;
    }
    if (s[i] != '\0')
        return false;

    if (fd == 1)
        frac *= 10;
    cents = whole * 100 + frac;
    return true;
}
bool evalRPN(const char *expr, Money &res, char *error, int errorSize) {
    NumNode *top = nullptr;
    int i = 0, tokens = 0;

    while (expr[i]) {
        while (expr[i] && isspace((unsigned char)expr[i]))
            ++i;
        if (!expr[i])
            break;

        char token[64];
        int k = 0;
        while (expr[i] && !isspace((unsigned char)expr[i])) {
            if (k >= 62) {
                snprintf(error, errorSize, "занадто довгий токен");
                freeNums(top);
                return false;
            }
            token[k++] = expr[i++];
        }
        token[k] = '\0';
        ++tokens;

        if (strcmp(token, "+") == 0 || strcmp(token, "-") == 0 || strcmp(token, "*") == 0) {
            int b, a;
            if (!popNum(top, b) || !popNum(top, a)) {
                snprintf(error, errorSize, "для операції «%s» бракує чисел", token);
                freeNums(top);
                return false;
            }

            int value = 0;
            if (token[0] == '+') {
                value = a + b;
            } else if (token[0] == '-') {
                value = a - b;
                if (value < 0) {
                    snprintf(error, errorSize, "проміжний результат від'ємний");
                    freeNums(top);
                    return false;
                }
            } else {
                if (b % 100 != 0 || b / 100 < 1 || b / 100 > 100) {
                    snprintf(error, errorSize, "множник має бути цілим числом від 1 до 100");
                    freeNums(top);
                    return false;
                }
                value = a * (b / 100);
            }

            if (value > 10000000) {
                snprintf(error, errorSize, "сума перевищує 100000.00 грн.");
                freeNums(top);
                return false;
            }
            pushNum(top, value);
        } else {
            int value;
            if (!parseNumber(token, value)) {
                snprintf(error, errorSize, "«%s» не є числом або операцією", token);
                freeNums(top);
                return false;
            }
            if (value > 10000000) {
                snprintf(error, errorSize, "сума перевищує 100000.00 грн.");
                freeNums(top);
                return false;
            }
            pushNum(top, value);
        }
    }

    if (tokens == 0) {
        snprintf(error, errorSize, "порожній вираз");
        freeNums(top);
        return false;
    }
    if (!top) {
        snprintf(error, errorSize, "порожній вираз");
        return false;
    }

    int value = top->cents;
    if (top->next) {
        int count = 0;
        for (NumNode *p = top; p; p = p->next)
            ++count;
        snprintf(error, errorSize, "у стеку залишилось чисел: %d, а має бути одне", count);
        freeNums(top);
        return false;
    }
    freeNums(top);

    if (value == 0) {
        snprintf(error, errorSize, "кінцева вартість має бути більшою за 0.00 грн.");
        return false;
    }
    res = normalizeMoney(value);
    return true;
}
bool readLine(const char *prompt, char *buf, int size) {
    if (prompt)
        cout << prompt;
    if (!cin.getline(buf, size)) {
        if (cin.eof())
            return false;
        cin.clear();
        int ch;
        while ((ch = cin.get()) != '\n' && ch != EOF) {
        }
        buf[0] = '\0';
        return true;
    }
    return true;
}
bool parseInt(const char *s, int &v) {
    if (!s || !*s)
        return false;

    int i = 0, sign = 1;
    if (s[i] == '-') {
        sign = -1;
        ++i;
    }
    if (!s[i])
        return false;

    long long value = 0;
    for (; s[i]; ++i) {
        if (!isdigit((unsigned char)s[i]))
            return false;
        value = value * 10 + s[i] - '0';
        if (value > 2147483647LL)
            return false;
    }
    v = (int)(value * sign);
    return true;
}
bool lettersOnly(const char *s, int minLen, int maxLen) {
    int n = (int)strlen(s);
    if (n < minLen || n > maxLen)
        return false;
    for (int i = 0; s[i]; ++i) {
        if (!((s[i] >= 'A' && s[i] <= 'Z') || (s[i] >= 'a' && s[i] <= 'z')))
            return false;
    }
    return true;
}
bool validDate(const char *s, Date &d) {
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.')
        return false;
    for (int i = 0; i < 10; ++i) {
        if (i != 2 && i != 5 && !isdigit((unsigned char)s[i]))
            return false;
    }

    d.day = (s[0] - '0') * 10 + s[1] - '0';
    d.month = (s[3] - '0') * 10 + s[4] - '0';
    d.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + s[9] - '0';
    if (d.year < 2000 || d.year > 2099 || d.month < 1 || d.month > 12)
        return false;

    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (d.year % 4 == 0)
        days[1] = 29;
    return d.day >= 1 && d.day <= days[d.month - 1];
}
bool validPhone(const char *s) {
    if (strlen(s) != 10 || s[0] != '0')
        return false;
    for (int i = 0; s[i]; ++i) {
        if (!isdigit((unsigned char)s[i]))
            return false;
    }
    return true;
}
bool readOrder(Order &o) {
    char line[1024];
    int value;

    if (!readLine("Ім'я клієнта: ", line, sizeof(line)))
        return false;
    if (!lettersOnly(line, 1, 15)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return false;
    }
    strcpy(o.client.name, line);

    if (!readLine("Телефон (10 цифр): ", line, sizeof(line)))
        return false;
    if (!validPhone(line)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return false;
    }
    strcpy(o.client.phone, line);

    if (!readLine("Дата прийому (ДД.ММ.РРРР): ", line, sizeof(line)))
        return false;
    if (!validDate(line, o.date)) {
        cout << "Помилка: некоректна дата.\n";
        return false;
    }

    if (!readLine("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ", line, sizeof(line))
        || !parseInt(line, value)) {
        cout << "Помилка: некоректний тип пристрою.\n";
        return false;
    }
    if (value < 1 || value > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";
        return false;
    }
    o.type = (DeviceType)value;

    if (o.type == DeviceType::PHONE) {
        if (!readLine("Останні 6 цифр IMEI: ", line, sizeof(line)))
            return false;
        if (strlen(line) != 6) {
            cout << "Помилка: потрібно рівно 6 цифр.\n";
            return false;
        }
        for (int i = 0; i < 6; ++i) {
            if (!isdigit((unsigned char)line[i])) {
                cout << "Помилка: потрібно рівно 6 цифр.\n";
                return false;
            }
        }
        o.info.imei = 0;
        for (int i = 0; i < 6; ++i)
            o.info.imei = o.info.imei * 10 + line[i] - '0';
    } else if (o.type == DeviceType::LAPTOP) {
        if (!readLine("Серійний номер: ", line, sizeof(line)))
            return false;
        int len = (int)strlen(line);
        bool ok = len >= 1 && len <= 11;
        for (int i = 0; i < len; ++i) {
            if (!((line[i] >= 'A' && line[i] <= 'Z') || isdigit((unsigned char)line[i])))
                ok = false;
        }
        if (!ok) {
            cout << "Помилка: серійний номер має містити 1–11 великих латинських літер і цифр.\n";
            return false;
        }
        strcpy(o.info.serial, line);
    } else {
        if (!readLine("Діагональ (дюйми): ", line, sizeof(line))
            || !parseInt(line, value) || value < 19 || value > 100) {
            cout << "Помилка: діагональ має бути від 19 до 100.\n";
            return false;
        }
        o.info.inches = value;
    }

    if (!readLine("Опис несправності: ", line, sizeof(line)))
        return false;
    if (strlen(line) < 1 || strlen(line) > 80) {
        cout << "Помилка: опис має містити від 1 до 80 байтів.\n";
        return false;
    }
    strcpy(o.problem, line);

    if (!readLine("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ", line, sizeof(line))
        || !parseInt(line, o.priority) || o.priority < 1 || o.priority > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return false;
    }

    if (!readLine("Вартість (обернений польський запис): ", line, sizeof(line)))
        return false;
    char error[160];
    if (!evalRPN(line, o.price, error, sizeof(error))) {
        cout << "Помилка у виразі: " << error << ".\n";
        return false;
    }

    o.status = Status::WAITING;
    o.master[0] = '\0';
    return true;
}
bool readOrderId(int &id) {
    char line[128];
    if (!readLine("Номер замовлення: ", line, sizeof(line)))
        return false;
    if (!parseInt(line, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return false;
    }
    return true;
}
Master *createMasters(int n, const char *line) {
    char names[5][24];
    int count = 0, i = 0;

    while (line[i]) {
        while (line[i] == ' ' || line[i] == '\t')
            ++i;
        if (!line[i])
            break;
        if (count >= 5)
            return nullptr;

        int k = 0;
        while (line[i] && line[i] != ' ' && line[i] != '\t') {
            if (k >= 23)
                return nullptr;
            names[count][k++] = line[i++];
        }
        names[count][k] = '\0';

        if (count >= 5 || !lettersOnly(names[count], 1, 23))
            return nullptr;
        for (int j = 0; j < count; ++j) {
            if (strcmp(names[j], names[count]) == 0) {
                cout << "Помилка: імена майстрів не повинні повторюватися.\n";
                return reinterpret_cast<Master *>(1);
            }
        }
        ++count;
    }
    if (count != n)
        return nullptr;

    Master *head = nullptr, *tail = nullptr;
    for (int j = 0; j < n; ++j) {
        Master *m = new Master;
        strcpy(m->name, names[j]);
        m->completed = 0;
        m->revenue = normalizeMoney(0);
        m->next = nullptr;
        if (!head)
            head = m;
        else
            tail->next = m;
        tail = m;
    }
    tail->next = head;
    return head;
}
void freeMasters(Master *head) {
    if (!head)
        return;
    Master *p = head->next;
    while (p != head) {
        Master *t = p;
        p = p->next;
        delete t;
    }
    delete head;
}
void addOrder(OrderList &list, QNode *&queue, Action *&history, int &nextId) {
    Order o = {};
    if (!readOrder(o))
        return;
    if (o.client.name[0] == '\0')
        return;

    o.id = nextId++;
    appendOrder(list, o);
    OrderNode *node = list.tail;
    enqueue(queue, &node->data);
    pushAction(history, ActionType::ADD, o);

    cout << "Замовлення №" << o.id << " додано: вартість " << o.price
         << " грн, у черзі на ремонт: " << queueSize(queue) << ".\n";
}
void showJournal(const OrderList &list, QNode *queue) {
    if (!list.head) {
        cout << "Журнал порожній.\n";
        return;
    }

    const char *border =
        "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    cout << border;
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  | Вартість  |\n";
    cout << border;
    for (OrderNode *p = list.head; p; p = p->next)
        cout << p->data << '\n';
    cout << border;
    cout << "Усього замовлень: " << list.size << ", у черзі на ремонт: " << queueSize(queue) << '\n';
}
void giveOrder(QNode *&queue, Master *&nextMaster) {
    Order *o = dequeue(queue);
    if (!o) {
        cout << "Черга на ремонт порожня.\n";
        return;
    }

    Master *m = nextMaster;
    strcpy(o->master, m->name);
    o->status = Status::REPAIR;
    nextMaster = nextMaster->next;

    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority
         << ") передано майстру " << m->name << ".\n";
    cout << "Несправність: " << o->problem << '\n';
    cout << "У черзі залишилось: " << queueSize(queue) << '\n';
}
void finishRepair(OrderList &list, Master *masters) {
    int id;
    if (!readOrderId(id))
        return;

    OrderNode *node = findById(list, id);
    if (!node) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    if (node->data.status == Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру.\n";
        return;
    }
    if (node->data.status == Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено.\n";
        return;
    }

    Master *m = masters;
    do {
        if (strcmp(m->name, node->data.master) == 0)
            break;
        m = m->next;
    } while (m != masters);

    node->data.status = Status::DONE;
    if (m) {
        ++m->completed;
        m->revenue = m->revenue + node->data.price;
    }

    cout << "Ремонт замовлення №" << id << " завершено. Майстер " << node->data.master
         << ": виконано " << (m ? m->completed : 0)
         << ", виручка " << (m ? m->revenue : normalizeMoney(0)) << " грн.\n";
}
void deleteOrder(OrderList &list, QNode *&queue, Action *&history) {
    int id;
    if (!readOrderId(id))
        return;

    OrderNode *p = findById(list, id);
    if (!p) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    if (p->data.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return;
    }

    Order copy = p->data;
    removeFromQueue(queue, &p->data);
    unlinkOrderNode(list, p);
    pushAction(history, ActionType::REMOVE, copy);

    cout << "Замовлення №" << id << " видалено. У журналі: " << list.size
         << ", у черзі: " << queueSize(queue) << ".\n";
}
void undo(OrderList &list, QNode *&queue, Action *&history) {
    Action *a = popAction(history);
    if (!a) {
        cout << "Немає дій для скасування.\n";
        return;
    }

    if (a->type == ActionType::ADD) {
        OrderNode *p = findById(list, a->order.id);
        if (p && p->data.status == Status::WAITING) {
            removeFromQueue(queue, &p->data);
            unlinkOrderNode(list, p);
            cout << "Скасовано додавання замовлення №" << a->order.id << ".\n";
        } else {
            cout << "Додавання замовлення №" << a->order.id
                 << " скасувати неможливо: його вже передано майстру.\n";
        }
    } else {
        appendOrder(list, a->order);
        enqueue(queue, &list.tail->data);
        cout << "Скасовано видалення замовлення №" << a->order.id
             << ": його повернуто в кінець журналу і в чергу.\n";
    }
    delete a;
}
Money revenue(const OrderNode *p) {
    if (!p)
        return normalizeMoney(0);
    Money rest = revenue(p->next);
    if (p->data.status == Status::DONE)
        return p->data.price + rest;
    return rest;
}
void report(const OrderList &list, Master *nextMaster) {
    if (!list.head) {
        cout << "Журнал порожній.\n";
    } else {
        Order **arr = new Order *[list.size];
        int i = 0;
        for (OrderNode *p = list.head; p; p = p->next)
            arr[i++] = &p->data;

        for (int a = 0; a < list.size - 1; ++a) {
            for (int b = 0; b < list.size - a - 1; ++b) {
                bool swap = arr[b]->price < arr[b + 1]->price;
                if (!(arr[b + 1]->price < arr[b]->price) && !(arr[b]->price < arr[b + 1]->price)
                    && arr[b]->id > arr[b + 1]->id)
                    swap = true;
                if (swap) {
                    Order *t = arr[b];
                    arr[b] = arr[b + 1];
                    arr[b + 1] = t;
                }
            }
        }

        cout << "Замовлення за вартістю:\n";
        for (int j = 0; j < list.size; ++j) {
            cout << "  №" << setw(3) << arr[j]->id << "  " << setw(9) << arr[j]->price
                 << " грн " << statusName(arr[j]->status) << '\n';
        }
        Money diff = arr[0]->price - arr[list.size - 1]->price;
        cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн\n";
        delete[] arr;
    }

    cout << "Виручка за завершеними ремонтами: " << revenue(list.head) << " грн\n";
    cout << "Майстри, починаючи з наступного в черзі:\n";
    if (nextMaster) {
        Master *p = nextMaster;
        do {
            cout << "  " << left << setw(12) << p->name << " виконано: " << p->completed
                 << ", виручка: " << p->revenue << " грн\n";
            p = p->next;
        } while (p != nextMaster);
    }
}
void reverseJournal(OrderList &list) {
    if (!list.head) {
        cout << "Журнал порожній.\n";
        return;
    }
    reverseList(list);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head->data.id
         << ", останнім №" << list.tail->data.id << ".\n";
}