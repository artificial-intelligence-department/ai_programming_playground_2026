#include <iostream>
#include <iomanip>
#include <cstring>
#include <cctype>
#include <cstdio>
using namespace std;

int d = 101;

enum class DeviceType { PHONE = 1, LAPTOP, TV};
enum class Status {WAITING, REPAIR, DONE};
struct Money {int hrn; 
    int kop;
};
struct Date {int day; 
    int month; 
    int year;
};
struct Client {
    char cname[16]; 
    char phone[11];
};
union DeviceInfo { int imei; 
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
    int prio; 
    Money price; 
    Status status; 
    char mname[24];
};

struct OrderNode {
    Order order;
    OrderNode *prev, *next;
};
struct OrderList { OrderNode *head = nullptr, *tail = nullptr; int size = 0;};

struct QNode {
    Order *order;
    QNode *next;
};
QNode *head = nullptr;

void enqueue(QNode *&head, Order *j) {
    QNode* newNode = new QNode{j, nullptr};
    if (!head || j->prio > head->order->prio) {
        newNode->next = head;   
        head = newNode;   
        return;
    }
    QNode *p = head;
    while (p->next && p->next->order->prio >= j->prio)
    p = p->next;
    newNode->next = p->next;   
    p->next = newNode;
}

struct Master {
    char name[24]; 
    int repairs; 
    Money s; 
    Master *next;
};

void addOrder(OrderList &journal, Order newO)
{
    OrderNode *newNode = new OrderNode();
    newNode->order = newO;
    newNode->next = nullptr;
    newNode->prev = nullptr;
    if(journal.head == nullptr)
    {
        journal.head = newNode;
        journal.tail = newNode;
    }
    else
    {
        journal.tail->next = newNode;
        newNode->prev = journal.tail;
        journal.tail = newNode;
    }
    journal.size++;
}

istream& operator>>(istream &is, DeviceType &type) {
    int x;
    is >> x;
    type = static_cast<DeviceType>(x);
    return is;
}

const int maxk = 10000000;

struct Node {
int value;
Node *next;
};

void push(Node *&top, int value)
{
    Node *n = new Node;
    n->value = value;
    n->next = top;
    top = n;
}

int pop(Node *&top)
{
    Node *n = top;
    int value = n->value;
    top = n->next;
    delete n;
    return value;
}

int countN(Node *top)
{
    int c = 0;
    while(top != nullptr)
    {
        c++;
        top = top->next;
    }
    return c;
}

void clear(Node *&top)
{
    while(top != nullptr)
    pop(top);
}

bool fail(Node *&top, const char *p1, const char *p2 = "", const char *p3 = "")
{
    cout << "Помилка у виразі: " << p1 << p2 << p3 << endl;
    clear(top);
    return false;
}

int num(const char *t, int &kop)
{
    int i = 0;
    int digits = 0;
    long long hrn = 0;
    while(t[i]  >= '0' && t[i] <= '9')
    {
        hrn = hrn * 10 + (t[i] - '0');
        digits++;
        i++;
    }
    if(digits == 0) return 1;
    int frac = 0;
    if(t[i] == '.')
    {
        i++;
        int fracdigits = 0;
        while(t[i] >= '0' && t[i] <= '9' && fracdigits < 2)
        {
            frac = frac * 10 + (t[i] - '0');
            fracdigits++;
            i++;
        }
        if(fracdigits == 0) return 1;
        if(fracdigits == 1) frac *= 10;
    }
    if(t[i] != '\0') return 1;
    if(digits > 6) return 2;
    kop = (int)hrn * 100 + frac;
    if(kop > maxk) return 2;
    return 0;
}

