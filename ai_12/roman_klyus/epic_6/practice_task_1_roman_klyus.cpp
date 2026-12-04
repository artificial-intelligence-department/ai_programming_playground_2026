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

int to_kop(const Money &m) {
    return m.hrn * 100 + m.kop;
}

Money from_kop(int k) {
    return {k / 100, k % 100};
}

Money operator+(const Money &a, const Money &b) {
    return from_kop(to_kop(a) + to_kop(b));
}

Money operator-(const Money &a, const Money &b) {
    return from_kop(to_kop(a) - to_kop(b));
}

Money operator*(const Money &m, const int &n) {
    return from_kop(to_kop(m) * n);
}

bool operator<(const Money &a, const Money &b) {
    return to_kop(a) < to_kop(b);
}

ostream& operator<<(ostream &out, const Money &m) {
    out << m.hrn << '.' << setw(2) << setfill('0') << m.kop << setfill(' ');
    return out;
}

enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionType { ADD, REMOVE };

struct Date { int day; int month; int year; };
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

struct OrderNode { Order order; OrderNode *prev; OrderNode *next; };
struct OrderList { OrderNode *head; OrderNode *tail; int size; };
struct QNode { Order *order; QNode *next; };
struct Master { char name[24]; int done; Money revenue; Master *next; };
struct Action { ActionType type; Order order; Action *next; };
struct NumNode {Money value; NumNode* next; };

const Money max_price {100000, 0};

bool is_all_digits(const char *s) {
    for (; *s; s++) 
        if (!isdigit((unsigned char)*s)) return false;
    return true;
}

bool len_symbols(const char *s, int min, int max) {
    int n = strlen(s);
    return (n >= min && n <= max);
}

bool is_word(const char *s, int max_symbols) {
    if (!len_symbols(s, 1, max_symbols)) return false;
    for (; *s; s++) 
        if (!isalpha((unsigned char)*s)) return false;
    return true;
}

bool is_phone_number(const char* s) {
    return len_symbols(s, 10, 10) && is_all_digits(s) && s[0] == '0';
}

bool is_imei(const char *s) {
    return len_symbols(s, 6, 6) && is_all_digits(s);
}

bool is_serial(const char *s) {
    if (!len_symbols(s, 1, 11)) return false;
    for (; *s; s++) 
        if (!(isupper((unsigned char)*s) || isdigit((unsigned char)*s))) return false;
    return true;
}

bool parse_int(const char *s, int min, int max, int &out) {
    out = 0;
    if (!(is_all_digits(s) && len_symbols(s, 1, 9))) return false;
    for (; *s; s++)
        out = out * 10 + (*s - '0');
    return out >= min && out <= max;
}

bool is_leap(int year) {
    if (year % 400 == 0) return true;
    return year % 4 == 0 && year % 100 != 0; 
}

