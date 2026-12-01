
#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;

enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionAddRemove {ADD, REMOVE};

struct Money { int hrn; int kop; };
struct Date { int day; int month; int year;};
struct Client {char name[16]; char phone[11];};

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

struct OrderNode {
    Order order;
    OrderNode *prev;
    OrderNode *next;
}; 

struct OrderList {
    OrderNode *head;
    OrderNode *tail;
    int size;
};

struct QNode {
    Order *order;
    QNode *next;
};

struct Master {
    char master[24];
    int repairs;        // ремонтів виконав
    Money revenue;       // виручка
    Master *next;
};

struct Action {
    ActionAddRemove kind;
    Order order;
    Action *next;
};

struct NumNode { 
    Money value;
    NumNode *next;
};


struct Service {
    OrderList journal = {nullptr, nullptr, 0};
    QNode *queue = nullptr;
    Action *history = nullptr;  // вершина стеку дій
    Master *masters = nullptr;  // перший майстер кільця
    Master *turn = nullptr;     // майстер, який отримає наступне замовлення
    int nextId = 101;           // наступний номер замовлення
};


void printMenu ();
bool readMasters (Service &sv);
bool readLine(char buf[], int size);
bool parseNumber(const char *s, int &value);
bool isWord(const char *s, int maxLen);
bool parseDate(const char *s, Date &d);
bool isRealDate(const Date &d);
bool parseMoney(const char *s, Money &m);

void freeMasters(Service &sv); 
void freeJournal(OrderList &list);
void freeQueue(QNode *&head);
void freeHistory(Action *&top);
void freeAll(Service &sv);

void pushNum(NumNode *&top, const Money &m);
bool popNum(NumNode *&top, Money &m);
int countNums(const NumNode *top);
void clearNums(NumNode *&top);

Money operator+ (const Money &a, const Money &b);
Money operator- (const Money &a, const Money &b);
Money operator*(const Money &a, int n);
bool operator<(const Money &a, const Money &b);
ostream& operator<<(ostream &os, const Money &m);

bool evalRPN(const char *expr, Money &res);
Order *appendOrder(OrderList &list, const Order &o); 
void enqueue(QNode *&head, Order *order); 
int countQueue(const QNode *head);
void pushAction(Action *&top, ActionAddRemove kind, const Order &o);

bool allDigits(const char *s, int len); 
bool isPhone(const char *s); 
bool isSerial(const char *s);
bool readDevice(Order &o);
bool readOrder(Order &o);
void addOrder(Service &sv);



const char *typeName(DeviceType t);
const char *statusName(Status st);
ostream &operator<<(ostream &os, const Order &o);
void showJournal(Service &sv);

void assignOrder(Service &sv);

OrderNode *findById(const OrderList &list, int id);
Master *findMaster(const Service &sv, const char *name);
bool askId(int &id);
void finishRepair(Service &sv);

void removeFromQueue(QNode *&head, const Order *order);
void removeNode(OrderList &list, OrderNode *node);
void deleteOrder(Service &sv);

void undoAction(Service &sv);

void moneyText(const Money &m, char *out);
bool goesBefore(const Order *a, const Order *b);
void sortByPrice(Order **arr, int n);
Money revenue(const OrderNode *p);
void showReport(Service &sv);

void reverseJournal(Service &sv);


int main() {

    Service sv;

    char buf[256];
    bool running = true;

    int choice;

    if (!readMasters (sv)) return 1;

    while(running) {

        printMenu ();

        if (! (readLine(buf, sizeof(buf)))) break;

        if (! (parseNumber(buf, choice))) {
            cout << "Помилка: введіть номер пункту меню.\n";
            continue;
        }

        if (choice < 0 || choice > 8) {
            cout << "Помилка: пункту " << choice << " немає в меню.\n";
            continue;
        }

        switch (choice) {
            case 1:
                addOrder(sv);
                break;
            case 2:
                showJournal(sv);
                break;
            case 3:
                assignOrder(sv);
                break;
            case 4:
                finishRepair(sv);
                break;
            case 5:
                deleteOrder(sv);
                break;
            case 6:
                undoAction(sv);
                break;
            case 7:
                showReport(sv);
                break;
            case 8:
                reverseJournal(sv);
                break;
            case 0:
                cout << "Вихід...\n";
                running = false;
                break;
            default:
                cout << "Помилка: пункту " << choice << " немає в меню.\n";
        }
    }
    freeAll(sv);
    return 0;
    
}

