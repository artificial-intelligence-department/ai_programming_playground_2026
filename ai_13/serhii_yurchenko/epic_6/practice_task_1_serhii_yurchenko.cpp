#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;

enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionType { ADD, REMOVE };

struct Money { long long hrn; int kop; };
long long cents(const Money& m) { return m.hrn * 100 + m.kop; }
Money money(long long value) { return {value / 100, static_cast<int>(value % 100)}; }
Money operator+(const Money& a, const Money& b) { return money(cents(a) + cents(b)); }
Money operator-(const Money& a, const Money& b) { return money(cents(a) - cents(b)); }
Money operator*(const Money& a, int count) { return money(cents(a) * count); }
bool operator<(const Money& a, const Money& b) { return cents(a) < cents(b); }
ostream& operator<<(ostream& out, const Money& m) {
    const char fill = out.fill('0');
    const auto flags = out.flags();
    out << right << m.hrn << '.' << setw(2) << m.kop;
    out.flags(flags);
    out.fill(fill);
    return out;
}

struct Date { int day, month, year; };
struct Client { char name[16]; char phone[11]; };
union DeviceInfo { int imei; char serial[12]; int inches; };
struct Order {
    int id;
    Client client;
    Date date;
    DeviceType type;
    DeviceInfo info;
    char problem[81];
    int priority;
    Money cost;
    Status status;
    char master[24];
};
struct OrderNode { Order order; OrderNode* prev; OrderNode* next; };
struct OrderList { OrderNode* head = nullptr; OrderNode* tail = nullptr; int size = 0; };
struct QNode { Order* order; QNode* next; };
struct Master { char name[24]; int completed; Money income; Master* next; };
struct Action { ActionType type; Order saved; Action* next; };
struct Number { Money value; Number* next; };
struct Center {
    OrderList journal;
    QNode* queue = nullptr;
    Master* nextMaster = nullptr;
    Action* history = nullptr;
    int waiting = 0;
    int nextId = 101;
};

bool readLine(const char* prompt, char* value, int capacity) {
    cout << prompt;
    if (cin.getline(value, capacity)) return true;
    if (cin.eof() || cin.bad()) return false;
    // Видаляємо залишок задовгого рядка, щоб він не став наступною командою.
    cin.clear();
    int symbol;
    do { symbol = cin.get(); } while (symbol != '\n' && symbol != char_traits<char>::eof());
    return false;
}

bool digits(const char* value, int length) {
    for (int i = 0; i < length; ++i) if (value[i] < '0' || value[i] > '9') return false;
    return true;
}

int decimal(const char* value, int length) {
    int result = 0;
    for (int i = 0; i < length; ++i) result = 10 * result + value[i] - '0';
    return result;
}

bool whole(const char* value, int& result) {
    int length = static_cast<int>(strlen(value));
    if (length < 1 || length > 10 || !digits(value, length)) return false;
    long long total = 0;
    for (int i = 0; i < length; ++i) total = total * 10 + value[i] - '0';
    if (total > 2147483647) return false;
    result = static_cast<int>(total);
    return true;
}

bool readInt(const char* prompt, int& value) {
    char line[128];
    return readLine(prompt, line, sizeof line) && whole(line, value);
}

bool letters(const char* value, int limit) {
    int n = static_cast<int>(strlen(value));
    if (n < 1 || n > limit) return false;
    for (int i = 0; i < n; ++i) {
        char c = value[i];
        if (!(c >= 'A' && c <= 'Z') && !(c >= 'a' && c <= 'z')) return false;
    }
    return true;
}

bool parseDate(const char* s, Date& date) {
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.') return false;
    if (!digits(s, 2) || !digits(s + 3, 2) || !digits(s + 6, 4)) return false;
    date = {decimal(s, 2), decimal(s + 3, 2), decimal(s + 6, 4)};
    if (date.year < 2000 || date.year > 2099 || date.month < 1 || date.month > 12) return false;
    const int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    int maxDay = days[date.month - 1];
    if (date.month == 2 && date.year % 4 == 0) ++maxDay;
    return date.day >= 1 && date.day <= maxDay;
}