bool evalRPN(const char *expr, Money &res)
{
    Node *top = nullptr;
    int token = 0;
    int i = 0;
    while(expr[i] != '\0')
    {
        if(expr[i] == ' ')
        {
            i++;
            continue;
        }
        char tok[64];
        int len = 0;
        while(expr[i] != '\0' && expr[i] != ' ')
        {
            if(len < 63)
            tok[len++] = expr[i];
            i++;
        }
        tok[len] = '\0';
        token++;
        bool o = (len == 1 && (tok[0] == '+' || tok[0] == '-' || tok[0] == '*'));
        if(!o)
        {
            int kop = 0;
            int r = num(tok, kop);
            if(r == 1) 
            return fail(top, "\"", tok, "\" не є числом або операцією.");
            if(r == 2) 
            return fail(top, "число перевищує 100000.00 грн.");
            push(top, kop);
        }
        else
        {
            if(countN(top) < 2)
            return fail(top, "для операції \"", tok, "\" бракує чисел.");
            int b = pop(top);
            int a = pop(top);
            int result = 0;
            if(tok[0] == '+')
            result = a + b;
            else if(tok[0] == '-')
            {
                result = a - b;
                if(result < 0) 
                return fail(top, "проміжний результат від'ємний.");
            }
            else
            {
                if(b % 100 != 0 || b / 100 < 1 || b / 100 > 100)
                return fail(top, "множник має бути цілим числом від 1 до 100.");
                result = a * (b / 100);
            }
            if(result > maxk)
            return fail(top, "проміжний результат перевищує 100000.00 грн.");
            push(top, result);
        }
    }
    if(token == 0)
    return fail(top, "порожній вираз.");
    int left = countN(top);
    if(left != 1)
    {
        cout << "Помилка у виразі: у стеку залишилося чисел: " << left << endl;
        clear(top);
        return false;
    }
    int total = pop(top);
    if(total == 0)
    return fail(top, "кінцевий результат 0.00.");
    res.hrn = total / 100;
    res.kop = total % 100;
    return true;
}

enum class ActionType {ADD, REMOVE};

struct Action {
    ActionType type;
    Order order;
    Action *next;
};

struct ActionStack {
    Action *top = nullptr;
    int size = 0;
};

void pushA(ActionStack &st, ActionType type, const Order &o)
{
    Action *a = new Action;
    a->type = type;
    a->order = o;
    a->next = st.top;
    st.top = a;
    st.size++;
}

bool popA(ActionStack &st, Action &out)
{
    if(st.top == nullptr)
    return false;
    Action *a = st.top;
    out = *a;
    out.next = nullptr;
    st.top = a->next;
    delete a;
    st.size--;
    return true;
}

void clearA(ActionStack &st)
{
    Action tmp;
    while(popA(st, tmp)) {}
}

ostream &operator<<(ostream &os, const Money &m)
{
    os << m.hrn << ".";
    if(m.kop < 10) os << 0;
    os << m.kop;
    return os;
}

ostream &operator<<(ostream &os, const Order &o)
{
    char det[32];
    if(o.type == DeviceType::PHONE)
    sprintf(det, "IMEI %06d", o.info.imei);
    else if(o.type == DeviceType::LAPTOP)
    sprintf(det, "SN %s", o.info.serial);
    else
    sprintf(det, "%d inch", o.info.inches);

    char money[32];
    sprintf(money, "%d.%02d", o.price.hrn, o.price.kop);

    char date[16];
    sprintf(date, "%02d.%02d.%4d", o.date.day, o.date.month, o.date.year);

    const char *type;
    if(o.type == DeviceType::PHONE)
    type = "PHONE";
    else if(o.type == DeviceType::LAPTOP)
    type = "LAPTOP";
    else if(o.type == DeviceType::TV)
    type = "TV";

    const char *st;
    if(o.status == Status::WAITING)
    st = "WAITING";
    else if(o.status == Status::REPAIR)
    st = "REPAIR";
    else if(o.status == Status::DONE)
    st = "DONE";

    os << "| " << setw(3) << o.id << " | " << left << setw(15) << o.client.cname << " | " << setw(10) << o.client.phone
       << " | " << date << " | " << setw(6) << type << " | " << setw(12) << det << " | " << setw(2) << o.prio << " | " << setw(7) << st
       << " | " << right << setw(9) << money << " |";
    return os;
}