void printMenu() {
    cout << "\nМеню\n";
    cout << "1. Додати замовлення\n";
    cout << "2. Журнал замовлень\n";
    cout << "3. Видати замовлення майстру\n";
    cout << "4. Завершити ремонт\n";
    cout << "5. Видалити замовлення\n";
    cout << "6. Скасувати останню дію\n";
    cout << "7. Звіт\n";
    cout << "8. Розвернути журнал\n";
    cout << "0. Вийти\n";
    cout << "Ваш вибір: ";
}

bool readLine (char buf[], int size) {
    cin.getline (buf, size);
    if (cin.eof() && buf[0] == '\0') {
        return false;
    }
    if (cin.fail()) {
        cin.clear();
        char c;
        while (cin.get(c) && c != '\n') {}
        buf[0] = '\0';
    }
    return true;
}

bool parseNumber(const char *s, int &value) {
    if (strlen(s) == 0 || strlen(s) > 9) return false;
    int result = 0;
    for (const char *p = s; *p != '\0'; p++) {
        if (!isdigit ((unsigned char)*p)) return false;
        result = (result * 10) + (*p - '0');

    }
    value = result;
    return true;
}
bool isWord(const char *s, int maxLen) {
    if ((int)strlen(s) < 1 || (int)strlen(s) > maxLen) return false;
    for (const char *p = s; *p != '\0'; p++) {
        if (!isalpha((unsigned char)*p)) return false;
    }
    return true;
}

bool readMasters(Service &sv) {
    char line[256];
    int n = 0;
    char names[5][24];
    int count = 0;

    cout << "Кількість майстрів (від 1 до 5): ";
    if (!readLine(line, sizeof(line)) || !parseNumber(line, n) || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути від 1 до 5.\n";
        return false;
    }
    
    cout << "Імена майстрів через пробіл: ";
    if (!readLine(line, sizeof(line))) return false;
    else {
        char *token = strtok(line, " ");
        while (token != nullptr) {
            if ( count == n || !isWord(token, 23)) {
                cout << "Помилка: кількість імен має дорівнювати " << n << ", кожне ім'я з латинських літер, до 23 символів.\n";
                return false;
            }
            strcpy(names[count], token);
            count++;
            token = strtok(nullptr, " ");

        }
        if (count != n) {
            cout << "Помилка: кількість імен має дорівнювати " << n << ", кожне ім'я з латинських літер, до 23 символів.\n";
            return false;
        }

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (strcmp(names[i], names[j]) == 0) {
                    cout << "Помилка: імена майстрів не повинні повторюватися.\n";
                    return false;
                }
            }


        }
    }

    Master *first = nullptr;
    Master *last = nullptr;
    for (int i = 0; i < n; i++) {
        Master *m = new Master;
        strcpy(m->master, names[i]);
        m->repairs = 0;
        m->revenue = Money{0, 0};
        m->next = nullptr;
        if (first == nullptr) {
            first = m;
            last = m;
        }
        else {
            last->next = m;
            last = m;
        }
        
    }
    last->next = first;

    sv.masters = first;
    sv.turn = first;
    return true;
}

bool isRealDate(const Date &d) {
    if (d.year < 2000 || d.year > 2099)
        return false;
    if (d.month < 1 || d.month > 12)
        return false;
    int days[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (d.month == 2 && d.year % 4 == 0)
        days[2] = 29;
    return (d.day >= 1 && d.day <= days[d.month]);
}

bool parseDate(const char *s, Date &d) {
    if (strlen(s) != 10)
        return false;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) {
            if (s[i] != '.')
                return false;
        } else if (!isdigit((unsigned char)s[i])) {
            return false;
        }
    }
    d.day = (s[0] - '0') * 10 + (s[1] - '0');
    d.month = (s[3] - '0') * 10 + (s[4] - '0');
    d.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
    return true;
}


