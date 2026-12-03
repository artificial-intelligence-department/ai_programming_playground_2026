/*Сервісний центр: черга ремонтів
ШІ-14
Кравець Аліна*/
#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

const int MAX_LEN = 256;
const int DAYS[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

enum class DeviceType
{PHONE = 1, LAPTOP, TV};

enum class Status
{WAITING, REPAIR, DONE};

enum class ActionType
{ADD, REMOVE}; 

struct Money
{
    int hrn;
    int kop;
};

struct Date
{
    int day;
    int month;
    int year;
};

struct Client
{
    char name[16];
    char phone[11];
};

union DeviceInfo
{
    int imei;
    char serial[12];
    int inches;
};

struct Master
{
    char name[23];
    int completed;
    Money revenue;
    Master* next;
};

struct Order
{
    int number;
    Client client;
    Date order_date;
    DeviceType type;
    DeviceInfo info;
    char problem[81];
    int priority;
    Money price;
    Status cur_status;
    char master[32];
};

struct MasterList
{
    Master* head = nullptr;
    Master* tail = nullptr;
};

struct OrderNode
{
    Order order;
    OrderNode *prev, *next;
};

struct OrderList
{
    OrderNode *head = nullptr;
    OrderNode *tail = nullptr;
    int size = 0;
};

struct QNode
{
    Order *order;
    QNode *next;
};

struct PriorQueue
{
    QNode *head = nullptr;
    int size = 0;
};

struct Action
{
    ActionType type;
    Order order;
    Action *next;
};

struct ActionStack
{
    Action *top = nullptr;
};

struct NNode
{
    Money val;
    NNode *next;
};

struct Service
{
    OrderList list;
    PriorQueue queue;
    MasterList masters;
    Master* nextmaster;
    ActionStack actions;
};

ostream& operator<< (ostream& os, Money m) //вивід грошей
{
    if (m.kop < 10) return os << m.hrn << ".0" << m.kop;
    else return os << m.hrn << "." << m.kop;
}

Money operator+ (Money a, Money b) //додавання грошей
{
    int t = a.hrn*100 + a.kop + b.hrn*100 + b.kop;
    return {t/100, t%100};
}

Money operator- (Money a, Money b) //віднімання грошей
{
    int t = a.hrn*100 + a.kop - (b.hrn*100 + b.kop);
    return {t/100, t%100};
}

Money operator* (Money m, int i) //множення грошей на число
{
    int t = (m.hrn*100 + m.kop) * i;
    return {t/100, t%100};
}

bool operator< (Money a, Money b) //порівняння грошей
{
    return a.hrn < b.hrn || (a.hrn == b.hrn && a.kop < b.kop);
}

void enqueue(PriorQueue &q, Order *o) //додавання елемента в чергу
{
    QNode *n = new QNode{o, nullptr};
    
    if (!q.head || o->priority > q.head->order->priority) 
    {
        n->next = q.head;
        q.head = n;
    } 
    else 
    {
        QNode *p = q.head;
        while (p->next && p->next->order->priority >= o->priority) 
        {
            p = p->next;
        }
        n->next = p->next;
        p->next = n;
    }
    q.size++;
}

Order *dequeue(PriorQueue &q) //забирається перший елемент черги
{
    if (q.head == nullptr) return nullptr;
    QNode *n = q.head;
    Order *o = n->order;
    q.head = n->next;
    q.size--;
    delete n;
    return o;
}

void pushAction(ActionStack &a, ActionType type, const Order &o) //додавання елемента до стеку дій
{
    Action *ac = new Action{type, o, a.top};
    a.top = ac;
}

bool popAction(ActionStack &a, ActionType &type, Order &o) //забирається останній доданий елемент стеку
{
    if (a.top == nullptr) return false;
    Action *ac = a.top;
    type = ac->type;
    o = ac->order;
    a.top = ac->next;
    delete ac;
    return true;
}

int getLine (char *line, int size) //ввід, перевірка вводу
{
    cin.getline(line, size);

    if (cin.fail())
    {
        if(cin.eof())
        {
            line[0] = '\0';
            return -1;
        }
        cin.clear();
        int c;
        while ((c = cin.get()) != '\n' && c != EOF) {}
        cin.clear();
        line[0] = '\0';
        return 0;
    }

    size_t len = strlen(line);
    while (len > 0 && line[len - 1] == '\r')
    {
        line[--len] = '\0';
    }
    return 1;
}

bool isValidName(const char* name, int max) //валідація вводу імені
{
    bool valid = true;
    int len = (int)strlen(name);

    if (len < 0 || len > max) valid = false;
    for (int i = 0; i < len; i++)
    {
        if(!isalpha(name[i])) valid = false;
    }
    return valid;
}

bool isPhone(const char *phone) //валідація вводу номеру телефону
{
    bool valid = true;
    int len = 10;
    if (strlen(phone) != len) valid = false;
    if (phone[0] != '0') valid = false;
    for (int i = 0; i < strlen(phone); i++)
    {
        if (!isdigit(phone[i])) valid = false;
    }
    return valid;
}

bool checkDate (const char *date, Date &d) //валідація вводу дати, перетворення стрічки на структуру
{
    bool valid = true;
    if (strlen(date) != 10 || date[2] != '.' || date[5] != '.') valid = false;
    for (int i = 0; i < 10; i++)
    {
        if (i == 2 || i == 5) continue;
        else
        {
            if (!isdigit(date[i])) valid = false;
        }
    }

    int day = (date[0] - '0') * 10 + (date[1] - '0');
    int month = (date[3] - '0') * 10 + (date[4] - '0');
    int year = (date[6] - '0') * 1000 + (date[7] - '0') * 100 + (date[8] - '0') * 10 + (date[9] - '0');

    if (year < 2000 || year > 2099) valid = false;
    if (month < 1 || month > 12) valid = false;
    if (day < 1 || day > DAYS[month-1])
    {
        if (month != 2 && day != 29 && year % 4 != 0) valid = false;
    }

    d.day = day;
    d.month = month;
    d.year = year;
    return valid;
}

bool checkIMEI(const char *imei, int &val) //валідація вводу IMEI, перетворення стрічки на число
{
    bool valid = true;
    if (strlen(imei) != 6) valid = false;
    for (int i = 0; i < strlen(imei); i++)
    {
        if (!isdigit(imei[i]))
        {
            valid = false;
            break;
        }
        val = val*10 + (imei[i] - '0');
    }

    return valid;
}

bool checkSerialNum (const char *serial) //валідація вводу серійного номеру
{
    bool valid = true;
    if (strlen(serial) > 11) valid = false;
    for (int i = 0; i < strlen(serial); i++)
    {
        if(!isdigit(serial[i]) && serial[i] < 'A' && serial[i] > 'Z') valid = false;
    }
    return valid;
}

void pushNumber (NNode* &top, const Money value) //додавання елементу в стек
{
    NNode *n = new NNode;
    n->val = value;
    n->next = top;
    top = n;
}

bool popNumber (NNode* &top, Money &value) //забирається останній доданий елемент стеку
{
    if (top == nullptr) return false;
    NNode *n = top;
    value = n->val;
    top = n->next;
    delete n;
    return true;
}

bool checkMoney(const char *t, Money &m) //валідація вводду грошей, перетворення стрічки в структуру
{
    int i = 0;
    int hrn = 0;
    int kop = 0;
    int digits = 0;
    
    while (isdigit(t[i]))
    {
        hrn = hrn*10 + (t[i] - '0');
        i++;
        digits++;
        if (digits > 6) return false;
    }

    if (t[i] == '.')
    {
        i++;
        int fractions = 0;
        while (isdigit(t[i]))
        {
            kop = kop*10 + (t[i] - '0');
            i++;
            fractions++;
            if (fractions > 2) return false;
        }
        if (fractions == 0) return false;
        if (fractions == 1) kop *= 10;
    }

    if (t[i] != '\0') return false;

    m.hrn = hrn;
    m.kop = kop;
    return true;
}

bool evalRPN(const char *expr, Money &res) //розрахунок вартості
{
    char t[MAX_LEN];
    strncpy(t, expr, MAX_LEN-1);
    t[MAX_LEN-1] = '\0';

    NNode *top = nullptr;
    int toks = 0;
    bool valid = true;
    Money max = {100000, 0};

    for(char *tok = strtok(t, " "); tok != nullptr && valid; tok = strtok(nullptr, " "))
    {
        toks++;
        if (tok[0] == '+')
        {
            Money a, b;
            if (!popNumber(top, b) || !popNumber(top, a))
            {
                cout << "Помилка: недостатньо чисел" << endl;
                valid = false;
                break;
            }
            else
            {
                Money r = a + b;
                if (max < r)
                {
                    cout << "Помилка: вартість перевищує 100000 грн" << endl;
                    valid = false;
                    break;
                }
                pushNumber(top, r);
            }
        }
        else if (tok[0] == '-')
        {
            Money a, b;
            if (!popNumber(top, b) || !popNumber(top, a))
            {
                cout << "Помилка: недостатньо чисел" << endl;
                valid = false;
                break;
            }
            else if (a < b)
            {
                cout << "Помилка: вартість від'ємна" << endl;
                valid = false;
                break;
            }
            else
            {
                Money r = a + b;
                if (max < r)
                {
                    cout << "Помилка: вартість перевищує 100000 грн" << endl;
                    valid = false;
                    break;
                }
                pushNumber(top, r);
            }
        }
        else if (tok[0] == '*')
        {
            Money a, b;
            if (!popNumber(top, b) || !popNumber(top, a))
            {
                cout << "Помилка: недостатньо чисел" << endl;
                valid = false;
                break;
            }
            else if (b.kop != 0 || b.hrn < 1 || b.hrn > 100)
            {
                cout << "Помилка: множник має бути цілим числом від 1 до 100" << endl;
                valid = false;
                break;
            }   
            else
            {
                Money r = a * b.hrn;
                if (max < r)
                {
                    cout << "Помилка: вартість перевищує 100000 грн" << endl;
                    valid = false;
                    break;
                }
                pushNumber(top, r);
            }
        }
        else
        {
            Money m;
            if(!checkMoney(tok, m))
            {
                cout << "Помилка: " << tok << " не є числом або операцією" << endl;
                valid = false;
                break;
            }
            else if (max < m)
            {
                cout << "Помилка: вартість перевищує 100000 грн" << endl;
                valid = false;
                break;
            }
            else pushNumber(top, m);
        }
    }
    if (valid && toks == 0)
    {
        cout << "Помилка: порожній вираз" << endl;
        valid = false;
    }

    if (valid)
    {
        int left = 0;
        NNode *p = top;
        while (p!= nullptr)
        {
            left++;
            p = p->next;
        }
        if(left != 1)
        {
            cout << "Помилка: у стеку залишилося " << left << " чисел" << endl;
            valid = false;
        }
    }

    if (valid)
    {
        Money result;
        popNumber(top, result);
        if (result.hrn == 0 && result.kop == 0)
        {
            cout << "Помилка: порожній вираз" << endl;
            valid = false;
        }
        else res = result;
    }
    
    while (top != nullptr)
    {
        NNode *t = top;
        top = top->next;
        delete t;
    }
    return valid;
}

void addOrder(Service &s) //функція, яка додає замовлення
{
    Order new_order;
    char name[MAX_LEN] = {'\0'};
    char phone[MAX_LEN] = {'\0'};
    int device_type = 0;
    char date[11] = {'\0'};
    char desc[MAX_LEN] = {'\0'};
    int priority = 0;
    char expr[MAX_LEN] = {'\0'};
    static int or_num = 101;

    cin.get();
    cout << "Ім'я клієнта: ";
    if(!getLine(name, sizeof(name)))
    {
        cout << "Помилка: некоректний ввід" << endl;
        return;
    }
    if (!isValidName(name, 15))
    {
        cout << "Помилка: ім'я має скаладатися з латинських літер довжиною до 15 символів" << endl;
        return;
    }
    strcpy(new_order.client.name, name);

    cout << "Телефон (10 цифр): ";
    if(!getLine(phone, sizeof(phone)))
    {
        cout << "Помилка: некоректний ввід" << endl;
        return;
    }
    if (!isPhone(phone))
    {
        cout << "Помилка: номер телефону має містити 10 цифр і починатися із 0" << endl;
        return;
    }
    strcpy(new_order.client.phone, phone);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if(!getLine(date, sizeof(date)))
    {
        cout << "Помилка: некоректний ввід" << endl;
        return;
    }
    if (!checkDate(date, new_order.order_date))
    {
        cout << "Помилка: некоректна дата" << endl;
        return;
    }

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    cin >> device_type;
    if (device_type == 1)
    {
        char imei[7] = {'\0'};
        new_order.type = DeviceType::PHONE;
        cout << "Останні 6 цифр IMEI: ";
        cin >> imei;
        if (!checkIMEI(imei, new_order.info.imei))
        {
            cout << "Помилка: потрібно рівно 6 цифр" << endl;
            return;
        }
    }
    else if (device_type == 2)
    {
        char serial[11] = {'\0'};
        new_order.type = DeviceType::LAPTOP;
        cout << "Серійний номер (від 1 до 11 символів): ";
        cin >> serial;
        if (!checkSerialNum(serial))
        {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер та цифр" << endl;
            return;
        }
        strcpy(new_order.info.serial, serial);
    }
    else if (device_type == 3)
    {
        int inches = 0;
        new_order.type = DeviceType::TV;
        cout << "Діагональ (від 19 до 100 дюймів): ";
        cin >> inches;
        if (inches < 19 || inches > 100) 
        {
            cout << "Помилка: некоректна діагональ" << endl;
            return;
        }
        new_order.info.inches = inches;
    }
    else
    {
        cout << "Помилка: невідомий тип пристрою" << endl;
        return;
    } 

    cin.get();
    cout << "Опис несправності: ";
    if(!getLine(desc, sizeof(desc)))
    {
        cout << "Помилка: некоректний ввід" << endl;
        return;
    }
    strcpy(new_order.problem, desc);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    cin >> priority;
    if (priority < 1 || priority > 3)
    {
        cout << "Помилка: некоретний пріоритет" << endl;
        return;
    }
    else new_order.priority = priority;

    cin.get();
    cout << "Вартість (обернений польский запис): ";
    if(!getLine(expr, sizeof(expr)))
    {
        cout << "Помилка: некоректний ввід" << endl;
        return;
    }
    if (!evalRPN(expr, new_order.price)) return;

    new_order.cur_status = Status::WAITING;
    new_order.number = or_num;
    or_num++;

    OrderNode *n = new OrderNode{new_order, s.list.tail, nullptr};
    if (s.list.tail) s.list.tail->next = n;
    else s.list.head = n;
    s.list.tail = n;
    s.list.size++;

    enqueue (s.queue, &n->order);

    pushAction(s.actions, ActionType::ADD, new_order);

    cout << "Замовлення №" << new_order.number << " додано: вартість " << new_order.price << " грн, у черзі на ремонт: " << s.queue.size << endl;
}

ostream& operator<< (ostream& os, const Order &o) //вивід замовлення
{
    char s[200] = {'\0'};
    int id = o.number;
    char nm[12] = {'\0'};
    strcpy(nm, o.client.name);
    char ph[11] = {'\0'};
    strcpy(ph, o.client.phone);
    int d = o.order_date.day;
    int m = o.order_date.month;
    int y = o.order_date.year;
    char tp[10] = {'\0'};
    o.type == DeviceType::PHONE? strcpy(tp, "PHONE") : o.type == DeviceType::LAPTOP? strcpy(tp, "LAPTOP") : strcpy(tp, "TV");
    char dt[32];
    switch(o.type) 
    {
        case DeviceType::PHONE:
        snprintf(dt, sizeof(dt), "IMEI %06d", o.info.imei);
        break;
        case DeviceType::LAPTOP:
        snprintf(dt, sizeof(dt), "SN %s", o.info.serial);
        break;
        case DeviceType::TV:
        snprintf(dt, sizeof(dt), "%d inch", o.info.inches);
        break;
    }
    int pr = o.priority;
    char st[10];
    o.cur_status == Status::WAITING? strcpy(st, "WAITING") : o.cur_status == Status::REPAIR? strcpy(st, "REPAIR") : strcpy(st, "DONE");
    char prc[26];
    snprintf(prc, sizeof(prc), "%d.%02d", o.price.hrn, o.price.kop);

    snprintf(s, sizeof(s), "| %3d | %-15s | %-10s | %02d.%02d.%4d | %-6s | %-14s | %2d | %-7s | %9s |", id, nm, ph, d, m, y, tp, dt, pr, st, prc);
    return os << s;
}

void orderJournal(const Service &s) //функція, яка виводить журнал
{
    
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+" << endl;
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |" << endl;
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+" << endl;

    OrderNode *p = s.list.head;
    while (p != nullptr)
    {
        cout << p->order << endl;
        p = p->next;
    }

    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+" << endl;
    cout << "Всього замовлень: " << s.list.size << ", у черзі на ремонт: " << s.queue.size << endl;
}

void giveOrder(Service &s) //функція, яка передає замовлення майстру
{
    Order *ord = dequeue(s.queue);
    if (ord == nullptr)
    {
        cout << "Черга порожня" << endl;
        return;
    }

    Master* m = s.nextmaster;
    s.nextmaster = m->next;

    ord->cur_status = Status::REPAIR;
    strcpy(ord->master, m->name);

    cout << "Замовлення №" << ord->number << " (пріоритет " << ord->priority << ") передано майстру " << m->name << endl;
    cout << "Несправність: " << ord->problem << endl;
    cout << "У черзі залишилось: " << s.queue.size << endl;
}

void finishRepair(Service &s) //функція, яка завершує ремонт замовлення
{
    int ord_num = 0;
    cout << "Номер замовлення: ";
    cin >> ord_num;

    OrderNode *p = s.list.head;
    while (p != nullptr)
    {
        if (p->order.number == ord_num) break;
        p = p->next;
    }

    if (p == nullptr)
    {
        cout << "Замовлення №" << ord_num << " не знайдено" << endl;
        return;
    }

    if (p->order.cur_status == Status::WAITING)
    {
        cout << "Замовлення №" << p->order.number << " ще не передано майстру" << endl;
        return;
    }
    if (p->order.cur_status == Status::DONE)
    {
        cout << "Замовлення №" << p->order.number << " вже завершено" << endl;
        return;
    }

    Master *m = s.masters.head;
    while (m != nullptr)
    {
        if (strcmp(m->name, p->order.master) == 0) break;
        m = m->next;
    }
    p->order.cur_status = Status::DONE;
    m->completed++;
    m->revenue = m->revenue + p->order.price;

    cout << "Ремонт замовлення №" << p->order.number << " завершено. " << endl;
    cout << "Майстер " << m->name << ": виконано " << m->completed << ", виручка " << m->revenue << " грн." << endl;
}

void deleteOrder(Service &s) //функція, яка видаляє замовлення
{
    int ord_num = 0;
    cout << "Номер замовлення: ";
    cin >> ord_num;

    OrderNode *p = s.list.head;
    while (p != nullptr)
    {
        if (p->order.number == ord_num) break;
        p = p->next;
    }

    if (p == nullptr)
    {
        cout << "Замовлення №" << ord_num << " не знайдено" << endl;
        return;
    }

    if (p->order.cur_status != Status::WAITING)
    {
        cout << "Видалити можна лише замовлення, яке очікує в черзі" << endl;
        return;
    }
    Order ord = p->order;

    if (s.queue.head->order == &p->order)
    {
        QNode *t = s.queue.head;
        s.queue.head = t->next;
        s.queue.size--;
        delete t;
    }
    else
    {
        QNode *qn = s.queue.head;
        while (qn->next != nullptr)
        {
            if (qn->next->order->number == ord_num)
            {
                QNode *t = qn->next;
                qn->next = qn->next->next;
                s.queue.size--;
                delete t;
                break;
            }
            qn = qn->next;
        }
    }

    if (p->prev) p->prev->next = p->next;
    else s.list.head = p->next;
    if (p->next) p->next->prev = p->prev;
    else s.list.tail = p->prev;
    s.list.size--;
    delete p;
    p = nullptr;

    pushAction(s.actions, ActionType::REMOVE, ord);

    cout << "Замовлення №" << ord_num << " видалено." << endl;
    cout << "У журналі " << s.list.size << ", у черзі " << s.queue.size << endl;
}

void undoLast(Service &s) //функція, яка скасовує останню дію
{
    ActionType act;
    Order ord;

    if (!popAction(s.actions, act, ord))
    {
        cout << "Немає дій для скасування" << endl;
        return;
    }

    if (act == ActionType::ADD)
    {
        OrderNode *p = s.list.head;
        while (p != nullptr)
        {
            if (p->order.number == ord.number) break;
            p = p->next;
        }

        if (p != nullptr && p->order.cur_status == Status::WAITING)
        {
            Order *ord = &p->order;
            int ord_num = p->order.number;

            if (p->prev) p->prev->next = p->next;
            else s.list.head = p->next;
            if (p->next) p->next->prev = p->prev;
            else s.list.tail = p->prev;
            s.list.size--;
            delete p;

            if (s.queue.head->order == ord)
            {
                QNode *t = s.queue.head;
                s.queue.head = t->next;
                s.queue.size--;
                delete t;
            }
            else
            {
                QNode *qn = s.queue.head;
                while (qn->next != nullptr)
                {
                    if (qn->next->order == ord)
                    {
                        QNode *t = qn->next;
                        qn->next = qn->next->next;
                        s.queue.size--;
                        delete t;
                        break;
                    }
                    qn = qn->next;
                }
            }

            cout << "Скасовано додавання замовлення №" << ord_num << endl;
        }
        else cout << "Додавання замовлення №" << p->order.number << " скасувати неможливо: його вже передано майстру" << endl;
    }
    else
    {
        OrderNode *n = new OrderNode{ord, s.list.tail, nullptr};
        if (s.list.tail) s.list.tail->next = n;
        else s.list.head = n;
        s.list.tail = n;
        s.list.size++;
        enqueue(s.queue, &ord);
        cout << "Скасовано видалення №" << ord.number << ": його повернуто в кінець журналу і в чергу" << endl;
    }
}

Money revenue(const OrderNode *p)
{
    if (p == nullptr)
    {
        Money zero = {0, 0};
        return zero;
    }

    Money rest = revenue(p->next);
    if (p->order.cur_status == Status::DONE) rest = rest + p->order.price;
    return rest;
}

void showReport(const Service &s) //функція, яка виводить звіт
{
    Money diff = {0, 0};

    if (s.list.size == 0) cout << "Журнал порожній" << endl;
    else
    {
        Order **sorted = new Order*[s.list.size];
        int n = 0;
        OrderNode *p = s.list.head;
        while (p != nullptr)
        {
            sorted[n] = &p->order;
            n++;
            p = p->next;
        }

        for (int i = 0; i < n - 1; i++)
        {
            for (int j = i; j < n - 1; j++)
            {
                if(sorted[j]->price < sorted[j+1]->price)
                {
                    Order* t = sorted[j];
                    sorted[j] = sorted[j+1];
                    sorted[j+1] = t;
                }
            }
        }

        cout << "Замовлення за вартістю: " << endl;
        for (int i = 0; i < n; i++)
        {
            char st[10];
            sorted[i]->cur_status == Status::WAITING? strcpy(st, "WAITING") : sorted[i]->cur_status == Status::REPAIR? strcpy(st, "REPAIR") : strcpy(st, "DONE");
            cout << "№" << sorted[i]->number << "\t" << sorted[i]->price << " грн  " << st << endl;
        }

        diff = sorted[0]->price - sorted[n-1]->price;
        cout << "Різниця між найдорожчим і найменшим: " << diff << " грн" << endl;
        cout << "Виручка за завершеними ремонтами: " << revenue(s.list.head) << " грн" << endl;
    }

    cout << "Майстри, починаючи з наступного в черзі: " << endl;
    Master *m = s.nextmaster;
    do{
        cout << m->name << "\tвиконано: " << m->completed << ", виручка: " << m->revenue << " грн" << endl;
        m = m->next;
    } while (m != s.nextmaster);
}

void reverseJournal(Service &s) //функція, яка обертає журнал
{
    if (s.list.head == nullptr)
    {
        cout << "Журнал порожній" << endl;
        return;
    }
    OrderNode *p = s.list.head;
    while (p != nullptr) {
        OrderNode *n = p->next;
        p->next = p->prev;
        p->prev = n;
        p = n;
    }
    OrderNode *t = s.list.head;
    s.list.head = s.list.tail;
    s.list.tail = t;

    cout << "Журнал розвернуто: тепер першим іде замовлення №" << s.list.head->order.number << ", останнім №" << s.list.tail->order.number << endl;
}

int main()
{
    int n = 0;
    int choice = 0;
    char line[MAX_LEN];
    char names[5][24];
    int count = 0;
    bool valid = true;
    Service s;

    cout << "Кількість майстрів (від 1 до 5): ";
    cin >> n;
    if (n < 0 || n > 5)
    {
        cout << "Помилка: введіть кількість майстрів" << endl;
        return 1;
    }

    cin.get();
    cout << "Імена майстрів через пробіл: ";
    if (getLine(line, sizeof(line)) == -1)
    {
        cout << "Помилка: порожній ввід" << endl;
        return 1;
    }

    char *tok = strtok(line, " ");
    while (tok != nullptr)
    {
        if (count > n || !isValidName(tok, 23))
        {
            valid = false;
            break;
        }
        strcpy(names[count], tok);
        count++;
        tok = strtok(NULL, " ");
    }

    if (!valid || count != n)
    {
        cout << "Помилка: кількість імен має бути " << n << ", кожне до 23 символів" << endl;
        return 1;
    }

    for (int i = 0; i < n; i++) //перевірка, чи не є повторення імен майстрів
    {
        for (int j = i + 1; j < n; j++) 
        {
            if (strcmp(names[i], names[j]) == 0) 
            {
                cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
                return 1;
            }
        }
    }

    for (int i = 0; i < n; i++) //створення кільця майстрів
    {
        Master *m = new Master;
        strcpy(m->name, names[i]);
        m->completed = 0;
        m->revenue = {0, 0};
        m->next = nullptr;

        if (s.masters.tail) s.masters.tail->next = m;
        else 
        {
            s.masters.head = m;
            s.nextmaster = m; //перший майстер першим отримає замовлення
        }
        s.masters.tail = m;
    }
    s.masters.tail->next = s.masters.head;

    do{
        menu:
        cout << "----Меню----" << endl;
        cout << "1 - Додати замовлення" << endl; 
        cout << "2 - Журнал замовлень" << endl; 
        cout << "3 - Видати замовлення майстру" << endl; 
        cout << "4 - Завершити ремонт" << endl; 
        cout << "5 - Видалити замовлення" << endl; 
        cout << "6 - Скасувати останню дію" << endl; 
        cout << "7 - Звіт" << endl; 
        cout << "8 - Розвернути журнал" << endl; 
        cout << "0 - Вийти" << endl;

        cout << "Оберіть дію: ";
        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore();
            cout << "Помилка: введіть номер пункту меню" << endl;
            goto menu;
        }

        switch (choice)
        {
            case 0:
            break;
            case 1:
            addOrder(s);
            break;
            case 2:
            orderJournal(s);
            break;
            case 3:
            giveOrder(s);
            break;
            case 4:
            finishRepair(s);
            break;
            case 5:
            deleteOrder(s);
            break;
            case 6:
            undoLast(s);
            break;
            case 7:
            showReport(s);
            break;
            case 8:
            reverseJournal(s);
            break;
            default:
            cout << "Пункту " << choice << " немає в меню" << endl;
            break;
        }
    } while (choice != 0);

    while (s.list.head != nullptr) //знищуємо список
    {
        OrderNode *t = s.list.head;
        s.list.head = s.list.head->next;
        delete t;
    }
    s.list.tail = nullptr;
    s.list.size = 0;

    while (s.queue.head != nullptr) //знищуємо чергу
    {
        QNode *t = s.queue.head;
        s.queue.head = s.queue.head->next;
        delete t;
    }
    s.queue.size = 0;

    s.masters.tail->next = nullptr; //розриваємо і знищуємо кільце майстрів
    while (s.masters.head != nullptr)
    {
        Master *t = s.masters.head;
        s.masters.head = s.masters.head->next;
        delete t;
    }
    s.nextmaster = nullptr; //обнулюємо вказівник на майстра

    while (s.actions.top != nullptr) //знищуємо стек дій
    {
        Action *t = s.actions.top;
        s.actions.top = s.actions.top->next;
        delete t;
    }

    return 0;
}