int countQueue(QNode *q)
{
    int c = 0;
    while(q != nullptr)
    {
        c++;
        q = q->next;
    }
    return c;
}

Money operator+(const Money &a, const Money &b)
{
    Money r;
    r.hrn = a.hrn + b.hrn;
    r.kop = a.kop + b.kop;
    if(r.kop >= 100)
    {
        r.hrn++;
        r.kop -= 100;
    }
    return r;
}

OrderNode *findById(const OrderList &list, int id)
{
    for(OrderNode *p = list.head; p != nullptr; p = p->next)
    {
        if(p->order.id == id)
        return p;
    }
    return nullptr;
}

Master *findMaster(Master *headM, const char *name)
{
    Master *p = headM;
    do
    {
        if(strcmp(p->name, name) == 0)
        return p;
        p = p->next;
    }
    while(p != headM);
    return nullptr;
}

bool readid(int &id)
{
    cin >> id;
    if(cin.fail() || id < 1)
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Номер замовлення має бути цілим числом!" << endl;
        return false;
    }
    cin.ignore();
    return true;
}

void removeFromQueue(QNode *&head, Order *o)
{
    QNode *prev = nullptr;
    QNode *cur = head;
    while(cur != nullptr && cur->order != o)
    {
        prev = cur;
        cur = cur->next;
    }
    if(cur == nullptr)
    return;
    if(prev != nullptr)
    prev->next = cur->next;
    else
    head = cur->next;
    delete cur;
}

void removeNode(OrderList &list, OrderNode *node)
{
    if(node->prev != nullptr)
    node->prev->next = node->next;
    else
    list.head = node->next;
    if(node->next != nullptr)
    node->next->prev = node->prev;
    else
    list.tail = node->prev;

    delete node;
    list.size--;
}

int toKop(const Money &m)
{
    return m.hrn * 100 + m.kop;
}

Money operator-(const Money &a, const Money &b)
{
    int t = toKop(a) - toKop(b);
    Money r;
    r.hrn = t / 100;
    r.kop = t % 100;
    return r;
}

Money revenue(const OrderNode *p)
{
    if(p == nullptr)
    {
        Money z ={0, 0};
        return z;
    }
    Money r = revenue(p->next);
    if(p->order.status == Status::DONE)
    return r + p->order.price;
    return r;
}

const char *statusName(Status s)
{
    if(s == Status::WAITING) return "WAITING";
    if(s == Status::REPAIR) return "REPAIR";
    return "DONE";
}

void freeJournal(OrderList &l)
{
    OrderNode *p = l.head;
    while(p != nullptr)
    {
        OrderNode *nextNode = p->next;
        delete p;
        p = nextNode;
    }
    l.head = nullptr;
    l.tail = nullptr;
    l.size = 0;
}

void freeQueue(QNode *&q)
{
    while(q != nullptr)
    {
        QNode *nextNode = q->next;
        delete q;
        q = nextNode;
    }
}

void freeMasters(Master *&h)
{
    if(h == nullptr) return;
    Master *p = h->next;
    while(p != h)
    {
        Master *nextNode = p->next;
        delete p;
        p = nextNode;
    }
    delete h;
    h = nullptr;
}