bool parseMoney(const char *s, Money &m) {
    int hrn = 0;
    int intDigits = 0;
    const char *p = s;
    while (isdigit((unsigned char)*p)) {
        hrn = hrn * 10 + (*p - '0');
        p++;
        intDigits++;
        if (intDigits > 6)
            return false;
    }
    if (intDigits == 0)
        return false;

    int kop = 0;
    if (*p == '.') {
        p++;
        int fracDigits = 0;
        while (isdigit((unsigned char)*p)) {
            kop = kop * 10 + (*p - '0');
            p++;
            fracDigits++;
            if (fracDigits > 2)
                return false;
        }
        if (fracDigits == 0)
            return false;
        if (fracDigits == 1)
            kop = kop * 10;
    }
    if (*p != '\0')
        return false;

    m.hrn = hrn;
    m.kop = kop;
    return true;
}

void freeMasters (Service &sv) {
    if (sv.masters == nullptr) return;
    Master *head = sv.masters;
    while (head->next != sv.masters) {
        head = head->next;
    }

    head->next = nullptr;

    while (sv.masters != nullptr) {
        Master *tmp = sv.masters;
        sv.masters = sv.masters->next;
        delete tmp;
    }
    sv.masters = nullptr; 
    sv.turn = nullptr;
}

void freeAll(Service &sv) {
    freeMasters(sv);
    freeJournal(sv.journal);
    freeQueue(sv.queue);
    freeHistory(sv.history);
}

Money operator+ (const Money &a, const Money &b) {
    Money r;
    r.hrn = a.hrn + b.hrn;
    r.kop = a.kop + b.kop;
    if (r.kop >= 100) {
        r.kop = r.kop - 100;
        r.hrn++;
    }
    return r;
}

Money operator-(const Money &a, const Money &b) {
    Money r;
    r.hrn = a.hrn - b.hrn;
    r.kop = a.kop - b.kop;
    if (r.kop < 0) {
        r.kop += 100;
        r.hrn--;
    }
    return r;
}

Money operator*(const Money &a, int n) {
    int total = (a.hrn * 100 + a.kop) * n;
    Money r;
    r.hrn = total / 100;
    r.kop = total % 100;
    return r;
}

bool operator<(const Money &a, const Money &b) {
    if (a.hrn != b.hrn)
        return a.hrn < b.hrn;
    return a.kop < b.kop;
}

ostream& operator<<(ostream &os, const Money &m) {
    os << m.hrn << ".";
    if(m.kop < 10) os << "0";
    os << m.kop;
    return os;
    
}

void pushNum(NumNode *&top, const Money &m) {
    NumNode *n = new NumNode;
    n->value = m;
    n->next = top;
    top = n;
}

bool popNum(NumNode *&top, Money &m){
    if (top == nullptr) return false;
    
    NumNode *t = top;
    m = t->value;
    top = top->next;
    delete t;
    return true;

}

int countNums(const NumNode *top) {
   int count = 0;
    for (const NumNode *p = top; p != nullptr; p = p->next)
        count++;
    return count;
}



void clearNums(NumNode *&top) {
    Money m;
    while (popNum(top, m)) {};
}

