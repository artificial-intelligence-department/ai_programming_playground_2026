// Сервісний центр: черга ремонтів
#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

const int MAX_KOP = 10000000;   // 100000.00 грн у копійках
const int START_ID = 101;
const int BUF_LEN = 256;

enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionKind { ADD, REMOVE };

struct Money { int hrn; int kop; };
struct Date { int day; int month; int year; };
struct Client { char name[16]; char phone[11]; };

// Поле, яке зараз заповнене, визначається полем Order::type
union DeviceInfo { int imei; char serial[12]; int inches; };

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

// Вузли динамічних структур даних
struct OrderNode { Order data; OrderNode *prev; OrderNode *next; };
struct OrderList { OrderNode *head = nullptr; OrderNode *tail = nullptr; int size = 0; };
struct QNode { Order *order; QNode *next; };
struct Master { char name[24]; int done; Money revenue; Master *next; };
struct Action { ActionKind kind; Order order; Action *next; };

// Допоміжні функції переведення Money в копійки і назад
int moneyToKop(const Money &m) { return m.hrn * 100 + m.kop; }
Money kopToMoney(int k) { return {k / 100, k % 100}; }

// Оператори для Money
Money operator+(const Money &a, const Money &b) {
    return kopToMoney(moneyToKop(a) + moneyToKop(b));
}
Money operator-(const Money &a, const Money &b) {
    return kopToMoney(moneyToKop(a) - moneyToKop(b));
}
Money operator*(const Money &a, int k) {
    return kopToMoney(moneyToKop(a) * k);
}
bool operator<(const Money &a, const Money &b) {
    return moneyToKop(a) < moneyToKop(b);
}

ostream &operator<<(ostream &os, const Money &m) {
    os << m.hrn << '.' << right << setfill('0') << setw(2) << m.kop << setfill(' ');
    return os;
}

// Стек чисел для обчислення вартості в RPN
struct CalcNode { Money val; CalcNode *next; };

void calcPush(CalcNode *&top, const Money &v) {
    top = new CalcNode{v, top};
}

Money calcPop(CalcNode *&top) {
    CalcNode *tmp = top;
    Money v = tmp->val;
    top = tmp->next;
    delete tmp;
    return v;
}

void calcClear(CalcNode *&top) {
    while (top != nullptr) calcPop(top);
}

// Парсинг одного числа вартості: до 6 цифр і необов'язково '.' + 1..2 цифри
bool readMoneyToken(const char *s, Money &out) {
    int i = 0;
    int hrn = 0;
    int intDigits = 0;

    while (isdigit((unsigned char)s[i])) {
        intDigits++;
        if (intDigits > 6) return false;
        hrn = hrn * 10 + (s[i] - '0');
        i++;
    }
    if (intDigits == 0) return false;

    int kop = 0;
    if (s[i] == '.') {
        i++;
        int kopDigits = 0;
        while (isdigit((unsigned char)s[i])) {
            kopDigits++;
            if (kopDigits > 2) return false;
            kop = kop * 10 + (s[i] - '0');
            i++;
        }
        if (kopDigits == 0) return false;
        if (kopDigits == 1) kop *= 10;   // напр. 99.9 -> 90 коп.
    }

    if (s[i] != '\0') return false;
    out = {hrn, kop};
    return true;
}