void case1(OrderList &journal, QNode *&head, ActionStack &actions)
{
    Order newO;
    cout << "Ім'я клієнта: ";
    cin >> newO.client.cname;
    if(strlen(newO.client.cname) < 1 || strlen(newO.client.cname) > 15)
    {
        cout << "Довжина імені клієнта має бути від 1 до 15 символів!" << endl;
        return;
    }
    bool ok = true;
    for(size_t i = 0; i < strlen(newO.client.cname); i++)
    {
        if(!isalpha(newO.client.cname[i]))
        ok = false;
    }
    if(!ok)
    {
        cout << "Ім'я клієнта може містити лише латинські літери!" << endl;
        return;
    }
    cout << "Телефон (10 цифр): ";
    cin >> newO.client.phone;
    if(strlen(newO.client.phone) != 10 || newO.client.phone[0] != '0')
    {
        cout << "Довжина номеру має бути 10 цифр, перша 0!" << endl;
        return;
    }
    for(size_t i = 0; i < strlen(newO.client.phone); i++)
    {
        if(!isdigit(newO.client.phone[i]))
        ok = false;
    }
    if(!ok)
    {
        cout << "Номер клієнта має складатися лише з цифр!" << endl;
        return;
    }
    cout << "Дата прийому (ДД.ММ.РРРР): ";
    char date[11];
    cin >> date;
    bool correct = true;
    if(strlen(date) != 10 || date[2] != '.' || date[5] != '.')
    correct = false;
    newO.date.day = (date[0] - '0') * 10 + (date[1] - '0');
    newO.date.month = (date[3] - '0') * 10 + (date[4] - '0');
    newO.date.year = (date[6] - '0') * 1000 + (date[7] - '0') * 100 + (date[8] - '0') * 10 + (date[9] - '0');
    if(newO.date.year < 2000 || newO.date.year > 2099 || cin.fail())
    correct = false;
    if(newO.date.month < 1 || newO.date.month > 12 || cin.fail())
    correct = false;
    if(newO.date.day < 1 || cin.fail())
    correct = false;
    if(newO.date.month == 4 || newO.date.month == 6 || newO.date.month == 9 || newO.date.month == 11)
    {
        if(newO.date.day > 30)
        correct = false;
    }
    else if(newO.date.month == 2)
    {
        if(newO.date.year % 4 == 0)
        {
            if(newO.date.day > 29)
            correct = false;
        }
        else
        {
            if(newO.date.day > 28)
            correct = false;
        }
    }
    else
    {
        if(newO.date.day > 31)
        correct = false;
    }
    if(!correct)
    {
        cout << "Введено некоректну дату!" << endl;
        return;
    }
    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    cin >> newO.type;
    if(newO.type != DeviceType::PHONE && newO.type != DeviceType::LAPTOP && newO.type != DeviceType::TV)
    {
        cout << "Введено неіснуючий тип пристрою, виберіть 1, 2 або 3!" << endl;
        return;
    }
    if(newO.type == DeviceType::PHONE)
    {
        cout << "Останні 6 цифр ІМЕІ: ";
        cin >> newO.info.imei;
        if(cin.fail() || newO.info.imei < 100000 || newO.info.imei > 999999)
        {
            cout << "Введено некоректний ІМЕІ!" << endl;
            return;
        }
    }
    else if(newO.type == DeviceType::LAPTOP)
    {
        cout << "Серійний номер: ";
        cin >> newO.info.serial;
        if(strlen(newO.info.serial) < 1 || strlen(newO.info.serial) > 11)
        {
            cout << "Довжина має бути від 1 до 11 символів!" << endl;
            return;
        }
        for(size_t i = 0; i < strlen(newO.info.serial); i++)
        {
            if(!isdigit(newO.info.serial[i]) && !isupper(newO.info.serial[i]))
            ok = false;
        }
        if(!ok)
        {
            cout << "Введено некоректний серійний номер, він має містити лише великі латинські літери та цифри!" << endl;
            return;
        }                    
    }
    else if(newO.type == DeviceType::TV)
    {
        cout << "Введіть розмір діагоналі (в дюймах): ";
        cin >> newO.info.inches;
        if(newO.info.inches < 19 || newO.info.inches > 100)
        {
            cout << "Розмір діагоналі має бути від 19 до 100!" << endl;
            return;
        }
    }
    cout << "Опис несправності: ";
    cin.ignore();
    cin.getline(newO.problem, sizeof(newO.problem));
    if(cin.fail())
    {
        cout << "Розмір тексту перевищує 80 байтів!" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }
    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    cin >> newO.prio;
    if(newO.prio != 1 && newO.prio != 2 && newO.prio != 3)
    {
        cout << "Введено некоректне значення!" << endl;
        return;
    }
    cout << "Вартість (обернений польський запис): ";
    char cost[100];
    cin.ignore();
    cin.getline(cost, sizeof(cost));
    if(evalRPN(cost, newO.price))
    {
        newO.id = d;
        d++;
        newO.status = Status::WAITING;
        pushA(actions, ActionType::ADD, newO);
        addOrder(journal, newO);
        enqueue(head, &(journal.tail->order));
        cout << "Замовлення №" << newO.id << " додано: вартість " << newO.price.hrn << ".";
        if(newO.price.kop < 10)
        cout << 0;
        cout << newO.price.kop << " грн, у черзі на ремонт: ";
        Order *target = &(journal.tail->order);
        QNode *current = head;
        int index = 1;
        while(current != nullptr)
        {
            if(current->order == target)
            break;
            current = current->next;
            index++;
        }
    cout << index << endl;
    }
}

