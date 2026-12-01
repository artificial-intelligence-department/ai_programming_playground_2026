#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;
enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionKind { ADD, REMOVE };

struct Money {int hrn; int kop;};
struct Date {int day; int month; int year;};
struct Client {char name[16]; char phone[11];};
union DeviceInfo {int imei; char serial[12]; int inches;};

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

struct OrderNode{ Order data; OrderNode* prev; OrderNode* next; };
struct OrderList{ OrderNode* head = nullptr; OrderNode* tail = nullptr; int size = 0; };
struct QNode{ Order* order; QNode* next; };
struct PQueue{ QNode* head = nullptr; int size = 0; };
struct Master{ char name[24]; int done; Money revenue; Master* next; };
struct Action{ ActionKind kind; Order order; Action* next; };
struct NumNode{ Money value; NumNode* next; };
struct State{
    OrderList journal;
    PQueue queue;
    Action* history = nullptr;
    Master* current = nullptr;   
    int nextId = 101;
};
int toKop(const Money& m) { return m.hrn * 100 + m.kop; }
Money fromKop(int k) { Money m; m.hrn = k / 100; m.kop = k % 100; return m; }

Money operator+(const Money& a, const Money& b) { return fromKop(toKop(a) + toKop(b)); }
Money operator-(const Money& a, const Money& b) { return fromKop(toKop(a) - toKop(b)); }
Money operator*(const Money& a, int n) { return fromKop(toKop(a) * n); }
bool operator<(const Money& a, const Money& b) { return toKop(a) < toKop(b); }
ostream& operator<<(ostream& os, const Money& m) {
    os << m.hrn << '.' << setfill('0') << setw(2) << m.kop << setfill(' ');
    return os;
}
const char* typeName(DeviceType t){
    switch (t) {
        case DeviceType::PHONE:  return "PHONE";
        case DeviceType::LAPTOP: return "LAPTOP";
        default:                 return "TV";
    }
}
const char* statusName(Status s){
    switch (s) {
        case Status::WAITING: return "WAITING";
        case Status::REPAIR:  return "REPAIR";
        default:              return "DONE";
    }
}
ostream& operator<<(ostream& os, const Order& o){
    char det[40], price[24], line[256];
    switch (o.type) {
        case DeviceType::PHONE:  sprintf(det, "IMEI %06d", o.info.imei); break;
        case DeviceType::LAPTOP: sprintf(det, "SN %s", o.info.serial); break;
        default:                 sprintf(det, "%d inch", o.info.inches); break;
    }
    sprintf(price, "%d.%02d", o.price.hrn, o.price.kop);
    sprintf(line, "| %-3d | %-15s | %-10s | %02d.%02d.%04d | %-6s | %-14s | %-2d | %-7s | %9s |",
            o.id, o.client.name, o.client.phone,
            o.date.day, o.date.month, o.date.year,
            typeName(o.type), det, o.priority, statusName(o.status), price);
    return os << line;
}