const char* token(const char*& p, char* out, int limit) {
    while (isspace(static_cast<unsigned char>(*p))) ++p;
    if (!*p) return nullptr;
    int n = 0;
    while (*p && !isspace(static_cast<unsigned char>(*p))) {
        if (n < limit - 1) out[n++] = *p;
        else n = limit;
        ++p;
    }
    if (n == limit) {
        out[0] = '\0';
    } else out[n] = '\0';
    return out;
}

bool parseMoney(const char* s, Money& value) {
    const char* dot = strchr(s, '.');
    int wholeLength = static_cast<int>(strlen(s));
    int fraction = 0;
    if (dot) {
        wholeLength = static_cast<int>(dot - s);
        int n = static_cast<int>(strlen(dot + 1));
        if (n < 1 || n > 2 || !digits(dot + 1, n)) return false;
        fraction = decimal(dot + 1, n);
        if (n == 1) fraction *= 10;
    }
    if (wholeLength < 1 || wholeLength > 6 || !digits(s, wholeLength)) return false;
    value = {decimal(s, wholeLength), fraction};
    return cents(value) <= 10000000;
}

Money popNumber(Number*& top) {
    Number* node = top;
    Money value = node->value;
    top = node->next;
    delete node;
    return value;
}

bool evalRPN(const char* expr, Money& res) {
    char word[24];
    Number* top = nullptr;
    bool ok = true;
    while (ok && token(expr, word, sizeof word)) {
        Money value{};
        if (strlen(word) == 1 && strchr("+-*", word[0])) {
            if (!top || !top->next) { ok = false; break; }
            // Перший знятий операнд є правим, що важливо для віднімання.
            Money right = popNumber(top);
            Money left = popNumber(top);
            if (word[0] == '+') value = left + right;
            else if (word[0] == '-') {
                if (left < right) { ok = false; break; }
                value = left - right;
            } else {
                if (right.kop != 0 || right.hrn < 1 || right.hrn > 100) {
                    ok = false;
                    break;
                }
                value = left * static_cast<int>(right.hrn);
            }
            if (cents(value) > 10000000) { ok = false; break; }
        } else if (!parseMoney(word, value)) { ok = false; break; }
        top = new Number{value, top};
    }
    if (ok && top && !top->next && cents(top->value) > 0) res = top->value;
    else ok = false;
    while (top) popNumber(top);
    return ok;
}

OrderNode* findById(const OrderList& list, int id) {
    for (OrderNode* p = list.head; p; p = p->next) if (p->order.id == id) return p;
    return nullptr;
}

Order* append(OrderList& list, const Order& order) {
    OrderNode* node = new OrderNode{order, list.tail, nullptr};
    if (list.tail) list.tail->next = node;
    else list.head = node;
    list.tail = node;
    ++list.size;
    return &node->order;
}

void erase(OrderList& list, OrderNode* node) {
    if (node->prev) node->prev->next = node->next;
    else list.head = node->next;
    if (node->next) node->next->prev = node->prev;
    else list.tail = node->prev;
    --list.size;
    delete node;
}

void enqueue(Center& c, Order* order) {
    // Проходимо всі рівні пріоритети, зберігаючи FIFO всередині групи.
    QNode** link = &c.queue;
    while (*link && (*link)->order->priority >= order->priority) link = &(*link)->next;
    *link = new QNode{order, *link};
    ++c.waiting;
}

Order* removeQueue(Center& c, const Order* target) {
    QNode** link = &c.queue;
    while (*link && (*link)->order != target) link = &(*link)->next;
    if (!*link) return nullptr;
    QNode* node = *link;
    Order* order = node->order;
    *link = node->next;
    delete node;
    --c.waiting;
    return order;
}

void remember(Center& c, ActionType type, const Order& order) {
    c.history = new Action{type, order, c.history};
}

const char* statusName(Status status) {
    if (status == Status::WAITING) return "WAITING";
    if (status == Status::REPAIR) return "REPAIR";
    return "DONE";
}