void case2(const OrderList &journal, QNode *head)
{
    if(journal.head == nullptr)
    {
        cout << "Журнал замовлень порожній!" << endl;
        return;
    }
    cout << "===Журнал замовлень===" << endl;
    cout << "+-----+-----------------+------------+------------+--------+--------------+----+---------+-----------+" << endl;
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі       | Пр | Статус  |  Вартість |" << endl;
    cout << "+-----+-----------------+------------+------------+--------+--------------+----+---------+-----------+" << endl;
    for(OrderNode *p = journal.head; p != nullptr; p = p->next)
    cout << p->order << endl;
    cout << "+-----+-----------------+------------+------------+--------+--------------+----+---------+-----------+" << endl;
    cout << "Усього замовлень: " << journal.size << ", у черзі на ремонт " << countQueue(head) << endl;
}

void case3(QNode *&head, Master *&nextM)
{
    if(head == nullptr)
    {
        cout << "Черга на ремонт порожня!" << endl;
        return;
    }

    QNode *first = head;
    Order *o = first->order;
    head = first->next;
    delete first;

    strcpy(o->mname, nextM->name);
    o->status = Status::REPAIR;
    nextM = nextM->next;
    cout << "Замовлення №" << o->id << " (пріоритет " << o->prio << ") передано майстру " << o->mname << "." << endl;
    cout << "Несправність: " << o->problem << endl;
    cout << "У черзі залишилось: " << countQueue(head) << endl;
}

void case4(OrderList &journal, Master *headM)
{
    int id;
    cout << "Номер замовлення: ";
    if(!readid(id))
    return;

    OrderNode *node = findById(journal, id);
    if(node == nullptr)
    {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;

    }
    if(node->order.status == Status::WAITING)
    {
        cout << "Замовленння №" << id << " ще не передано майстру." << endl;
        return;
    }
    if(node->order.status == Status::DONE)
    {
        cout << "Замовленння №" << id << " вже завершено." << endl;
        return;
    }
    node->order.status = Status::DONE;
    Master *m = findMaster(headM, node->order.mname);
    m->repairs++;
    m->s = m->s + node->order.price;
    cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name << ": виконано " << m->repairs << ", виручка " << m->s << " грн." << endl;
}