bool isDigitCh(char c) { return c >= '0' && c <= '9'; }
bool isLatin(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
bool readLine(char* buf, int size) {
    cin.getline(buf, size);
    if (cin.eof() && cin.fail()) return false;
    if (cin.fail()) {                 
        cin.clear();
        cin.ignore(100000, '\n');
    }
    int len = (int)strlen(buf);
    if (len > 0 && buf[len - 1] == '\r') buf[len - 1] = '\0';
    return true;
}
bool parseInt(const char* s, int& v) {
    int len = (int)strlen(s);
    if (len < 1 || len > 9) return false;
    v = 0;
    for (int i = 0; i < len; i++) {
        if (!isDigitCh(s[i])) return false;
        v = v * 10 + (s[i] - '0');
    }
    return true;
}

bool validName(const char* s) {
    int len = (int)strlen(s);
    if (len < 1 || len > 15) return false;
    for (int i = 0; i < len; i++) if (!isLatin(s[i])) return false;
    return true;
}

bool validPhone(const char* s) {
    if (strlen(s) != 10 || s[0] != '0') return false;
    for (int i = 0; i < 10; i++) if (!isDigitCh(s[i])) return false;
    return true;
}

int daysInMonth(int m, int y) {
    static const int d[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    if (m == 2 && leap) return 29;
    return d[m - 1];
}

bool parseDate(const char* s, Date& d) {
    if (strlen(s) != 10) return false;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) { if (s[i] != '.') return false; }
        else if (!isDigitCh(s[i])) return false;
    }
    d.day = (s[0] - '0') * 10 + (s[1] - '0');
    d.month = (s[3] - '0') * 10 + (s[4] - '0');
    d.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
    if (d.year < 2000 || d.year > 2099) return false;
    if (d.month < 1 || d.month > 12) return false;
    return d.day >= 1 && d.day <= daysInMonth(d.month, d.year);
}
void pushNum(NumNode*& top, const Money& m) {
    NumNode* n = new NumNode;
    n->value = m;
    n->next = top;
    top = n;
}
bool popNum(NumNode*& top, Money& m) {
    if (top == nullptr) return false;
    NumNode* t = top;
    m = t->value;
    top = t->next;
    delete t;
    return true;
}
void clearNums(NumNode*& top) {
    Money tmp;
    while (popNum(top, tmp)) {}
}
int countNums(const NumNode* top) {
    int c = 0;
    while (top != nullptr) { c++; top = top->next; }
    return c;
}
bool parseMoney(const char* s, Money& m) {
    int i = 0, digits = 0, hrn = 0;
    while (isDigitCh(s[i])) {
        hrn = hrn * 10 + (s[i] - '0');
        i++; digits++;
        if (digits > 6) return false;
    }
    if (digits == 0) return false;
    int kop = 0;
    if (s[i] == '.') {
        i++;
        int kd = 0;
        while (isDigitCh(s[i])) {
            kop = kop * 10 + (s[i] - '0');
            i++; kd++;
            if (kd > 2) return false;
        }
        if (kd == 0) return false;
        if (kd == 1) kop *= 10;
    }
    if (s[i] != '\0') return false;
    m.hrn = hrn; m.kop = kop;
    return true;
}

bool rpnError(NumNode*& top, const char* msg) {
    cout << "Помилка у виразі: " << msg << '\n';
    clearNums(top);
    return false;
}

bool evalRPN(const char* expr, Money& res) {
    const Money LIMIT = {100000, 0};
    NumNode* top = nullptr;
    int count = 0, i = 0;
    char msg[160];

    while (true) {
        while (isspace((unsigned char)expr[i])) i++;
        if (expr[i] == '\0') break;
        char tok[64];
        int len = 0;
        while (expr[i] != '\0' && !isspace((unsigned char)expr[i])) {
            if (len < 63) tok[len++] = expr[i];
            i++;
        }
        tok[len] = '\0';
        count++;

        if (len == 1 && (tok[0] == '+' || tok[0] == '-' || tok[0] == '*')) {
            Money a, b, r;
            if (!popNum(top, b) || !popNum(top, a)) {
                sprintf(msg, "для операції «%c» бракує чисел.", tok[0]);
                return rpnError(top, msg);
            }
            if (tok[0] == '+') {
                r = a + b;
            } else if (tok[0] == '-') {
                if (a < b) return rpnError(top, "проміжний результат від'ємний.");
                r = a - b;
            } else {
                if (b.kop != 0 || b.hrn < 1 || b.hrn > 100)
                    return rpnError(top, "множник має бути цілим числом від 1 до 100.");
                r = a * b.hrn;
            }
            if (LIMIT < r) return rpnError(top, "сума перевищує 100000.00 грн.");
            pushNum(top, r);
        } else {
            Money m;
            if (!parseMoney(tok, m)) {
                sprintf(msg, "«%s» не є числом або операцією.", tok);
                return rpnError(top, msg);
            }
            if (LIMIT < m) return rpnError(top, "сума перевищує 100000.00 грн.");
            pushNum(top, m);
        }
    }
    if (count == 0) return rpnError(top, "порожній вираз.");
    int n = countNums(top);
    if (n != 1) {
        sprintf(msg, "у стеку залишилось чисел: %d, а має бути одне.", n);
        return rpnError(top, msg);
    }
    popNum(top, res);
    if (res.hrn == 0 && res.kop == 0) {
        Money dummy = res;
        (void)dummy;
        cout << "Помилка у виразі: вартість має бути більшою за 0.00 грн.\n";
        return false;
    }
    return true;
}
OrderNode* appendOrder(OrderList& list, const Order& o) {
    OrderNode* n = new OrderNode;
    n->data = o;
    n->next = nullptr;
    n->prev = list.tail;
    if (list.tail != nullptr) list.tail->next = n;
    else list.head = n;
    list.tail = n;
    list.size++;
    return n;
}
OrderNode* findById(const OrderList& list, int id) {
    for (OrderNode* p = list.head; p != nullptr; p = p->next)
        if (p->data.id == id) return p;
    return nullptr;
}
void removeNode(OrderList& list, OrderNode* node) {
    if (node->prev != nullptr) node->prev->next = node->next;
    else list.head = node->next;
    if (node->next != nullptr) node->next->prev = node->prev;
    else list.tail = node->prev;
    delete node;
    list.size--;
}
void reverseList(OrderList& list) {
    OrderNode* cur = list.head;
    while (cur != nullptr) {
        OrderNode* nxt = cur->next;
        cur->next = cur->prev;
        cur->prev = nxt;
        cur = nxt;
    }
    OrderNode* t = list.head;
    list.head = list.tail;
    list.tail = t;
}