bool evalRPN(const char *expr, Money &res) {
    char work[256];
    const Money LIMIT = {100000, 0};

    if (strlen(expr) > 255) {
        cout << "Помилка у виразі: вираз задовгий.\n"; 
        return false;
    }
    strcpy(work, expr);
    
    NumNode *stack = nullptr;

    char *tok = strtok(work, " ");

    while (tok != nullptr) {
        if ( tok[1] == '\0' && (*tok == '+' || *tok == '-' || *tok == '*')) {
            Money a = {0, 0};
            Money b = {0, 0};
            if (!popNum(stack, b) || !popNum(stack, a)) {
                cout << "Помилка у виразі: для операції «" << tok << "» бракує чисел.\n";
                clearNums(stack);
                return false;
            }
            Money r = {0, 0};

            if (tok[0] == '+') {
                r = a + b;
            } 
            else if (tok[0] == '-') {
                if (a < b) {
                    cout << "Помилка у виразі: проміжний результат від'ємний.\n";
                    clearNums(stack);
                    return false;
                }
                r = a - b;
            } 
            else {
                if (b.kop != 0 || b.hrn < 1 || b.hrn > 100) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                    clearNums(stack);
                    return false;
                }
                r = a * b.hrn;
            }

            if (LIMIT < r) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                clearNums(stack);
                return false;
            }
            pushNum(stack, r);
            


        } else {
            Money m = {0, 0};
            if (!parseMoney(tok, m)) {
                cout << "Помилка у виразі: «" << tok << "» не є числом або операцією.\n";
                clearNums(stack);
                return false;
            }
            if (LIMIT < m) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                clearNums(stack);
                return false;
            }
            pushNum(stack, m);
        
        }
        tok = strtok(nullptr, " ");

    }

    int count = countNums(stack);
    if (count == 0) {
        cout << "Помилка у виразі: порожній вираз.\n";
        return false;
    }
    if (count > 1) {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << count << ", а має бути одне.\n";
        clearNums(stack);
        return false;
    }
     
    popNum(stack, res);
    if (res.hrn == 0 && res.kop == 0) {
        cout << "Помилка у виразі: вартість не може дорівнювати нулю.\n";
        return false;
    }
    return true;

}

Order *appendOrder(OrderList &journal, const Order &o){
    OrderNode *n = new OrderNode;
    n->order = o;
    n->prev = journal.tail;
    n->next = nullptr;
    if(journal.tail != nullptr){
        journal.tail->next = n;
    }
    else {
        journal.head = n;
    }
    journal.tail = n;

    journal.size++;
    return &n->order;  //адрусу замовлення
}

void enqueue(QNode *&head, Order *order) {
    QNode *n = new QNode;
    n->order = order;
    n->next = nullptr;

    if (head == nullptr || head->order->priority < order->priority) {
        n->next = head;
        head = n;
        return;
    }
    QNode *p = head;
    while (p->next != nullptr && p->next->order->priority >= order->priority) {
        p = p->next;
    }
    n->next = p->next;
    p->next = n;
}

int countQueue(const QNode *head) {
    int count = 0;
    for (const QNode *p = head; p != nullptr; p = p->next) {
        count++;
    }
    return count;
}

void pushAction(Action *&top, ActionAddRemove kind, const Order &o) {
    Action *a = new Action;
    a->kind = kind;
    a->order = o;  
    a->next = top;
    top = a;

}

void freeJournal(OrderList &list) {
    while (list.head != nullptr) {
        OrderNode *tmp = list.head;
        list.head = list.head->next;
        delete tmp;
    }
    list.tail = nullptr;
    list.size = 0;
}
void freeQueue(QNode *&head) {
    while (head != nullptr) {
        QNode *tmp = head;
        head = head->next;
        delete tmp;
    }
}
void freeHistory(Action *&top) {
    while (top != nullptr) {
        Action *tmp = top;
        top = top->next;
        delete tmp;
    }
}

bool allDigits(const char *s, int len) {
    if ((int)strlen(s) != len)
        return false;
    for (const char *p = s; *p != '\0'; p++) {
        if (!isdigit((unsigned char)*p))
            return false;
    }
    return true;
}

bool isPhone(const char *s)  {
    return allDigits(s, 10) && s[0] == '0';
}

bool isSerial(const char *s) {
    int len = (int)strlen(s);
    if (len < 1 || len > 11)
        return false;
    for (const char *p = s; *p != '\0'; p++) {
        unsigned char c = (unsigned char)*p;
        if (!isupper(c) && !isdigit(c))
            return false;
    }
    return true;
}