void case5(OrderList &journal, QNode *&head, ActionStack &actions)
{
    int id;
    cout << "Номер замовлення: ";
    if(!readid(id))
    return;
    OrderNode *node = findById(journal, id);
    if(node == nullptr)
    {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if(node->order.status != Status::WAITING)
    {
        cout << "Видалити можна тільки замовлення, яке ще не передано майстру." << endl;
        return;
    }

    pushA(actions, ActionType::REMOVE, node->order);
    removeFromQueue(head, &node->order);
    removeNode(journal, node);
    cout << "Замовлення №" << id << " видалено. У журналі: " << journal.size << ", у черзі: " << countQueue(head) << endl;
}

void case6(OrderList &journal, QNode *&head, ActionStack &actions)
{
    Action a;
    if(!popA(actions, a))
    {
        cout << "Немає дій для скасування!" << endl;
        return;
    }
    if(a.type == ActionType::ADD)
    {
        OrderNode *node = findById(journal, a.order.id);
        if(node == nullptr || node->order.status != Status::WAITING)
        {
            cout << "Неможна скасувати додавання замовлення №" << a.order.id << ", воно вже передано майстру." << endl;
            return; 
        }
        else
        {
            removeFromQueue(head, &node->order);
            removeNode(journal, node);
            cout << "Скасовано додавання замовлення №" << a.order.id << ", його видалено з журналу і з черги." << endl;
        }
    }
    else
    {
        addOrder(journal, a.order);
        enqueue(head, &journal.tail->order);
        cout << "Скасовано видалення замовлення №" << a.order.id << ", його повернуто в кінець журналу і в чергу." << endl;
    }
}

void case7(const OrderList &journal, Master *nextM)
{
    if(journal.head == nullptr)
    {
        cout << "Журнал порожній." << endl;
        return;
    }
    int n = journal.size;
    Order **arr = new Order *[n];
    int k = 0;
    for(OrderNode *p = journal.head; p != nullptr; p = p->next)
    {
        arr[k++] = &p->order;
    }
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n - i - 1; j++)
        {
            Order *x = arr[j];
            Order *y = arr[j + 1];
            if(toKop(x->price) < toKop(y->price) || (toKop(x->price) == toKop(y->price) && x->id > y->id))
            {
                arr[j] = y;
                arr[j + 1] = x;
            }
        }
    }
    cout << "Замовлення за вартістю: " << endl;
    for(int i = 0; i < n; i++)
    cout << " №" << arr[i]->id << " " << right << setw(9) << arr[i]->price << " грн " << statusName(arr[i]->status) << endl;

    cout << "Різниця між найдорожчим і найдешевшим: " << arr[0]->price - arr[n - 1]->price << " грн." << endl;
    delete[] arr;

    cout << "Виручка за завершеними ремонтами: " << revenue(journal.head) << " грн" << endl;
    cout << "Майстри починаючи з наступного в черзі: " << endl;
    Master *m = nextM;
    do
    {
        cout << "  " << left << setw(12) << m->name << "виконано: " << m->repairs << ", виручка: " << m->s << " грн" << endl;
        m = m->next;
    }
    while(m != nextM);
}

void case8(OrderList &journal)
{
    if(journal.head == nullptr)
    {
        cout << "Журнал порожній." << endl;
        return;
    }
    OrderNode *p = journal.head;
    while(p != nullptr)
    {
        OrderNode *u = p->next;
        p->next = p->prev;
        p->prev = u;
        p = u;
    }
    OrderNode *t = journal.head;
    journal.head = journal.tail;
    journal.tail = t;
    cout << "Журнал розвернуто, тепер першим іде замовлення №" << journal.head->order.id << ", останнім замовлення №" << journal.tail->order.id << endl;
}