void clearList(OrderList& list) {
    OrderNode* p = list.head;
    while (p != nullptr) {
        OrderNode* nxt = p->next;
        delete p;
        p = nxt;
    }
    list.head = nullptr; list.tail = nullptr; list.size = 0;
}

Money revenue(const OrderNode* p) {
    if (p == nullptr) { Money z = {0, 0}; return z; }
    Money rest = revenue(p->next);
    if (p->data.status == Status::DONE) return p->data.price + rest;
    return rest;
}
void enqueue(PQueue& q, Order* o) {
    QNode* n = new QNode;
    n->order = o;
    n->next = nullptr;
    if (q.head == nullptr || q.head->order->priority < o->priority) {
        n->next = q.head;
        q.head = n;
    } else {
        QNode* cur = q.head;
        while (cur->next != nullptr && cur->next->order->priority >= o->priority)
            cur = cur->next;
        n->next = cur->next;
        cur->next = n;
    }
    q.size++;
}
Order* dequeue(PQueue& q) {
    if (q.head == nullptr) return nullptr;
    QNode* t = q.head;
    Order* o = t->order;
    q.head = t->next;
    delete t;
    q.size--;
    return o;
}
bool removeFromQueue(PQueue& q, const Order* o) {
    QNode* prev = nullptr;
    QNode* cur = q.head;
    while (cur != nullptr && cur->order != o) { prev = cur; cur = cur->next; }
    if (cur == nullptr) return false;
    if (prev == nullptr) q.head = cur->next;
    else prev->next = cur->next;
    delete cur;
    q.size--;
    return true;
}

void clearQueue(PQueue& q) {
    while (dequeue(q) != nullptr) {}
}
void pushAction(Action*& top, ActionKind kind, const Order& o) {
    Action* a = new Action;
    a->kind = kind;
    a->order = o;
    a->next = top;
    top = a;
}
bool popAction(Action*& top, ActionKind& kind, Order& o) {
    if (top == nullptr) return false;
    Action* t = top;
    kind = t->kind;
    o = t->order;
    top = t->next;
    delete t;
    return true;
}
void clearActions(Action*& top) {
    ActionKind k; Order o;
    while (popAction(top, k, o)) {}
}
Master* createMasters(char names[][24], int n) {
    Master* first = nullptr;
    Master* last = nullptr;
    for (int i = 0; i < n; i++) {
        Master* m = new Master;
        strcpy(m->name, names[i]);
        m->done = 0;
        m->revenue.hrn = 0; m->revenue.kop = 0;
        m->next = nullptr;
        if (first == nullptr) first = m;
        else last->next = m;
        last = m;
    }
    last->next = first;   
    return first;
}
Master* findMaster(Master* start, const char* name) {
    Master* cur = start;
    do {
        if (strcmp(cur->name, name) == 0) return cur;
        cur = cur->next;
    } while (cur != start);
    return nullptr;
}