bool readDevice(Order &o) {
    char buf[256];
    int type = 0;

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    if (!readLine(buf, sizeof(buf)) || !parseNumber(buf, type) || type < 1 || type > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";
        return false;
    }
    o.type = (DeviceType)type;

    if (o.type == DeviceType::PHONE) {
        cout << "Останні 6 цифр IMEI: ";
        if (!readLine(buf, sizeof(buf)) || !allDigits(buf, 6)) {
            cout << "Помилка: потрібно рівно 6 цифр.\n";
            return false;
        }
        int imei = 0;
        parseNumber(buf, imei);
        o.info.imei = imei;
    } else if (o.type == DeviceType::LAPTOP) {
        cout << "Серійний номер (1-11 великих латинських літер і цифр): ";
        if (!readLine(buf, sizeof(buf)) || !isSerial(buf)) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр.\n";
            return false;
        }
        strcpy(o.info.serial, buf);
    } else {
        int inches = 0;
        cout << "Діагональ (19-100 дюймів): ";
        if (!readLine(buf, sizeof(buf)) || !parseNumber(buf, inches) || inches < 19 || inches > 100) {
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100.\n";
            return false;
        }
        o.info.inches = inches;
    }
    return true;
}

bool readOrder(Order &o) {
    char buf[256];

    cout << "Ім'я клієнта: ";
    if (!readLine(buf, sizeof(buf)) || !isWord(buf, 15)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return false;
    }
    strcpy(o.client.name, buf);

    cout << "Телефон (10 цифр): ";
    if (!readLine(buf, sizeof(buf)) || !isPhone(buf)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return false;
    }
    strcpy(o.client.phone, buf);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if (!readLine(buf, sizeof(buf)) || !parseDate(buf, o.date)) {
        cout << "Помилка: дата має бути у форматі ДД.ММ.РРРР.\n";
        return false;
    }
    if (!isRealDate(o.date)) {
        cout << "Помилка: некоректна дата.\n";
        return false;
    }

    if (!readDevice(o)) return false;

    cout << "Опис несправності: ";
    if (!readLine(o.problem, sizeof(o.problem)) || strlen(o.problem) < 1) {
        cout << "Помилка: опис має містити від 1 до 80 байтів.\n";
        return false;
    }

    int priority = 0;
    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if (!readLine(buf, sizeof(buf)) || !parseNumber(buf, priority) || priority < 1 || priority > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return false;
    }
    o.priority = priority;

    cout << "Вартість (обернений польський запис): ";
    if (!readLine(buf, sizeof(buf))) return false;
    if (!evalRPN(buf, o.price)) return false;

    return true;
}

void addOrder(Service &sv) {
    Order o;
    memset(&o, 0, sizeof(o));

    if (!readOrder(o)) return;

    o.id = sv.nextId;
    sv.nextId++;
    o.status = Status::WAITING;

    Order *stored = appendOrder(sv.journal, o);
    enqueue(sv.queue, stored);
    pushAction(sv.history, ActionAddRemove::ADD, o);

    cout << "Замовлення №" << o.id << " додано: вартість " << o.price
         << " грн, у черзі на ремонт: " << countQueue(sv.queue) << ".\n";
}

const char *typeName(DeviceType t) {
    if (t == DeviceType::PHONE) return "PHONE";
    if (t == DeviceType::LAPTOP) return "LAPTOP";
    return "TV";
}

const char *statusName(Status st) {
    if (st == Status::WAITING) return "WAITING";
    if (st == Status::REPAIR) return "REPAIR";
    return "DONE";
}