// Обчислення виразу в оберненому польському записі (обов'язкова сигнатура з умови)
bool evalRPN(const char *expr, Money &res) {
    CalcNode *top = nullptr;
    int sz = 0;
    int idx = 0;

    while (expr[idx] != '\0') {
        while (isspace((unsigned char)expr[idx])) idx++;
        if (expr[idx] == '\0') break;

        char tok[32];
        int len = 0;
        while (expr[idx] != '\0' && !isspace((unsigned char)expr[idx])) {
            if (len < 31) tok[len++] = expr[idx];
            idx++;
        }
        tok[len] = '\0';

        if (len == 1 && (tok[0] == '+' || tok[0] == '-' || tok[0] == '*')) {
            if (sz < 2) {
                cout << "Помилка у виразі: для операції «" << tok[0] << "» бракує чисел.\n";
                calcClear(top);
                return false;
            }
            Money rightOp = calcPop(top);
            Money leftOp = calcPop(top);
            sz -= 2;

            Money val;
            if (tok[0] == '+') {
                val = leftOp + rightOp;
            } else if (tok[0] == '-') {
                val = leftOp - rightOp;
            } else {
                if (rightOp.kop != 0 || rightOp.hrn < 1 || rightOp.hrn > 100) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                    calcClear(top);
                    return false;
                }
                val = leftOp * rightOp.hrn;
            }

            if (val < Money{0, 0}) {
                cout << "Помилка у виразі: проміжний результат від'ємний.\n";
                calcClear(top);
                return false;
            }
            if (moneyToKop(val) > MAX_KOP) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                calcClear(top);
                return false;
            }
            calcPush(top, val);
            sz++;
        } else {
            Money num;
            if (!readMoneyToken(tok, num)) {
                cout << "Помилка у виразі: «" << tok << "» не є числом або операцією.\n";
                calcClear(top);
                return false;
            }
            if (moneyToKop(num) > MAX_KOP) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                calcClear(top);
                return false;
            }
            calcPush(top, num);
            sz++;
        }
    }

    if (sz == 0) {
        cout << "Помилка у виразі: порожній вираз.\n";
        calcClear(top);
        return false;
    }
    if (sz > 1) {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << sz << ", а має бути одне.\n";
        calcClear(top);
        return false;
    }

    res = calcPop(top);
    if (moneyToKop(res) == 0) {
        cout << "Помилка у виразі: вартість має бути більшою за 0.00 грн.\n";
        return false;
    }
    return true;
}

// Назви типів пристроїв і статусів для таблиці
const char *deviceToStr(DeviceType t) {
    switch (t) {
        case DeviceType::PHONE: return "PHONE";
        case DeviceType::LAPTOP: return "LAPTOP";
        default: return "TV";
    }
}

const char *statusToStr(Status s) {
    switch (s) {
        case Status::WAITING: return "WAITING";
        case Status::REPAIR: return "REPAIR";
        default: return "DONE";
    }
}

// Вивід одного замовлення рядком таблиці
ostream &operator<<(ostream &os, const Order &o) {
    char infoBuf[24], dateBuf[16], priceBuf[16];
    if (o.type == DeviceType::PHONE)
        snprintf(infoBuf, sizeof(infoBuf), "IMEI %06d", o.info.imei);
    else if (o.type == DeviceType::LAPTOP)
        snprintf(infoBuf, sizeof(infoBuf), "SN %s", o.info.serial);
    else
        snprintf(infoBuf, sizeof(infoBuf), "%d inch", o.info.inches);

    snprintf(dateBuf, sizeof(dateBuf), "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);
    snprintf(priceBuf, sizeof(priceBuf), "%d.%02d", o.price.hrn, o.price.kop);

    os << "| " << right << setw(3) << o.id
       << " | " << left << setw(15) << o.client.name
       << " | " << setw(10) << o.client.phone
       << " | " << dateBuf
       << " | " << setw(6) << deviceToStr(o.type)
       << " | " << setw(14) << infoBuf
       << " | " << right << setw(2) << o.priority
       << " | " << left << setw(7) << statusToStr(o.status)
       << " | " << right << setw(9) << priceBuf << " |";
    return os;
}

// Операції над журналом (двозв'язний список)
OrderNode *addToEnd(OrderList &list, const Order &o) {
    OrderNode *n = new OrderNode{o, list.tail, nullptr};
    if (list.tail != nullptr) list.tail->next = n;
    else list.head = n;
    list.tail = n;
    list.size++;
    return n;
}

// Пошук замовлення за номером (обов'язкова сигнатура з умови)
OrderNode *findById(const OrderList &list, int id) {
    OrderNode *cur = list.head;
    while (cur != nullptr) {
        if (cur->data.id == id) return cur;
        cur = cur->next;
    }
    return nullptr;
}

void deleteFromList(OrderList &list, OrderNode *node) {
    if (node->prev != nullptr) node->prev->next = node->next;
    else list.head = node->next;

    if (node->next != nullptr) node->next->prev = node->prev;
    else list.tail = node->prev;

    delete node;
    list.size--;
}

void flipList(OrderList &list) {
    OrderNode *cur = list.head;
    while (cur != nullptr) {
        OrderNode *nxt = cur->next;
        cur->next = cur->prev;
        cur->prev = nxt;
        cur = nxt;
    }
    OrderNode *oldHead = list.head;
    list.head = list.tail;
    list.tail = oldHead;
}

void destroyList(OrderList &list) {
    while (list.head != nullptr) deleteFromList(list, list.head);
}

// Операції над пріоритетною чергою (FIFO для рівних пріоритетів)
void pushQueue(QNode *&head, Order *o) {
    QNode *n = new QNode{o, nullptr};
    if (head == nullptr || head->order->priority < o->priority) {
        n->next = head;
        head = n;
        return;
    }
    QNode *cur = head;
    while (cur->next != nullptr && cur->next->order->priority >= o->priority)
        cur = cur->next;
    n->next = cur->next;
    cur->next = n;
}

Order *popQueue(QNode *&head) {
    QNode *tmp = head;
    Order *o = tmp->order;
    head = tmp->next;
    delete tmp;
    return o;
}

void eraseFromQueue(QNode *&head, const Order *o) {
    QNode *prev = nullptr;
    QNode *cur = head;
    while (cur != nullptr && cur->order != o) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr) return;
    if (prev == nullptr) head = cur->next;
    else prev->next = cur->next;
    delete cur;
}