int days_in_month(int month, int year) {
    int days_num[] {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (is_leap(year)) days_num[1] = 29;
    return days_num[month - 1];
}

bool parse_date(const char *s, Date &d) {
    if (!len_symbols(s, 10, 10) || s[2] != '.' || s[5] != '.') return false;
    char day[] {s[0], s[1], '\0'};
    char month[] {s[3], s[4], '\0'};
    char year[] {s[6], s[7], s[8], s[9], '\0'};
    int temp_day = 0, temp_month = 0, temp_year = 0;

    if (!parse_int(month, 1, 12, temp_month)) return false;
    if (!parse_int(year, 2000, 2099, temp_year)) return false;
    if (!parse_int(day, 1, days_in_month(temp_month, temp_year), temp_day)) return false;
    d.day = temp_day;
    d.month = temp_month;
    d.year = temp_year;
    return true;
}

bool parse_money(const char *s, Money &m) {
    const char *dot = strchr(s, '.');
    int hrn_len = dot ? dot - s : strlen(s);
    if (hrn_len > 6) return false;
    char hrn_str[7];
    strncpy(hrn_str, s, hrn_len);
    hrn_str[hrn_len] = '\0';

    Money res {0, 0};
    if (!parse_int(hrn_str, 0, 999999, res.hrn)) return false;
    if (dot) {
        const char *kop_str = dot + 1;
        if (!(len_symbols(kop_str, 1, 2) && parse_int(kop_str, 0, 99, res.kop))) return false;
        if (strlen(kop_str) == 1) res.kop *= 10;
    }
    m = res;
    return true;
}

void push_num(NumNode *&top, const Money &value) {
    NumNode* new_top = new NumNode {value, top};
    top = new_top;
}

bool pop_num(NumNode *&top, Money &out) {
    if (top == nullptr) return false;
    out = top -> value;
    NumNode* old_top = top;
    top = top -> next;

    delete old_top;
    return true;
}

void free_stack(NumNode *&top) {
    while (top != nullptr) {
        NumNode* old_top = top;
        top = top -> next;
        delete old_top;
    }
}

int stack_size(const NumNode *top) {
    int n {0};
    for (; top; top = top -> next) n++;
    return n;
}

bool fail(NumNode *&top, const char *before, const char *token = "", const char *after = "") {
    cout << "Помилка у виразі: " << before << token << after << endl;
    free_stack(top);
    return false;
}

bool apply_operation(NumNode *&top, const char *op) {
    Money left, right, result {0, 0};

    if (!pop_num(top, right) || !pop_num(top, left))
        return fail(top, "для операції «", op, "» бракує чисел.");
    
    switch (op[0]) {
        case '+':
            result = left + right;
            break;
        case '-':
            if (left < right) return fail(top, "проміжний результат від'ємний.");
            result = left - right;
            break;
        case '*':
            if (right.kop != 0 || right.hrn < 1 || right.hrn > 100)
                return fail(top, "множник має бути цілим числом від 1 до 100.");
            result = left * right.hrn;
            break;
    }
    if (max_price < result) return fail(top, "сума перевищує 100000.00 грн.");
    push_num(top, result);
    return true;
}

bool eval_rpn(const char *expr, Money &res) {
    char buf[256];
    if (strlen(expr) >= sizeof(buf)) {
        cout << "Помилка у виразі: вираз задовгий." << endl;
        return false;
    }
    strcpy(buf, expr);

    NumNode *top = nullptr;
    int tokens {0};
    for (char *tok = strtok(buf, " "); tok; tok = strtok(nullptr, " ")) {
        tokens++;
        Money value;
        if (strlen(tok) == 1 && strchr("+-*", tok[0])) {
            if (!apply_operation(top, tok)) return false;
        } else if (parse_money(tok, value)) {
            if (max_price < value) return fail(top, "сума перевищує 100000.00 грн.");
            push_num(top, value);
        } else {
            return fail(top, "«", tok, "» не є числом або операцією.");
        }
    }
    if (tokens == 0) return fail(top, "порожній вираз.");

    int count = stack_size(top);
    if (count != 1) {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << count << ", а має бути одне." << endl;
        free_stack(top);
        return false;
    }
    Money result;
    pop_num(top, result);
    if (to_kop(result) == 0) return fail(top, "вартість не може бути нульовою.");
    res = result;
    return true;
}

OrderNode* add_to_end(OrderList &list, const Order &order) {
    OrderNode* node = new OrderNode {order, list.tail, nullptr};
    if (list.tail) list.tail -> next = node;
    else list.head = node;
    list.tail = node;
    list.size++;
    return node;
}

OrderNode *find_by_id(const OrderList &list, int id) {
    for (OrderNode *p = list.head; p; p = p->next)
        if (p->order.id == id) return p;
    return nullptr;
}

void remove_node(OrderList &list, OrderNode *node) {
    if (node->prev) node->prev->next = node->next;
    else list.head = node->next;
    if (node->next) node->next->prev = node->prev;
    else list.tail = node->prev;
    delete node;
    list.size--;
}

void reverse_list(OrderList &list) {
    for (OrderNode *p = list.head; p; p = p->prev) {
        OrderNode *tmp = p->next;
        p->next = p->prev;
        p->prev = tmp;
    }
    OrderNode *tmp = list.head;
    list.head = list.tail;
    list.tail = tmp;
}

void free_list(OrderList &list) {
    while (list.head) remove_node(list, list.head);
}

const char *type_name(DeviceType t) {
    switch (t) {
        case DeviceType::PHONE: return "PHONE";
        case DeviceType::LAPTOP: return "LAPTOP";
        case DeviceType::TV: return "TV";
    }
    return "";
}

const char *status_name(Status s) {
    switch (s) {
        case Status::WAITING: return "WAITING";
        case Status::REPAIR: return "REPAIR";
        case Status::DONE: return "DONE";
    }
    return "";
}

void format_money(const Money &m, char *text) {
    sprintf(text, "%d.%02d", m.hrn, m.kop);
}

ostream &operator<<(ostream &os, const Order &o) {
    char details[24], cost[16], row[160];
    if (o.type == DeviceType::PHONE) sprintf(details, "IMEI %06d", o.info.imei);
    else if (o.type == DeviceType::LAPTOP) sprintf(details, "SN %s", o.info.serial);
    else sprintf(details, "%d inch", o.info.inches);
    format_money(o.cost, cost);
    sprintf(row, "| %3d | %-15s | %-10s | %02d.%02d.%04d | %-6s | %-14s | %2d | %-7s | %9s |",
            o.id, o.client.name, o.client.phone, o.date.day, o.date.month, o.date.year,
            type_name(o.type), details, o.priority, status_name(o.status), cost);
    return os << row;
}


struct Center {
    OrderList journal {nullptr, nullptr, 0};
    QNode *queue {nullptr};
    Master *masters {nullptr};
    Master *next_master {nullptr};
    Action *actions {nullptr};
    int next_id {101};
};

// ======================================================================
// ЧЕРГА НА РЕМОНТ
// ======================================================================

void enqueue(QNode *&head, Order *order) {
    QNode *node = new QNode {order, nullptr};
    if (!head || head->order->priority < order->priority) {
        node->next = head;
        head = node;
        return;
    }
    QNode *p = head;
    while (p->next && p->next->order->priority >= order->priority) p = p->next;
    node->next = p->next;
    p->next = node;
}

Order *dequeue(QNode *&head) {
    if (!head) return nullptr;
    QNode *old = head;
    Order *order = old->order;
    head = head->next;
    delete old;
    return order;
}

void queue_remove(QNode *&head, const Order *order) {
    QNode *prev = nullptr;
    for (QNode *p = head; p; prev = p, p = p->next) {
        if (p->order != order) continue;
        if (prev) prev->next = p->next;
        else head = p->next;
        delete p;
        return;
    }
}

int queue_size(const QNode *head) {
    int n {0};
    for (; head; head = head->next) n++;
    return n;
}

void free_queue(QNode *&head) {
    while (head) dequeue(head);
}

// ======================================================================
// СТЕК ДІЙ
// ======================================================================

void push_action(Action *&top, ActionType type, const Order &order) {
    top = new Action {type, order, top};
}

bool pop_action(Action *&top, Action &out) {
    if (!top) return false;
    Action *old = top;
    out = *old;
    top = top->next;
    delete old;
    return true;
}

void free_actions(Action *&top) {
    Action tmp;
    while (pop_action(top, tmp));
}

// ======================================================================
// МАЙСТРИ
// ======================================================================

Master *find_master(const Center &c, const char *name) {
    Master *m = c.masters;
    do {
        if (strcmp(m->name, name) == 0) return m;
        m = m->next;
    } while (m != c.masters);
    return nullptr;
}

void free_masters(Center &c) {
    if (!c.masters) return;
    Master *m = c.masters->next;
    while (m != c.masters) {
        Master *old = m;
        m = m->next;
        delete old;
    }
    delete c.masters;
    c.masters = c.next_master = nullptr;
}

// ======================================================================
// ВВІД
// ======================================================================

bool invalid_input(char *text, int max_symbols) {
    cin.getline(text, max_symbols + 1);
    if (!cin.fail()) return false;
    if (!cin.eof()) {
        cin.clear();
        cin.ignore(100000, '\n');
    }
    text[0] = '\0';
    return true;
}

void ask(const char *prompt, char *text, int max_symbols) {
    printf("%s: ", prompt);
    invalid_input(text, max_symbols);
}

bool read_int(const char *prompt, int min, int max, int &out) {
    char line[100];
    ask(prompt, line, 99);
    return parse_int(line, min, max, out);
}

bool read_masters(Center &c) {
    int n;
    if (!read_int("Кількість майстрів (від 1 до 5)", 1, 5, n)) {
        printf("Помилка: кількість майстрів має бути цілим числом від 1 до 5.\n");
        return false;
    }

    char line[128], names[5][24];
    ask("Імена майстрів через пробіл", line, 127);

    int count {0};
    bool words_ok = true;
    for (char *w = strtok(line, " "); w; w = strtok(nullptr, " "), count++) {
        if (count < 5 && is_word(w, 23)) strcpy(names[count], w);
        else words_ok = false;
    }
    if (!words_ok || count != n) {
        printf("Помилка: кількість імен має дорівнювати %d, кожне ім'я з латинських літер, до 23 символів.\n", n);
        return false;
    }

    for (int i {0}; i < n; i++) {
        for (int j {i + 1}; j < n; j++) {
            if (strcmp(names[i], names[j]) == 0) {
                printf("Помилка: імена майстрів не повинні повторюватися.\n");
                return false;
            }
        }
    }

    Master *last = nullptr;
    for (int i {0}; i < n; i++) {
        Master *m = new Master {{}, 0, {0, 0}, nullptr};
        strcpy(m->name, names[i]);
        if (last) last->next = m;
        else c.masters = m;
        last = m;
    }
    last->next = c.masters;
    c.next_master = c.masters;
    return true;
}

bool read_menu_choice(int &choice) {
    char line[100];
    if (invalid_input(line, 99) && cin.eof()) {
        choice = 0;
        cout << "EOF" << endl;
        return true;
    }
    if (!parse_int(line, 0, 999999, choice)) {
        printf("Помилка: введіть номер пункту меню.\n");
        return false;
    }
    if (choice > 8) {
        printf("Помилка: пункту %d немає в меню.\n", choice);
        return false;
    }
    return true;
}

// ======================================================================
// ДОДАВАННЯ ЗАМОВЛЕННЯ
// ======================================================================

bool read_client(Client &client) {
    ask("Ім'я клієнта", client.name, 15);
    if (!is_word(client.name, 15)) {
        printf("Помилка: ім'я має містити від 1 до 15 латинських літер.\n");
        return false;
    }
    ask("Телефон (10 цифр)", client.phone, 10);
    if (!is_phone_number(client.phone)) {
        printf("Помилка: телефон має складатися з 10 цифр і починатися з 0.\n");
        return false;
    }
    return true;
}

bool read_date(Date &date) {
    char line[11];
    ask("Дата прийому (ДД.ММ.РРРР)", line, 10);
    if (!parse_date(line, date)) {
        printf("Помилка: некоректна дата.\n");
        return false;
    }
    return true;
}

bool read_device(Order &o) {
    int type;
    if (!read_int("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор)", 1, 3, type)) {
        printf("Помилка: тип пристрою має бути 1, 2 або 3.\n");
        return false;
    }
    o.type = (DeviceType)type;

    if (o.type == DeviceType::PHONE) {
        char imei[7];
        ask("Останні 6 цифр IMEI", imei, 6);
        if (!is_imei(imei)) {
            printf("Помилка: потрібно рівно 6 цифр.\n");
            return false;
        }
        parse_int(imei, 0, 999999, o.info.imei);
    } else if (o.type == DeviceType::LAPTOP) {
        ask("Серійний номер", o.info.serial, 11);
        if (!is_serial(o.info.serial)) {
            printf("Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр.\n");
            return false;
        }
    } else if (!read_int("Діагональ у дюймах (від 19 до 100)", 19, 100, o.info.inches)) {
        printf("Помилка: діагональ має бути цілим числом від 19 до 100.\n");
        return false;
    }
    return true;
}

bool read_problem(char *problem) {
    ask("Опис несправності", problem, 80);
    if (problem[0] == '\0') {
        printf("Помилка: опис має містити від 1 до 80 байтів.\n");
        return false;
    }
    return true;
}

bool read_priority(int &priority) {
    if (!read_int("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий)", 1, 3, priority)) {
        printf("Помилка: пріоритет має бути 1, 2 або 3.\n");
        return false;
    }
    return true;
}

bool read_price(Money &cost) {
    char line[256];
    ask("Вартість (обернений польський запис)", line, 255);
    return eval_rpn(line, cost);
}

void insert_order(Center &c, const Order &order) {
    OrderNode *node = add_to_end(c.journal, order);
    enqueue(c.queue, &node->order);
}

void erase_order(Center &c, OrderNode *node) {
    queue_remove(c.queue, &node->order);
    remove_node(c.journal, node);
}

void add_order(Center &c) {
    Order o {};
    bool ok = read_client(o.client) && read_date(o.date) && read_device(o)
           && read_problem(o.problem) && read_priority(o.priority) && read_price(o.cost);
    if (!ok) return;

    o.id = c.next_id++;
    o.status = Status::WAITING;
    insert_order(c, o);
    push_action(c.actions, ActionType::ADD, o);
    cout << "Замовлення №" << o.id << " додано: вартість " << o.cost
         << " грн, у черзі на ремонт: " << queue_size(c.queue) << "." << endl;
}

// ======================================================================
// ЖУРНАЛ
// ======================================================================

void show_journal(const Center &c) {
    if (!c.journal.head) {
        printf("Журнал порожній.\n");
        return;
    }
    const char *border = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    printf("%s\n", border);
    printf("|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n");
    printf("%s\n", border);
    for (const OrderNode *p = c.journal.head; p; p = p->next) cout << p->order << endl;
    printf("%s\n", border);
    printf("Усього замовлень: %d, у черзі на ремонт: %d\n", c.journal.size, queue_size(c.queue));
}

// ======================================================================
// ВИДАЧА І ЗАВЕРШЕННЯ
// ======================================================================

void assign_order(Center &c) {
    Order *o = dequeue(c.queue);
    if (!o) {
        printf("Черга на ремонт порожня.\n");
        return;
    }
    Master *m = c.next_master;
    o->status = Status::REPAIR;
    strcpy(o->master, m->name);
    c.next_master = m->next;

    printf("Замовлення №%d (пріоритет %d) передано майстру %s.\n", o->id, o->priority, m->name);
    printf("Несправність: %s\n", o->problem);
    printf("У черзі залишилось: %d\n", queue_size(c.queue));
}

OrderNode *read_order(const Center &c) {
    int id;
    if (!read_int("Номер замовлення", 0, 999999999, id)) {
        printf("Помилка: номер замовлення має бути цілим числом.\n");
        return nullptr;
    }
    OrderNode *node = find_by_id(c.journal, id);
    if (!node) printf("Замовлення №%d не знайдено.\n", id);
    return node;
}

void finish_repair(Center &c) {
    OrderNode *node = read_order(c);
    if (!node) return;

    Order &o = node->order;
    if (o.status == Status::WAITING) {
        printf("Замовлення №%d ще не передано майстру.\n", o.id);
        return;
    }
    if (o.status == Status::DONE) {
        printf("Замовлення №%d уже завершено.\n", o.id);
        return;
    }

    o.status = Status::DONE;
    Master *m = find_master(c, o.master);
    m->done++;
    m->revenue = m->revenue + o.cost;
    cout << "Ремонт замовлення №" << o.id << " завершено. Майстер " << m->name
         << ": виконано " << m->done << ", виручка " << m->revenue << " грн." << endl;
}

// ======================================================================
// ВИДАЛЕННЯ І СКАСУВАННЯ
// ======================================================================

void delete_order(Center &c) {
    OrderNode *node = read_order(c);
    if (!node) return;

    if (node->order.status != Status::WAITING) {
        printf("Видалити можна лише замовлення, яке очікує в черзі.\n");
        return;
    }
    int id = node->order.id;
    push_action(c.actions, ActionType::REMOVE, node->order);
    erase_order(c, node);
    printf("Замовлення №%d видалено. У журналі: %d, у черзі: %d.\n", id, c.journal.size, queue_size(c.queue));
}

void undo_last(Center &c) {
    Action a;
    if (!pop_action(c.actions, a)) {
        printf("Немає дій для скасування.\n");
        return;
    }
    int id = a.order.id;

    if (a.type == ActionType::REMOVE) {
        insert_order(c, a.order);
        printf("Скасовано видалення замовлення №%d: його повернуто в кінець журналу і в чергу.\n", id);
        return;
    }

    OrderNode *node = find_by_id(c.journal, id);
    if (node && node->order.status == Status::WAITING) {
        erase_order(c, node);
        printf("Скасовано додавання замовлення №%d: його вилучено з журналу і з черги.\n", id);
    } else {
        printf("Додавання замовлення №%d скасувати неможливо: його вже передано майстру.\n", id);
    }
}

// ======================================================================
// ЗВІТ
// ======================================================================

bool must_swap(const Order *a, const Order *b) {
    if (a->cost < b->cost) return true;
    if (b->cost < a->cost) return false;
    return a->id > b->id;
}

void sort_orders(Order **orders, int n) {
    for (int i {0}; i < n - 1; i++) {
        for (int j {0}; j < n - 1 - i; j++) {
            if (must_swap(orders[j], orders[j + 1])) {
                Order *tmp = orders[j];
                orders[j] = orders[j + 1];
                orders[j + 1] = tmp;
            }
        }
    }
}

Money revenue(const OrderNode *p) {
    if (!p) return {0, 0};
    Money rest = revenue(p->next);
    return p->order.status == Status::DONE ? p->order.cost + rest : rest;
}

void show_report(Center &c) {
    if (!c.journal.head) {
        printf("Журнал порожній.\n");
        return;
    }

    int n = c.journal.size;
    Order **sorted = new Order*[n];
    int i {0};
    for (OrderNode *p = c.journal.head; p; p = p->next) sorted[i++] = &p->order;
    sort_orders(sorted, n);

    printf("Замовлення за вартістю:\n");
    for (int k {0}; k < n; k++) {
        char cost[16];
        format_money(sorted[k]->cost, cost);
        printf("  №%d %10s грн  %s\n", sorted[k]->id, cost, status_name(sorted[k]->status));
    }
    cout << "Різниця між найдорожчим і найдешевшим: " << sorted[0]->cost - sorted[n - 1]->cost << " грн" << endl;
    cout << "Виручка за завершеними ремонтами: " << revenue(c.journal.head) << " грн" << endl;
    delete[] sorted;

    printf("Майстри, починаючи з наступного в черзі:\n");
    const Master *m = c.next_master;
    do {
        printf("  %-12s виконано: %d, виручка: ", m->name, m->done);
        cout << m->revenue << " грн" << endl;
        m = m->next;
    } while (m != c.next_master);
}

void reverse_journal(Center &c) {
    if (!c.journal.head) {
        printf("Журнал порожній.\n");
        return;
    }
    reverse_list(c.journal);
    printf("Журнал розвернуто: тепер першим іде замовлення №%d, останнім №%d.\n",
           c.journal.head->order.id, c.journal.tail->order.id);
}

// ======================================================================
// МЕНЮ
// ======================================================================

void print_menu() {
    printf("==============Меню==============\n");
    printf("1 - Додати замовлення\n");
    printf("2 - Журнал замовлень\n");
    printf("3 - Видати замовлення майстру\n");
    printf("4 - Завершити ремонт\n");
    printf("5 - Видалити замовлення\n");
    printf("6 - Скасувати останню дію\n");
    printf("7 - Звіт\n");
    printf("8 - Розвернути журнал\n");
    printf("0 - Вийти\n");
    printf("================================\n");
}

void run_menu(Center &c) {
    int choice {-1};
    do {
        print_menu();
        printf("Ваш вибір: ");
        if (!read_menu_choice(choice)) {
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1: add_order(c);         break;
            case 2: show_journal(c);      break;
            case 3: assign_order(c);      break;
            case 4: finish_repair(c);     break;
            case 5: delete_order(c);      break;
            case 6: undo_last(c);         break;
            case 7: show_report(c);       break;
            case 8: reverse_journal(c);   break;
            case 0: printf("Роботу програми завершено.\n"); break;
        }
    } while (choice != 0);
}

void free_all(Center &c) {
    free_list(c.journal);
    free_queue(c.queue);
    free_actions(c.actions);
    free_masters(c);
}

int main() {
    Center c;
    if (!read_masters(c)) return 1;

    run_menu(c);
    free_all(c);
}