ostream &operator<<(ostream &os, const Order &o) {
    os << "| " << right << setw(3) << o.id
       << " | " << left << setw(15) << o.client.name
       << " | " << setw(10) << o.client.phone << " | ";

    
    if (o.date.day < 10) os << '0';
    os << o.date.day << '.';
    if (o.date.month < 10) os << '0';
    os << o.date.month << '.' << o.date.year;

    os << " | " << left << setw(6) << typeName(o.type) << " | ";

    
    if (o.type == DeviceType::PHONE) {
        os << "IMEI ";
        if (o.info.imei < 100000) os << '0';
        if (o.info.imei < 10000) os << '0';
        if (o.info.imei < 1000) os << '0';
        if (o.info.imei < 100) os << '0';
        if (o.info.imei < 10) os << '0';
        os << o.info.imei << "   ";
    } else if (o.type == DeviceType::LAPTOP) {
        os << "SN " << left << setw(11) << o.info.serial;
    } else {
        os << o.info.inches << " inch";
        if (o.info.inches < 100) os << "       ";
        else os << "      ";
    }

    os << " | " << right << setw(2) << o.priority
       << " | " << left << setw(7) << statusName(o.status)
       << " | " << right << setw(6) << o.price.hrn << '.';
    if (o.price.kop < 10) os << '0';
    os << o.price.kop << " |";
    return os;
}

void showJournal(Service &sv) {
    if (sv.journal.head == nullptr) {
        cout << "Журнал порожній.\n";
        return;
    }

    const char *line = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    cout << line;
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n";
    cout << line;
    for (OrderNode *p = sv.journal.head; p != nullptr; p = p->next) {
        cout << p->order << "\n";
    }
    cout << line;
    cout << "Усього замовлень: " << sv.journal.size
         << ", у черзі на ремонт: " << countQueue(sv.queue) << "\n";
}

void assignOrder(Service &sv) {
    if (sv.queue == nullptr) {
        cout << "Черга на ремонт порожня.\n";
        return;
    }

    
    QNode *first = sv.queue;
    Order *o = first->order;
    sv.queue = first->next;
    delete first;

    
    Master *m = sv.turn;
    o->status = Status::REPAIR;
    strcpy(o->master, m->master);

    sv.turn = m->next;

    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority
         << ") передано майстру " << m->master << ".\n";
    cout << "Несправність: " << o->problem << "\n";
    cout << "У черзі залишилось: " << countQueue(sv.queue) << "\n";
}


OrderNode *findById(const OrderList &list, int id) {
    for (OrderNode *p = list.head; p != nullptr; p = p->next) {
        if (p->order.id == id) return p;
    }
    return nullptr;
}

Master *findMaster(const Service &sv, const char *name) {
    if (sv.masters == nullptr) return nullptr;
    Master *m = sv.masters;
    do {
        if (strcmp(m->master, name) == 0) return m;
        m = m->next;
    } while (m != sv.masters);
    return nullptr;
}