int countQueue(const QNode *head) {
    int cnt = 0;
    for (const QNode *cur = head; cur != nullptr; cur = cur->next) cnt++;
    return cnt;
}

void destroyQueue(QNode *&head) {
    while (head != nullptr) popQueue(head);
}

// Операції над кільцевим списком майстрів
void insertMaster(Master *&tail, const char *name) {
    Master *m = new Master;
    strcpy(m->name, name);
    m->done = 0;
    m->revenue = {0, 0};
    if (tail == nullptr) {
        m->next = m;
    } else {
        m->next = tail->next;
        tail->next = m;
    }
    tail = m;
}

Master *searchMaster(Master *start, const char *name) {
    Master *cur = start;
    do {
        if (strcmp(cur->name, name) == 0) return cur;
        cur = cur->next;
    } while (cur != start);
    return nullptr;
}

void destroyMasters(Master *&start) {
    if (start == nullptr) return;
    Master *cur = start->next;
    while (cur != start) {
        Master *nxt = cur->next;
        delete cur;
        cur = nxt;
    }
    delete start;
    start = nullptr;
}

// Операції над стеком історії дій (Undo)
void stackPush(Action *&top, ActionKind kind, const Order &o) {
    top = new Action{kind, o, top};
}

void stackPop(Action *&top, ActionKind &kind, Order &o) {
    Action *tmp = top;
    kind = tmp->kind;
    o = tmp->order;
    top = tmp->next;
    delete tmp;
}

void destroyStack(Action *&top) {
    ActionKind k;
    Order o;
    while (top != nullptr) stackPop(top, k, o);
}

// Сортування для звіту та рекурсивний підрахунок виручки
bool isHigher(const Order *a, const Order *b) {
    if (b->price < a->price) return true;
    if (a->price < b->price) return false;
    return a->id < b->id;
}