int main()
{   double n1;
    cout << "Кількість майстрів (від 1 до 5): ";
    cin >> n1;
    if(n1 != static_cast<int>(n1) || n1 < 1 || n1 > 5)
    {
        cin.clear();
        cout << "Кількість майстрів має бути від 1 до 5!" << endl;
        return 0;
    }
    cin.ignore();
    int n = static_cast<int>(n1);
    cout << "Імена майстрів через пробіл: ";
    char names[150];
    cin.getline(names, sizeof(names));
    int count = 0;
    size_t l = strlen(names);
    char* copy = new char[l + 1];
    strcpy(copy, names);
    char* ccopy = new char[l + 1];
    strcpy(ccopy, names);
    char* t = strtok(ccopy, " \n");
    while(t != nullptr)
    {
        count++;
        t = strtok(nullptr, " \n");
    }
    delete[] ccopy;
    if(count != n)
    {
        delete[] copy;
        cout << "Кількість майстрів має бути " << n << "!" << endl;
        return 0;
    }
    char** name = new char*[count];
    t = strtok(copy, " \n");
    int i = 0;
    while(t != nullptr)
    {
        name[i] = new char[strlen(t) + 1];
        strcpy(name[i], t);
        i++;
        t = strtok(nullptr, " \n");
    }
    delete[] copy;
    for(int i = 0; i < n; i++)
    {
        if(strlen(name[i]) > 23)
        {
            cout << "Довжина імені кожного майстра не може перевищувати 23 символи!" << endl;
            for(int k = 0; k < count; k++)
            delete[] name[k];
            delete[] name;
            return 0;
        }
        for(size_t j = 0; j < strlen(name[i]); j++)
        {
            if(!isalpha(name[i][j]))
            {
                cout << "Імена майстрів мають містити лише латинські літери!" << endl;
                for(int k = 0; k < count; k++)
                delete[] name[k];
                delete[] name;
                return 0;
            }
        }
        for(int j = 0; j < n; j++)
        {
            if(i != j && strcmp(name[i], name[j]) == 0)
            {
                cout << "Імена майстрів не можуть бути однаковими!" << endl;
                for(int k = 0; k < count; k++)
                delete[] name[k];
                delete[] name;
                return 0;
            }
        }
    }
    Master *headM = nullptr;
    Master *tailM = nullptr;

    for(int i = 0; i < n; i++)
    {
        Master *newM = new Master();
        strcpy(newM->name, name[i]);
        newM->repairs = 0;
        newM->s = {0, 0};
        newM->next = nullptr;

        if(headM == nullptr)
        {
            headM = newM;
            tailM = newM;
        }
        else
        {
            tailM->next = newM;
            tailM = newM;
        }
        tailM->next = headM;
    }
    Master *nextM = headM;
    for(int k = 0; k < count; k++)
    delete[] name[k];
    delete[] name;
    QNode *head = nullptr;
    OrderList journal;
    ActionStack actions;
    int d = 101;
    int c;
    do
    {
        cout << endl;
        cout << "Меню:" << endl;
        cout << "1 - Додати замовлення" << endl;
        cout << "2 - Журнал замовлень" << endl;
        cout << "3 - Видати замовлення майстру" << endl;
        cout << "4 - Завершити ремонт" << endl;
        cout << "5 - Видалити замовлення" << endl;
        cout << "6 - Скасувати останню дію" << endl;
        cout << "7 - Звіт" << endl;
        cout << "8 - Розвернути журнал" << endl;
        cout << "0 - Вийти" << endl;
        cout << endl;
        do
        {
            if(cin.fail())
            {
                cin.clear();
                cin.ignore();
            }
            cout << "Ваш вибір: ";
            cin >> c;
            if(cin.fail())
            cout << "Виберіть пункт від 0 до 8!" << endl;
            cout << endl;
        }
        while(cin.fail());
        switch(c)
        {
            case 1:
            case1(journal, head, actions);
            break;

            case 2:
            case2(journal, head);
            break;

            case 3:
            case3(head, nextM);
            break;

            case 4:
            case4(journal, headM);
            break;

            case 5:
            case5(journal, head, actions);
            break;

            case 6:
            case6(journal, head, actions);
            break;

            case 7:
            case7(journal, nextM);
            break;

            case 8:
            case8(journal);
            break;

            case 0:
            cout << "Роботу програми завершено!" << endl;
            break;

            default:
            cout << "Виберіть пункт від 0 до 8!" << endl;
            break;
        }
    }
    while(c != 0);
    freeJournal(journal);
    freeQueue(head);
    clearA(actions);
    freeMasters(headM);
    return 0;
}