bool askId(int &id) {
    char buf[256];
    cout << "Номер замовлення: ";
    if (!readLine(buf, sizeof(buf)) || !parseNumber(buf, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return false;
    }
    return true;
}



void finishRepair(Service &sv) {
    int id = 0;
    if (!askId(id)) return;

    OrderNode *node = findById(sv.journal, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    if (node->order.status == Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру.\n";
        return;
    }
    if (node->order.status == Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено.\n";
        return;
    }

    node->order.status = Status::DONE;
    Master *m = findMaster(sv, node->order.master);
    m->repairs++;
    m->revenue = m->revenue + node->order.price;

    cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->master
         << ": виконано " << m->repairs << ", виручка " << m->revenue << " грн.\n";
}


void removeFromQueue(QNode *&head, const Order *order) {
    if (head == nullptr) return;

    if (head->order == order) {
        QNode *tmp = head;
        head = head->next;
        delete tmp;
        return;
    }

    QNode *p = head;
    while (p->next != nullptr && p->next->order != order) {
        p = p->next;
    }
    if (p->next == nullptr) return;

    QNode *tmp = p->next;
    p->next = tmp->next;
    delete tmp;
}

void removeNode(OrderList &list, OrderNode *node) {
    if (node->prev) {
        node->prev->next = node->next;
    }
    else {
        list.head = node->next;
    }
    if (node->next) {
        node->next->prev = node->prev;

    }
    else {
        list.tail = node->prev; 
    }
    delete node;
    list.size--;
    
}


void deleteOrder(Service &sv) {
    int id = 0;
    if (!askId(id)) return;

    OrderNode *node = findById(sv.journal, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    if (node->order.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return;
    }

    pushAction(sv.history, ActionAddRemove::REMOVE, node->order);
    removeFromQueue(sv.queue, &node->order);
    removeNode(sv.journal, node);

    cout << "Замовлення №" << id << " видалено. У журналі: " << sv.journal.size
         << ", у черзі: " << countQueue(sv.queue) << ".\n";
}


void undoAction(Service &sv){
    if (sv.history == nullptr) {
        cout << "Немає дій для скасування.\n";
        return;
    }

    Action *a = sv.history;  
    sv.history = a->next;

    if (a->kind == ActionAddRemove::ADD) {
        OrderNode *node = findById(sv.journal, a->order.id);
        if (node != nullptr && node->order.status == Status::WAITING) {
            removeFromQueue(sv.queue, &node->order);
            removeNode(sv.journal, node);
            cout << "Додавання замовлення №" << a->order.id << " скасовано.\n";
        } else {
            cout << "Додавання замовлення №" << a->order.id << " скасувати неможливо: його вже передано майстру.\n";
        }

    } else {
        Order *stored = appendOrder(sv.journal, a->order);
        enqueue(sv.queue, stored);
        cout << "Скасовано видалення замовлення №" << a->order.id << ": його повернуто в кінець журналу і в чергу.\n";
    }
    delete a;
}


void moneyText(const Money &m, char *out) {
    snprintf(out, 16, "%d.%02d", m.hrn, m.kop);
}

bool goesBefore(const Order *a, const Order *b) {
    if (b->price < a->price)
        return true;
    if (a->price < b->price)
        return false;
    return a->id < b->id;
}


void sortByPrice(Order **arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++) {
            if (goesBefore(arr[j], arr[best])) {
                best = j;
            }
        }
        Order *tmp = arr[i];
        arr[i] = arr[best];
        arr[best] = tmp;
    }
}


Money revenue(const OrderNode *p) {
    if (p == nullptr) {
        Money zero = {0, 0};
        return zero;
    }
    Money rest = revenue(p->next);
    if (p->order.status == Status::DONE) {
        rest = rest + p->order.price;
    }
    return rest;
}

void showReport(Service &sv) {
    int n = sv.journal.size;
    if (n == 0) {
        cout << "Журнал порожній.\n";
        return;
    }

    Order **arr = new Order *[n];
    int i = 0;
    for (OrderNode *p = sv.journal.head; p != nullptr; p = p->next) {
        arr[i] = &p->order;
        i++;
    }
    sortByPrice(arr, n);

    cout << "Замовлення за вартістю:\n";
    for (int k = 0; k < n; k++) {
        char priceText[16];
        moneyText(arr[k]->price, priceText);
        cout << "  №" << arr[k]->id << right << setw(11) << priceText << " грн  " << statusName(arr[k]->status) << "\n";
    }
    cout << "Різниця між найдорожчим і найдешевшим: " << (arr[0]->price - arr[n - 1]->price) << " грн\n";
    delete[] arr;

    cout << "Виручка за завершеними ремонтами: " << revenue(sv.journal.head) << " грн\n";

    cout << "Майстри, починаючи з наступного в черзі:\n";
    Master *m = sv.turn;
    do {
        cout << "  " << left << setw(12) << m->master << " виконано: " << m->repairs << ", виручка: " << m->revenue << " грн\n";
        m = m->next;
    } while (m != sv.turn);
}

void reverseJournal(Service &sv) {
    if (sv.journal.head == nullptr) {
        cout << "Журнал порожній.\n";
        return;
    }

    OrderNode *p = sv.journal.head;
    while (p != nullptr) {
        OrderNode *nextNode = p->next;
        p->next = p->prev;
        p->prev = nextNode;
        p = nextNode;
    }

    OrderNode *tmp = sv.journal.head;
    sv.journal.head = sv.journal.tail;
    sv.journal.tail = tmp;

    cout << "Журнал розвернуто: тепер першим іде замовлення №" << sv.journal.head->order.id
         << ", останнім №" << sv.journal.tail->order.id << ".\n";
}