void insertionSort(Order **arr, int n) {
    for (int i = 1; i < n; i++) {
        Order *key = arr[i];
        int j = i - 1;
        while (j >= 0 && isHigher(key, arr[j])) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Рекурсивна виручка за завершеними ремонтами (обов'язкова сигнатура з умови)
Money revenue(const OrderNode *p) {
    if (p == nullptr) return {0, 0};
    Money sum = revenue(p->next);
    if (p->data.status == Status::DONE) return sum + p->data.price;
    return sum;
}

// Зчитування рядків і валідація полів
bool getLine(char *buf) {
    cin.getline(buf, BUF_LEN);
    if (cin.fail()) {
        if (cin.eof()) return false;
        cin.clear();
        cin.ignore(100000, '\n');
    }
    return true;
}

bool checkDigits(const char *s) {
    for (int i = 0; s[i] != '\0'; i++)
        if (!isdigit((unsigned char)s[i])) return false;
    return true;
}

bool strToInt(const char *s, int &val) {
    int i = 0;
    bool minus = false;
    if (s[0] == '-') {
        minus = true;
        i = 1;
    }
    int len = strlen(s + i);
    if (len < 1 || len > 9 || !checkDigits(s + i)) return false;
    val = 0;
    for (; s[i] != '\0'; i++) val = val * 10 + (s[i] - '0');
    if (minus) val = -val;
    return true;
}

bool validName(const char *s, int maxLen) {
    int len = strlen(s);
    if (len < 1 || len > maxLen) return false;
    for (int i = 0; i < len; i++) {
        bool upper = (s[i] >= 'A' && s[i] <= 'Z');
        bool lower = (s[i] >= 'a' && s[i] <= 'z');
        if (!upper && !lower) return false;
    }
    return true;
}

bool validPhone(const char *s) {
    return strlen(s) == 10 && checkDigits(s) && s[0] == '0';
}

bool validSerial(const char *s) {
    int len = strlen(s);
    if (len < 1 || len > 11) return false;
    for (int i = 0; i < len; i++) {
        bool upper = (s[i] >= 'A' && s[i] <= 'Z');
        if (!upper && !isdigit((unsigned char)s[i])) return false;
    }
    return true;
}

bool readDate(const char *s, Date &d) {
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.') return false;
    for (int i = 0; i < 10; i++)
        if (i != 2 && i != 5 && !isdigit((unsigned char)s[i])) return false;
    d.day = (s[0] - '0') * 10 + (s[1] - '0');
    d.month = (s[3] - '0') * 10 + (s[4] - '0');
    d.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
    return true;
}

bool validDate(const Date &d) {
    const int mdays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (d.year < 2000 || d.year > 2099 || d.month < 1 || d.month > 12) return false;
    int limit = mdays[d.month - 1];
    bool leap = (d.year % 4 == 0 && (d.year % 100 != 0 || d.year % 400 == 0));
    if (d.month == 2 && leap) limit = 29;
    return d.day >= 1 && d.day <= limit;
}

// Зчитування майстрів на старті програми
bool initMasters(Master *&masters) {
    char line[BUF_LEN];
    int n;
    cout << "Кількість майстрів (від 1 до 5): ";
    if (!getLine(line)) return false;
    if (!strToInt(line, n) || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5.\n";
        return false;
    }

    cout << "Імена майстрів через пробіл: ";
    if (!getLine(line)) return false;

    char names[5][24];
    int cnt = 0;
    bool ok = true;
    int i = 0;
    while (line[i] != '\0') {
        while (line[i] == ' ') i++;
        if (line[i] == '\0') break;

        char word[BUF_LEN];
        int len = 0;
        while (line[i] != ' ' && line[i] != '\0') word[len++] = line[i++];
        word[len] = '\0';

        if (cnt < 5 && validName(word, 23)) strcpy(names[cnt], word);
        else ok = false;
        cnt++;
    }

    if (!ok || cnt != n) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів.\n";
        return false;
    }

    for (int a = 0; a < n; a++)
        for (int b = a + 1; b < n; b++)
            if (strcmp(names[a], names[b]) == 0) {
                cout << "Помилка: імена майстрів не повинні повторюватися.\n";
                return false;
            }

    Master *tail = nullptr;
    for (int k = 0; k < n; k++) insertMaster(tail, names[k]);
    masters = tail->next;
    return true;
}

// Допоміжний пошук замовлення за введеним номером (для Menu_4 і Menu_5)
bool pickOrder(const OrderList &list, OrderNode *&found) {
    char line[BUF_LEN];
    int id;
    found = nullptr;
    cout << "Номер замовлення: ";
    if (!getLine(line)) return false;
    if (!strToInt(line, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return true;
    }
    found = findById(list, id);
    if (found == nullptr) cout << "Замовлення №" << id << " не знайдено.\n";
    return true;
}

// Пункт 1: додати замовлення
bool Menu_1(OrderList &list, QNode *&queue, Action *&actions, int &nextId) {
    char line[BUF_LEN];
    Order o{};

    cout << "Ім'я клієнта: ";
    if (!getLine(line)) return false;
    if (!validName(line, 15)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return true;
    }
    strcpy(o.client.name, line);

    cout << "Телефон (10 цифр): ";
    if (!getLine(line)) return false;
    if (!validPhone(line)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return true;
    }
    strcpy(o.client.phone, line);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if (!getLine(line)) return false;
    if (!readDate(line, o.date)) {
        cout << "Помилка: дата має бути у форматі ДД.ММ.РРРР.\n";
        return true;
    }
    if (!validDate(o.date)) {
        cout << "Помилка: некоректна дата.\n";
        return true;
    }

    int t;
    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    if (!getLine(line)) return false;
    if (!strToInt(line, t) || t < 1 || t > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";
        return true;
    }
    o.type = static_cast<DeviceType>(t);

    if (o.type == DeviceType::PHONE) {
        cout << "Останні 6 цифр IMEI: ";
        if (!getLine(line)) return false;
        if (strlen(line) != 6 || !checkDigits(line)) {
            cout << "Помилка: потрібно рівно 6 цифр.\n";
            return true;
        }
        strToInt(line, o.info.imei);
    } else if (o.type == DeviceType::LAPTOP) {
        cout << "Серійний номер: ";
        if (!getLine(line)) return false;
        if (!validSerial(line)) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр.\n";
            return true;
        }
        strcpy(o.info.serial, line);
    } else {
        cout << "Діагональ (дюймів): ";
        if (!getLine(line)) return false;
        if (!strToInt(line, o.info.inches) || o.info.inches < 19 || o.info.inches > 100) {
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100.\n";
            return true;
        }
    }

    cout << "Опис несправності: ";
    if (!getLine(line)) return false;
    int len = strlen(line);
    if (len < 1 || len > 80) {
        cout << "Помилка: опис має містити від 1 до 80 байтів (до 80 латинських або 40 кириличних літер).\n";
        return true;
    }
    strcpy(o.problem, line);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if (!getLine(line)) return false;
    if (!strToInt(line, o.priority) || o.priority < 1 || o.priority > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return true;
    }

    cout << "Вартість (обернений польський запис): ";
    if (!getLine(line)) return false;
    if ((int)strlen(line) >= BUF_LEN - 1) {
        cout << "Помилка у виразі: вираз задовгий.\n";
        return true;
    }
    if (!evalRPN(line, o.price)) return true;

    o.id = nextId++;
    o.status = Status::WAITING;
    o.master[0] = '\0';
    OrderNode *node = addToEnd(list, o);
    pushQueue(queue, &node->data);
    stackPush(actions, ActionKind::ADD, node->data);

    cout << "Замовлення №" << o.id << " додано: вартість " << o.price
         << " грн, у черзі на ремонт: " << countQueue(queue) << ".\n";
    return true;
}

// Пункт 2: журнал замовлень
void Menu_2(const OrderList &list, const QNode *queue) {
    if (list.size == 0) {
        cout << "Журнал порожній.\n";
        return;
    }
    const char *sep = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << sep << '\n'
         << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n"
         << sep << '\n';
    for (const OrderNode *cur = list.head; cur != nullptr; cur = cur->next)
        cout << cur->data << '\n';
    cout << sep << '\n';
    cout << "Усього замовлень: " << list.size << ", у черзі на ремонт: " << countQueue(queue) << '\n';
}

// Пункт 3: видати замовлення майстру
void Menu_3(QNode *&queue, Master *&masters) {
    if (queue == nullptr) {
        cout << "Черга на ремонт порожня.\n";
        return;
    }
    Order *o = popQueue(queue);
    o->status = Status::REPAIR;
    strcpy(o->master, masters->name);
    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority
         << ") передано майстру " << masters->name << ".\n"
         << "Несправність: " << o->problem << '\n'
         << "У черзі залишилось: " << countQueue(queue) << '\n';
    masters = masters->next;
}

// Пункт 4: завершити ремонт
bool Menu_4(OrderList &list, Master *masters) {
    OrderNode *node;
    if (!pickOrder(list, node)) return false;
    if (node == nullptr) return true;

    Order &o = node->data;
    if (o.status == Status::WAITING) {
        cout << "Замовлення №" << o.id << " ще не передано майстру.\n";
        return true;
    }
    if (o.status == Status::DONE) {
        cout << "Замовлення №" << o.id << " уже завершено.\n";
        return true;
    }

    o.status = Status::DONE;
    Master *m = searchMaster(masters, o.master);
    if (m != nullptr) {
        m->done++;
        m->revenue = m->revenue + o.price;
        cout << "Ремонт замовлення №" << o.id << " завершено. Майстер " << m->name
             << ": виконано " << m->done << ", виручка " << m->revenue << " грн.\n";
    }
    return true;
}

// Пункт 5: видалити замовлення
bool Menu_5(OrderList &list, QNode *&queue, Action *&actions) {
    OrderNode *node;
    if (!pickOrder(list, node)) return false;
    if (node == nullptr) return true;

    if (node->data.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return true;
    }

    int id = node->data.id;
    stackPush(actions, ActionKind::REMOVE, node->data);
    eraseFromQueue(queue, &node->data);
    deleteFromList(list, node);

    cout << "Замовлення №" << id << " видалено. У журналі: " << list.size
         << ", у черзі: " << countQueue(queue) << ".\n";
    return true;
}

// Пункт 6: скасувати останню дію
void Menu_6(OrderList &list, QNode *&queue, Action *&actions) {
    if (actions == nullptr) {
        cout << "Немає дій для скасування.\n";
        return;
    }
    ActionKind kind;
    Order o;
    stackPop(actions, kind, o);

    if (kind == ActionKind::ADD) {
        OrderNode *node = findById(list, o.id);
        if (node == nullptr) {
            cout << "Замовлення №" << o.id << " вже немає в журналі.\n";
        } else if (node->data.status != Status::WAITING) {
            cout << "Додавання замовлення №" << o.id
                 << " скасувати неможливо: його вже передано майстру.\n";
        } else {
            eraseFromQueue(queue, &node->data);
            deleteFromList(list, node);
            cout << "Скасовано додавання замовлення №" << o.id
                 << ": його вилучено з журналу і черги.\n";
        }
    } else {
        OrderNode *node = addToEnd(list, o);
        pushQueue(queue, &node->data);
        cout << "Скасовано видалення замовлення №" << o.id
             << ": його повернуто в кінець журналу і в чергу.\n";
    }
}

// Пункт 7: звіт
void Menu_7(const OrderList &list, Master *masters) {
    if (list.size == 0) {
        cout << "Журнал порожній.\n";
    } else {
        Order **arr = new Order *[list.size];
        int k = 0;
        for (OrderNode *cur = list.head; cur != nullptr; cur = cur->next)
            arr[k++] = &cur->data;
        insertionSort(arr, list.size);

        cout << "Замовлення за вартістю:\n";
        for (int i = 0; i < list.size; i++) {
            char priceBuf[16];
            snprintf(priceBuf, sizeof(priceBuf), "%d.%02d", arr[i]->price.hrn, arr[i]->price.kop);
            cout << "  №" << arr[i]->id << right << setw(11) << priceBuf
                 << " грн  " << statusToStr(arr[i]->status) << '\n';
        }
        cout << "Різниця між найдорожчим і найдешевшим: "
             << (arr[0]->price - arr[list.size - 1]->price) << " грн\n";
        delete[] arr;

        cout << "Виручка за завершеними ремонтами: " << revenue(list.head) << " грн\n";
    }

    cout << "Майстри, починаючи з наступного в черзі:\n";
    Master *cur = masters;
    do {
        cout << "  " << left << setw(12) << cur->name << " виконано: " << cur->done
             << ", виручка: " << cur->revenue << " грн\n";
        cur = cur->next;
    } while (cur != masters);
}

// Пункт 8: розвернути журнал
void Menu_8(OrderList &list) {
    if (list.size == 0) {
        cout << "Журнал порожній.\n";
        return;
    }
    flipList(list);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head->data.id
         << ", останнім №" << list.tail->data.id << ".\n";
}

void showMenu() {
    cout << "\n===== Сервісний центр =====\n"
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

int main() {
    Master *masters = nullptr;
    if (!initMasters(masters)) return 0;

    OrderList list;
    QNode *queue = nullptr;
    Action *actions = nullptr;
    int nextId = START_ID;

    bool active = true;
    while (active) {
        showMenu();
        char line[BUF_LEN];
        int choice;
        cout << "Ваш вибір: ";
        if (!getLine(line)) break;
        if (!strToInt(line, choice)) {
            cout << "Помилка: введіть номер пункту меню.\n";
            continue;
        }
        switch (choice) {
            case 1: active = Menu_1(list, queue, actions, nextId); break;
            case 2: Menu_2(list, queue); break;
            case 3: Menu_3(queue, masters); break;
            case 4: active = Menu_4(list, masters); break;
            case 5: active = Menu_5(list, queue, actions); break;
            case 6: Menu_6(list, queue, actions); break;
            case 7: Menu_7(list, masters); break;
            case 8: Menu_8(list); break;
            case 0: active = false; break;
            default: cout << "Помилка: пункту " << choice << " немає в меню.\n";
        }
    }

    // Звільнення пам'яті всіх динамічних структур
    destroyQueue(queue);
    destroyList(list);
    destroyStack(actions);
    destroyMasters(masters);
    return 0;
}