void freeMasters(Master* first) {
    if (first == nullptr) return;
    Master* cur = first->next;
    while (cur != first) {
        Master* nxt = cur->next;
        delete cur;
        cur = nxt;
    }
    delete first;
}

bool namesError(int n) {
    cout << "Помилка: кількість імен має дорівнювати " << n
         << ", кожне ім'я з латинських літер, до 23 символів.\n";
    return false;
}

bool parseMasterNames(const char* s, int n, char names[][24]) {
    int count = 0, i = 0;
    while (true) {
        while (s[i] == ' ' || s[i] == '\t') i++;
        if (s[i] == '\0') break;
        int start = i;
        while (s[i] != '\0' && s[i] != ' ' && s[i] != '\t') i++;
        int len = i - start;
        if (count >= n || len < 1 || len > 23) return namesError(n);
        for (int k = start; k < i; k++)
            if (!isLatin(s[k])) return namesError(n);
        memcpy(names[count], s + start, len);
        names[count][len] = '\0';
        count++;
    }
    if (count != n) return namesError(n);
    for (int a = 0; a < n; a++)
        for (int b = a + 1; b < n; b++)
            if (strcmp(names[a], names[b]) == 0) {
                cout << "Помилка: імена майстрів не повинні повторюватися.\n";
                return false;
            }
    return true;
}
void menuAdd(State& st) {
    char line[256];
    int t, pr;
    Order o;
    memset(&o, 0, sizeof(o));

    cout << "Ім'я клієнта: ";
    if (!readLine(line, 256)) return;
    if (!validName(line)) { cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n"; return; }
    strcpy(o.client.name, line);

    cout << "Телефон (10 цифр): ";
    if (!readLine(line, 256)) return;
    if (!validPhone(line)) { cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n"; return; }
    strcpy(o.client.phone, line);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if (!readLine(line, 256)) return;
    if (!parseDate(line, o.date)) { cout << "Помилка: некоректна дата.\n"; return; }

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    if (!readLine(line, 256)) return;
    if (!parseInt(line, t) || t < 1 || t > 3) { cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n"; return; }
    o.type = static_cast<DeviceType>(t);

    switch (o.type) {
        case DeviceType::PHONE: {
            cout << "Останні 6 цифр IMEI: ";
            if (!readLine(line, 256)) return;
            if (strlen(line) != 6 || !parseInt(line, o.info.imei)) {
                cout << "Помилка: потрібно рівно 6 цифр.\n"; return;
            }
            break;
        }
        case DeviceType::LAPTOP: {
            cout << "Серійний номер: ";
            if (!readLine(line, 256)) return;
            int len = (int)strlen(line);
            bool ok = (len >= 1 && len <= 11);
            for (int i = 0; ok && i < len; i++)
                if (!(isDigitCh(line[i]) || (line[i] >= 'A' && line[i] <= 'Z'))) ok = false;
            if (!ok) {
                cout << "Помилка: серійний номер - від 1 до 11 великих латинських літер і цифр.\n"; return;
            }
            strcpy(o.info.serial, line);
            break;
        }
        case DeviceType::TV: {
            cout << "Діагональ (дюймів): ";
            if (!readLine(line, 256)) return;
            int inch;
            if (!parseInt(line, inch) || inch < 19 || inch > 100) {
                cout << "Помилка: діагональ має бути від 19 до 100 дюймів.\n"; return;
            }
            o.info.inches = inch;
            break;
        }
    }

    cout << "Опис несправності: ";
    if (!readLine(line, 256)) return;
    int plen = (int)strlen(line);
    if (plen < 1 || plen > 80) { cout << "Помилка: опис має містити від 1 до 80 байтів.\n"; return; }
    strcpy(o.problem, line);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if (!readLine(line, 256)) return;
    if (!parseInt(line, pr) || pr < 1 || pr > 3) { cout << "Помилка: пріоритет має бути 1, 2 або 3.\n"; return; }
    o.priority = pr;

    cout << "Вартість (обернений польський запис): ";
    if (!readLine(line, 256)) return;
    if (!evalRPN(line, o.price)) return;

    o.id = st.nextId++;
    o.status = Status::WAITING;
    o.master[0] = '\0';

    OrderNode* node = appendOrder(st.journal, o);
    enqueue(st.queue, &node->data);
    pushAction(st.history, ActionKind::ADD, node->data);

    cout << "Замовлення №" << o.id << " додано: вартість " << o.price
         << " грн, у черзі на ремонт: " << st.queue.size << ".\n";
}
void printSeparator(){
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
}
void menuJournal(const State& st){
    if (st.journal.size == 0) { cout << "Журнал порожній.\n"; return; }
    printSeparator();
    cout << "| №   | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  | Вартість  |\n";
    printSeparator();
    for (const OrderNode* p = st.journal.head; p != nullptr; p = p->next)
        cout << p->data << '\n';
    printSeparator();
    cout << "Усього замовлень: " << st.journal.size
         << ", у черзі на ремонт: " << st.queue.size << '\n';
}
void menuAssign(State& st) {
    Order* o = dequeue(st.queue);
    if (o == nullptr) { cout << "Черга на ремонт порожня.\n"; return; }
    Master* m = st.current;
    st.current = m->next;
    o->status = Status::REPAIR;
    strcpy(o->master, m->name);
    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority
         << ") передано майстру " << m->name << ".\n";
    cout << "Несправність: " << o->problem << '\n';
    cout << "У черзі залишилось: " << st.queue.size << '\n';
}
OrderNode* askOrder(const State& st){
    char line[256];
    int id;
    cout << "Номер замовлення: ";
    if (!readLine(line, 256)) return nullptr;
    if (!parseInt(line, id)) { cout << "Помилка: номер замовлення має бути цілим числом.\n"; return nullptr; }
    OrderNode* node = findById(st.journal, id);
    if (node == nullptr) cout << "Замовлення №" << id << " не знайдено.\n";
    return node;
}
void menuFinish(State& st) {
    OrderNode* node = askOrder(st);
    if (node == nullptr) return;
    Order& o = node->data;
    if (o.status == Status::WAITING) {
        cout << "Замовлення №" << o.id << " ще не передано майстру.\n";
    } else if (o.status == Status::DONE) {
        cout << "Замовлення №" << o.id << " уже завершено.\n";
    } else {
        o.status = Status::DONE;
        Master* m = findMaster(st.current, o.master);
        m->done++;
        m->revenue = m->revenue + o.price;
        cout << "Ремонт замовлення №" << o.id << " завершено. Майстер " << m->name
             << ": виконано " << m->done << ", виручка " << m->revenue << " грн.\n";
    }
}

void menuDelete(State& st) {
    OrderNode* node = askOrder(st);
    if (node == nullptr) return;
    if (node->data.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return;
    }
    Order copy = node->data;
    removeFromQueue(st.queue, &node->data);
    removeNode(st.journal, node);
    pushAction(st.history, ActionKind::REMOVE, copy);
    cout << "Замовлення №" << copy.id << " видалено. У журналі: " << st.journal.size
         << ", у черзі: " << st.queue.size << ".\n";
}

void menuUndo(State& st) {
    ActionKind kind;
    Order o;
    if (!popAction(st.history, kind, o)) { cout << "Немає дій для скасування.\n"; return; }
    if (kind == ActionKind::ADD) {
        OrderNode* node = findById(st.journal, o.id);
        if (node != nullptr && node->data.status == Status::WAITING) {
            removeFromQueue(st.queue, &node->data);
            removeNode(st.journal, node);
            cout << "Скасовано додавання замовлення №" << o.id
                 << ": його вилучено з журналу і черги.\n";
        } else {
            cout << "Додавання замовлення №" << o.id
                 << " скасувати неможливо: його вже передано майстру.\n";
        }
    } else {
        OrderNode* node = appendOrder(st.journal, o);
        enqueue(st.queue, &node->data);
        cout << "Скасовано видалення замовлення №" << o.id
             << ": його повернуто в кінець журналу і в чергу.\n";
    }
}
bool goesBefore(const Order& a, const Order& b) {
    if (b.price < a.price) return true;
    if (a.price < b.price) return false;
    return a.id < b.id;
}
void menuReport(const State& st) {
    int n = st.journal.size;
    if (n == 0) { cout << "Журнал порожній.\n"; return; }

    Order** arr = new Order*[n];
    int k = 0;
    for (OrderNode* p = st.journal.head; p != nullptr; p = p->next) arr[k++] = &p->data;

    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (goesBefore(*arr[j + 1], *arr[j])) {
                Order* t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
            }

    cout << "Замовлення за вартістю:\n";
    for (int i = 0; i < n; i++)
        cout << "№" << arr[i]->id << ' ' << arr[i]->price << " грн "
             << statusName(arr[i]->status) << '\n';

    cout << "Різниця між найдорожчим і найдешевшим: "
         << arr[0]->price - arr[n - 1]->price << " грн\n";
    cout << "Виручка за завершеними ремонтами: " << revenue(st.journal.head) << " грн\n";
    delete[] arr;

    cout << "Майстри, починаючи з наступного в черзі:\n";
    const Master* m = st.current;
    do {
        cout << m->name << " виконано: " << m->done << ", виручка: " << m->revenue << " грн\n";
        m = m->next;
    } while (m != st.current);
}

void menuReverse(State& st) {
    if (st.journal.size == 0) { cout << "Журнал порожній.\n"; return; }
    reverseList(st.journal);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << st.journal.head->data.id
         << ", останнім №" << st.journal.tail->data.id << ".\n";
}

void printMenu() {
    cout << "\n===== Сервісний центр =====\n"
         << "1 - Додати замовлення\n"
         << "2 - Журнал замовлень\n"
         << "3 - Видати замовлення майстру\n"
         << "4 - Завершити ремонт\n"
         << "5 - Видалити замовлення\n"
         << "6 - Скасувати останню дію\n"
         << "7 - Звіт\n"
         << "8 - Розвернути журнал\n"
         << "0 - Вийти\n";
}

int main() {
    State st;
    char line[256];
    char names[5][24];
    int n;

    cout << "Кількість майстрів (від 1 до 5): ";
    if (!readLine(line, 256)) return 1;
    if (!parseInt(line, n) || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5.\n";
        return 1;
    }
    cout << "Імена майстрів через пробіл: ";
    if (!readLine(line, 256)) return 1;
    if (!parseMasterNames(line, n, names)) return 1;
    st.current = createMasters(names, n);
    while (true) {
        printMenu();
        cout << "Ваш вибір: ";
        if (!readLine(line, 256)) break;
        int choice;
        if (!parseInt(line, choice)) { cout << "Помилка: введіть номер пункту меню.\n"; continue; }
        if (choice == 0) break;
        switch (choice) {
            case 1: menuAdd(st); break;
            case 2: menuJournal(st); break;
            case 3: menuAssign(st); break;
            case 4: menuFinish(st); break;
            case 5: menuDelete(st); break;
            case 6: menuUndo(st); break;
            case 7: menuReport(st); break;
            case 8: menuReverse(st); break;
            default: cout << "Помилка: пункту " << choice << " немає в меню.\n";
        }
    }
    clearQueue(st.queue);
    clearList(st.journal);
    clearActions(st.history);
    freeMasters(st.current);
    return 0;
}