ostream& operator<<(ostream& out, const Order& o) {
    char date[24], details[24], cost[32];
    snprintf(date, sizeof date, "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);
    snprintf(cost, sizeof cost, "%lld.%02d", o.cost.hrn, o.cost.kop);
    const char* type;
    if (o.type == DeviceType::PHONE) {
        type = "PHONE";
        snprintf(details, sizeof details, "IMEI %06d", o.info.imei);
    } else if (o.type == DeviceType::LAPTOP) {
        type = "LAPTOP";
        snprintf(details, sizeof details, "SN %s", o.info.serial);
    } else {
        type = "TV";
        snprintf(details, sizeof details, "%d inch", o.info.inches);
    }
    return out << "| " << right << setw(3) << o.id
        << " | " << left << setw(15) << o.client.name
        << " | " << setw(10) << o.client.phone << " | " << date
        << " | " << setw(6) << type << " | " << setw(14) << details
        << " | " << right << setw(2) << o.priority
        << " | " << left << setw(7) << statusName(o.status)
        << " | " << right << setw(9) << cost << " |";
}

bool readDevice(Order& order, char* line, int limit) {
    int type;
    if (!readInt("Тип пристрою (1–3): ", type) || type < 1 || type > 3) return false;
    order.type = static_cast<DeviceType>(type);
    if (order.type == DeviceType::PHONE) {
        if (!readLine("Останні 6 цифр IMEI: ", line, limit) ||
            strlen(line) != 6 || !digits(line, 6)) return false;
        order.info.imei = decimal(line, 6);
    } else if (order.type == DeviceType::LAPTOP) {
        if (!readLine("Серійний номер: ", line, limit)) return false;
        const auto n = strlen(line);
        if (n < 1 || n > 11) return false;
        for (unsigned i = 0; i < n; ++i) {
            char ch = line[i];
            if (!(ch >= 'A' && ch <= 'Z') && !(ch >= '0' && ch <= '9')) return false;
        }
        memcpy(order.info.serial, line, n + 1);
    } else {
        int inches;
        if (!readInt("Діагональ: ", inches) || inches < 19 || inches > 100) return false;
        order.info.inches = inches;
    }
    return true;
}

bool readOrder(Order& o) {
    char line[4096];
    if (!readLine("Ім'я клієнта: ", line, sizeof line) || !letters(line, 15)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return false;
    }
    strcpy(o.client.name, line);
    if (!readLine("Телефон (10 цифр): ", line, sizeof line) ||
        strlen(line) != 10 || line[0] != '0' || !digits(line, 10)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return false;
    }
    strcpy(o.client.phone, line);
    if (!readLine("Дата прийому (ДД.ММ.РРРР): ", line, sizeof line) || !parseDate(line, o.date)) {
        cout << "Помилка: некоректна дата.\n";
        return false;
    }
    if (!readDevice(o, line, sizeof line)) {
        cout << "Помилка: некоректні дані пристрою.\n";
        return false;
    }
    if (!readLine("Опис несправності: ", line, sizeof line) || !*line || strlen(line) > 80) {
        cout << "Помилка: опис має містити від 1 до 80 байтів.\n";
        return false;
    }
    strcpy(o.problem, line);
    if (!readInt("Пріоритет (1–3): ", o.priority) || o.priority < 1 || o.priority > 3) {
        cout << "Помилка: некоректний пріоритет.\n";
        return false;
    }
    if (!readLine("Вартість (ОПЗ): ", line, sizeof line) || !evalRPN(line, o.cost)) {
        cout << "Помилка: некоректний вираз вартості.\n";
        return false;
    }
    return true;
}

void addOrder(Center& c) {
    Order o{};
    if (!readOrder(o)) return;
    o.id = c.nextId++;
    o.status = Status::WAITING;
    enqueue(c, append(c.journal, o));
    remember(c, ActionType::ADD, o);
    cout << "Замовлення №" << o.id << " додано: вартість " << o.cost
         << " грн, у черзі на ремонт: " << c.waiting << ".\n";
}

void showJournal(const Center& c) {
    if (!c.journal.head) { cout << "Журнал порожній.\n"; return; }
    const char* line = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << line << "\n|  №  | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n"
         << line << '\n';
    for (const OrderNode* p = c.journal.head; p; p = p->next) cout << p->order << '\n';
    cout << line << "\nУсього замовлень: " << c.journal.size << ", у черзі на ремонт: " << c.waiting << '\n';
}

void assignOrder(Center& c) {
    if (!c.queue) { cout << "Черга на ремонт порожня.\n"; return; }
    Order* order = removeQueue(c, c.queue->order);
    order->status = Status::REPAIR;
    strcpy(order->master, c.nextMaster->name);
    c.nextMaster = c.nextMaster->next;
    cout << "Замовлення №" << order->id << " (пріоритет " << order->priority
         << ") передано майстру " << order->master << ".\nНесправність: "
         << order->problem << "\nУ черзі залишилось: " << c.waiting << '\n';
}

OrderNode* askOrder(const OrderList& journal) {
    int id;
    if (!readInt("Номер замовлення: ", id)) {
        cout << "Помилка: введіть цілий номер замовлення.\n";
        return nullptr;
    }
    OrderNode* node = findById(journal, id);
    if (!node) cout << "Замовлення не знайдено.\n";
    return node;
}

void finishOrder(Center& c) {
    OrderNode* node = askOrder(c.journal);
    if (!node) return;
    Order& o = node->order;
    if (o.status == Status::WAITING) { cout << "Замовлення ще не передано майстру.\n"; return; }
    if (o.status == Status::DONE) { cout << "Ремонт уже завершено.\n"; return; }
    Master* p = c.nextMaster;
    do {
        if (strcmp(p->name, o.master) == 0) {
            o.status = Status::DONE;
            ++p->completed;
            p->income = p->income + o.cost;
            cout << "Ремонт замовлення №" << o.id << " завершено. Майстер " << p->name
                 << ": виконано " << p->completed << ", виручка " << p->income << " грн.\n";
            return;
        }
        p = p->next;
    } while (p != c.nextMaster);
}

void deleteOrder(Center& c) {
    OrderNode* node = askOrder(c.journal);
    if (!node) return;
    if (node->order.status != Status::WAITING) { cout << "Видаляти можна лише замовлення в черзі.\n"; return; }
    const int id = node->order.id;
    remember(c, ActionType::REMOVE, node->order);
    removeQueue(c, &node->order);
    erase(c.journal, node);
    cout << "Замовлення №" << id << " видалено. У журналі: " << c.journal.size
         << ", у черзі: " << c.waiting << ".\n";
}

void undo(Center& c) {
    if (!c.history) { cout << "Немає дій для скасування.\n"; return; }
    const Action action = *c.history;
    delete c.history;
    c.history = action.next;
    if (action.type == ActionType::REMOVE) {
        enqueue(c, append(c.journal, action.saved));
        cout << "Скасовано видалення замовлення №" << action.saved.id << ".\n";
    } else {
        OrderNode* node = findById(c.journal, action.saved.id);
        if (!node || node->order.status != Status::WAITING) {
            cout << "Додавання замовлення №" << action.saved.id << " скасувати неможливо.\n";
            return;
        }
        removeQueue(c, &node->order);
        erase(c.journal, node);
        cout << "Скасовано додавання замовлення №" << action.saved.id << ".\n";
    }
}

Money revenue(const OrderNode* p) {
    if (!p) return {};
    if (p->order.status == Status::DONE) return p->order.cost + revenue(p->next);
    return revenue(p->next);
}

bool comesFirst(const Order* a, const Order* b) {
    if (b->cost < a->cost) return true;
    if (a->cost < b->cost) return false;
    return a->id < b->id;
}

void sortOrders(Order** rows, Order** buffer, int first, int last) {
    if (last - first < 2) return;
    const int middle = first + (last - first) / 2;
    sortOrders(rows, buffer, first, middle);
    sortOrders(rows, buffer, middle, last);
    int left = first, right = middle;
    for (int i = first; i < last; ++i) {
        if (right == last || (left < middle && comesFirst(rows[left], rows[right]))) buffer[i] = rows[left++];
        else buffer[i] = rows[right++];
    }
    for (int i = first; i < last; ++i) rows[i] = buffer[i];
}

void showReport(const Center& c) {
    const int n = c.journal.size;
    if (n == 0) cout << "Журнал порожній.\n";
    else {
        Order** rows = new Order*[n];
        Order** buffer = new Order*[n];
        int i = 0;
        for (OrderNode* p = c.journal.head; p; p = p->next) rows[i++] = &p->order;
        sortOrders(rows, buffer, 0, n);
        cout << "Замовлення за вартістю:\n";
        for (i = 0; i < n; ++i)
            cout << "  №" << rows[i]->id << "  " << rows[i]->cost << " грн  " << statusName(rows[i]->status) << '\n';
        cout << "Різниця між найдорожчим і найдешевшим: " << rows[0]->cost - rows[n - 1]->cost << " грн\n";
        delete[] buffer;
        delete[] rows;
    }
    cout << "Виручка за завершеними ремонтами: " << revenue(c.journal.head) << " грн\n";
    cout << "Майстри, починаючи з наступного в черзі:\n";
    const Master* p = c.nextMaster;
    do {
        cout << "  " << setw(23) << left << p->name << " виконано: " << p->completed
             << ", виручка: " << p->income << " грн\n";
        p = p->next;
    } while (p != c.nextMaster);
}

void reverseJournal(OrderList& journal) {
    if (!journal.head) { cout << "Журнал порожній.\n"; return; }
    for (OrderNode* p = journal.head; p;) {
        // Переходимо за старим next, збереженим ще до обміну.
        OrderNode* next = p->next;
        p->next = p->prev;
        p->prev = next;
        p = next;
    }
    OrderNode* head = journal.head;
    journal.head = journal.tail;
    journal.tail = head;
    cout << "Журнал розвернуто: першим іде замовлення №" << journal.head->order.id
         << ", останнім №" << journal.tail->order.id << ".\n";
}

bool readMasters(Center& c) {
    int count;
    char line[256];
    if (!readInt("Кількість майстрів (від 1 до 5): ", count) || count < 1 || count > 5 ||
        !readLine("Імена майстрів через пробіл: ", line, sizeof line)) return false;
    char names[5][24];
    const char* rest = line;
    for (int i = 0; i < count; ++i) {
        if (!token(rest, names[i], sizeof names[i]) || !letters(names[i], 23)) return false;
        for (int j = 0; j < i; ++j) if (strcmp(names[i], names[j]) == 0) return false;
    }
    char extra[24];
    if (token(rest, extra, sizeof extra)) return false;
    Master* tail = nullptr;
    for (int i = 0; i < count; ++i) {
        Master* node = new Master{};
        strcpy(node->name, names[i]);
        if (tail) tail->next = node;
        else c.nextMaster = node;
        tail = node;
    }
    tail->next = c.nextMaster;
    return true;
}

void clear(Center& c) {
    // Черга лише позичає адреси, тому її вузли видаляємо перед журналом.
    while (c.queue) removeQueue(c, c.queue->order);
    while (c.journal.head) erase(c.journal, c.journal.head);
    while (c.history) {
        Action* node = c.history;
        c.history = node->next;
        delete node;
    }
    if (c.nextMaster) {
        Master* first = c.nextMaster;
        Master* p = first->next;
        while (p != first) {
            Master* next = p->next;
            delete p;
            p = next;
        }
        delete first;
        c.nextMaster = nullptr;
    }
}

int main() {
    Center c;
    if (!readMasters(c)) { cout << "Помилка: некоректні дані майстрів.\n"; return 1; }
    for (;;) {
        cout << "\n1 Додати | 2 Журнал | 3 Видати | 4 Завершити | 5 Видалити | "
             << "6 Скасувати | 7 Звіт | 8 Розвернути | 0 Вийти\n";
        int option;
        if (!readInt("Ваш вибір: ", option)) {
            if (cin.eof() || cin.bad()) break;
            cout << "Помилка: введіть номер пункту меню.\n";
            continue;
        }
        switch (option) {
            case 1: addOrder(c); break;
            case 2: showJournal(c); break;
            case 3: assignOrder(c); break;
            case 4: finishOrder(c); break;
            case 5: deleteOrder(c); break;
            case 6: undo(c); break;
            case 7: showReport(c); break;
            case 8: reverseJournal(c.journal); break;
            case 0: clear(c); return 0;
            default: cout << "Помилка: пункту " << option << " немає в меню.\n";
        }
    }
    clear(c);
}
