#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;
const long long MAX_COIN_VALUE = 10000000;
enum class deviceType{
    PHONE = 1,
    LAPTOP,
    TV
};
enum class Status{
    WAITING,
    REPAIR,
    DONE
};
enum class actionType{
    ADD,
    REMOVE
};
struct Money{
    int uah;
    int coin;
};
struct Date{
    int day;
    int month;
    int year;
};
struct Client{
    char name[16];
    char phone[11];
};
union DeviceInfo
{
    int inches;
    char series[12];
    int imei;
};
struct Order
{
    int id;
    Client client;
    Date date;
    deviceType type;
    DeviceInfo info;
    char problem[81];
    int priority;
    Money price;
    Status status;
    char master[24];
};
long long toCoin(const Money& m)
{
    return (long long)m.uah * 100 + m.coin;
}
Money fromCoin(long long k)
{
    Money m;
    m.uah = (int)(k / 100);
    m.coin = (int)(k % 100);
    return m;
}
Money operator+(const Money& a, const Money& b)
{
    return fromCoin(toCoin(a) + toCoin(b));
}
Money operator-(const Money& a, const Money& b)
{
     return fromCoin(toCoin(a) - toCoin(b));
}
Money operator*(const Money& a, int n)
{
     return fromCoin(toCoin(a) * n);
}
bool operator<(const Money& a, const Money& b)
{
    return toCoin(a) < toCoin(b);
}
ostream& operator<<(ostream& os, const Money& m)
{
    os << m.uah << '.' << setw(2) << setfill('0') << m.coin << setfill(' ');
    return os;
}
bool isDigit(char c)
{
    return c >= '0' && c <= '9';
}
bool isLatin(char c)
{
    return ((int)c >= 65 && (int) c <= 90) || ((int)c >= 97 && (int) c <= 122);
}
bool isUpperOrDigit(char c)
{
    return (c >= 'A' && c <= 'Z') || isDigit(c);
}
bool allDigits(const char* s)
{
    if(s[0] == '\0'){
        return false;
    }
    for (int i = 0; i < strlen(s); i++)
    {
        if(!isDigit(s[i])){
            return false;
        }
    }
    return true;
}
bool validImei(const char* s)
{
    return strlen(s) == 6 && allDigits(s);
}
bool parseInt(const char* s, int& x)
{
    if(!allDigits(s) || strlen(s) > 9)
    {
        return false;
    }
    x = 0;
    for (int i = 0; i < strlen(s); i++)
    {
        x =  x * 10 + (s[i] - '0');
    }
    return true;
}
bool validName(const char* s)
{
    int nameLen = strlen(s);
    if(nameLen < 1 || nameLen > 15){
        return false;
    }
    for (int i = 0; i < nameLen; i++)
    {
        if(!isLatin(s[i])){
            return false;
        }
    }
    return true;
}
bool validPhone(const char* s)
{
    return strlen(s) == 10 && allDigits(s) && s[0] == '0';
}
bool dateFormatOk(const char* s)
{
    if(strlen(s) != 10){
        return false;
    }
    for (int i = 0; i < strlen(s); i++)
    {
        if(i == 2 || i == 5)
        {
            if(s[i] != '.'){
                return false;
            }
        }
        else if(!isDigit(s[i])){
            return false;
        }
    }
    return true;
}
Date toDate(const char* s){
    Date date;
    date.day = (s[0] - '0') * 10 + (s[1] - '0');
    date.month = (s[3] - '0') * 10 + (s[4] - '0');
    date.year = (s[6] - '0') * 1000 + (s[7] - '0')*100 + (s[8] - '0')*10 + (s[9] - '0');
    return date;
}
bool isLeap(int year)
{
    return (year % 4 == 0 && year % 100 != 0 ) || year % 400 == 0; 
}
int daysInMonth(int month, int year)
{
    int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if(month == 2 && isLeap(year)){
        return 29;
    }
    return days[month - 1];
}
bool dateRealOk(const Date& date)
{
    if(date.year < 2000 || date.year > 2099)
    {
        return false;
    }
    if(date.month < 1 || date.month > 12){
        return false;
    }
    return date.day >= 1 && date.day <= daysInMonth(date.month, date.year);
}
bool validSerial(const char* s)
{
    int len = strlen(s);
    if(len < 1 || len > 11){
        return false;
    }
    for (int i = 0; i < len; i++)
    {
        if(!isUpperOrDigit(s[i])){
            return false;
        }
    }
    return true;
}
bool validInches(const char* s, int& inches)
{
    return parseInt(s, inches) && inches >= 19 && inches <= 100;
}
bool validProblem(const char* s)
{
    int len = strlen(s);
    return len >= 1 && len <= 80;
}
bool oneTwoThree(const char* s, int& v)
{
    return parseInt(s, v) && v >= 1 && v<= 3;
}
bool readLine(char* buf, int size)
{
    if(!cin.getline(buf, size))
    {
        if(cin.eof()){
            return false;
        }
        cin.clear();
        cin.ignore(100000, '\n');
    }
    return true;
}
struct NumNode
{
    long long coin;
    NumNode* next;
};
struct NumStack
{
    NumNode* top;
    int size;
};
void numPush(NumStack& s, long long v)
{
    NumNode* node = new NumNode;
    node->coin = v;
    node->next = s.top;
    s.top = node;
    s.size++;
}
long long numPop(NumStack& s)
{
    NumNode* node = s.top;
    long long v = node->coin;
    s.top = node->next;
    delete node;
    s.size--;
    return v;
}
void numClear(NumStack& s)
{
    while (s.top != nullptr)
    {
        numPop(s);
    }
}
bool NumberParsing(const char* t, long long& coin)
{
    int i = 0;
    long long whole = 0;
    int digits = 0;
    while (isDigit(t[i]))
    {
        whole = whole * 10 + (t[i] - '0');
        digits++;
        i++;
    }
    if(digits == 0 || digits > 12){
    return false;
    }
    int frac= 0;
    if(t[i] == '.'){
        i++;
        if(!isDigit(t[i])){
            return false;
        }
        frac = (t[i] - '0') * 10;
        i++;
        if(isDigit(t[i])){
        frac += t[i] - '0';
        i++;
        }
    }
    if(t[i] != '\0'){
        return false;
    }
    coin = whole * 100 + frac;
    return true;
}
bool evalRperN(const char* expr, Money& result)
{
    NumStack stack = {nullptr, 0};
    char copy[256];
    strcpy(copy, expr);
    bool any = false;

    for (char* t = strtok(copy, " "); t != nullptr; t = strtok(nullptr, " "))
    {
        any = true;
        bool isOp = strlen(t) == 1 && (t[0] == '+' || t[0] == '-' || t[0] == '*');
        if (!isOp)                     
        {
            long long v;
            if (!NumberParsing(t, v))
            {
                cout << "Помилка у виразі: «" << t << "» не є числом або операцією.\n";
                numClear(stack);
                return false;
            }
            if (v > MAX_COIN_VALUE)
            {
                cout << "Помилка у виразі - сума перевищує 100000.00 грн.\n";
                numClear(stack);
                return false;
            }
            numPush(stack, v);
            continue;
        }

        if (stack.size < 2)               
        {
            cout << "Помилка у виразі: для операції «" << t[0] << "» бракує чисел.\n";
            numClear(stack);
            return false;
        }
        long long b = numPop(stack);     
        long long a = numPop(stack);        
        long long r;
        if (t[0] == '+')
        {
            r = a + b;
        }
        else if (t[0] == '-')
        {
            r = a - b;
            if (r < 0)
            {
                cout << "Помилка у виразі - проміжний результат від'ємний.\n";
                numClear(stack);
                return false;
            }
        }
        else                          
        {
            if (b % 100 != 0 || b < 100 || b > 10000)
            {
                cout << "Помилка у виразі - множник має бути цілим числом від 1 до 100.\n";
                numClear(stack);
                return false;
            }
            r = a * (b / 100);
        }
        if (r > MAX_COIN_VALUE)
        {
            cout << "Помилка у виразі - сума перевищує 100000.00 грн.\n";
            numClear(stack);
            return false;
        }
        numPush(stack, r);
    }

    if (!any)
    {
        cout << "Помилка у виразі- порожній вираз.\n";
        return false;
    }
    if (stack.size != 1)
    {
        cout << "Помилка у виразі - у стеку залишилось чисел: " << stack.size << ", а має бути одне.\n";
        numClear(stack);
        return false;
    }
    long long v = numPop(stack);
    if (v == 0)
    {
        cout << "Помилка у виразі- вартість має бути більшою за 0.00 грн.\n";
        return false;
    }
    result = fromCoin(v);
    return true;
}
struct OrderNode
{
    Order data;
    OrderNode* prev;
    OrderNode* next;
};
struct OrderList
{
    OrderNode* head;
    OrderNode* tail;
    int size;
};
OrderNode* listPushBack(OrderList& list, const Order& o)
{
    OrderNode* n = new OrderNode;
    n->data = o;
    n->next = nullptr;
    n->prev = list.tail;
    if (list.tail != nullptr)
        list.tail->next = n;
    else
        list.head = n;
    list.tail = n;
    list.size++;
    return n;
}
OrderNode* findById(const OrderList& list, int id)
{
    for (OrderNode* p = list.head; p != nullptr; p = p->next)
        if (p->data.id == id) return p;
    return nullptr;
}
void listRemove(OrderList& list, OrderNode* p)
{
    if (p->prev != nullptr)
        p->prev->next = p->next;
    else
        list.head = p->next;
    if (p->next != nullptr)
        p->next->prev = p->prev;
    else
        list.tail = p->prev;
    delete p;
    list.size--;
}
void listClear(OrderList& list)
{
    OrderNode* p = list.head;
    while (p != nullptr)
    {
        OrderNode* nx = p->next;
        delete p;
        p = nx;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}
int waitingCount(const OrderList& list)
{
    int k = 0;
    for (OrderNode* p = list.head; p != nullptr; p = p->next)
        if (p->data.status == Status::WAITING) k++;
    return k;
}

const char* typeName(deviceType t)
{
    if (t == deviceType::PHONE) return "PHONE";
    if (t == deviceType::LAPTOP) return "LAPTOP";
    return "TV";
}

const char* statusName(Status s)
{
    if (s == Status::WAITING) return "WAITING";
    if (s == Status::REPAIR) return "REPAIR";
    return "DONE";
}

ostream& operator<<(ostream& os, const Order& o)
{
    char date[11], details[20], price[16];
    sprintf(date, "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);
    if (o.type == deviceType::PHONE)
        sprintf(details, "IMEI %06d", o.info.imei);
    else if (o.type == deviceType::LAPTOP)
        sprintf(details, "SN %s", o.info.series);
    else
        sprintf(details, "%d inch", o.info.inches);
    sprintf(price, "%d.%02d", o.price.uah, o.price.coin);

    os << "| " << right << setw(3) << o.id
       << " | " << left << setw(15) << o.client.name
       << " | " << setw(10) << o.client.phone
       << " | " << setw(10) << date
       << " | " << setw(6) << typeName(o.type)
       << " | " << setw(14) << details
       << " | " << right << setw(2) << o.priority
       << " | " << left << setw(7) << statusName(o.status)
       << " | " << right << setw(9) << price << " |";
    return os;
}
struct QueueNode
{
    Order* order;
    QueueNode* next;
};
struct Queue
{
    QueueNode* head;
    int size;
};
void qInsert(Queue& q, Order* o)
{
    QueueNode* node = new QueueNode;
    node->order = o;
    if(q.head == nullptr || q.head->order->priority < o->priority){
        node->next = q.head;
        q.head = node;
    }
    else
    {
        QueueNode* p = q.head;
        while (p->next != nullptr && p->next->order->priority >= o->priority)
        p = p->next;                
        node->next = p->next;               
        p->next = node;
    }
    q.size++;
    }
Order* qPop(Queue& q)
{
    QueueNode* node = q.head;
    Order* order = node->order;
    q.head = node->next;
    delete node;
    q.size--;
    return order;
}
void qRemove(Queue& q, Order* o)
{
    QueueNode* prev = nullptr;
    QueueNode* p = q.head;
    while (p != nullptr && p->order != o)
    {
        prev = p;
        p = p->next;
    }
    if(p == nullptr){
        return;
    }
    if(prev == nullptr){
        q.head = p->next;
    }
    else{
         prev->next = p->next;
    }
    delete p;
    q.size--;
}
void qClear(Queue& q)
{
    while (q.head != nullptr)
        qPop(q);
}
struct  Master
{
    char name[24];
    int done;
    Money revenue;
    Master* next;
};
struct Ring{
    Master* current;
    Master* last;
    int size;
};
void ringAdd(Ring& r, const char* name)
{
    Master* m = new Master;
    strcpy(m->name, name);
    m->done = 0;
    m->revenue = {0, 0};
    if(r.last == nullptr){
        m->next = m;
        r.current = m;
    }
    else{
        m->next = r.last->next;
        r.last->next = m;
    }
    r.last =m;
    r.size++;
}
Master* ringFind(const Ring& r, const char* name){
    if(r.current == nullptr){
        return nullptr;
    }
    Master* p = r.current;
    do
    {
        if(strcmp(p->name, name) == 0){
            return p;
        }
        p = p->next;
    }while(p != r.current);
    return nullptr;

}
void ringClear(Ring& r)
{
    if (r.last == nullptr) return;
    Master* p = r.last->next;
    r.last->next = nullptr;             
    while (p != nullptr)
    {
        Master* nx = p->next;
        delete p;
        p = nx;
    }
    r.current = nullptr;
    r.last = nullptr;
    r.size = 0;
}
struct Action
{
    actionType type;    
    Order order;        
    Action* next;
};
struct ActionStack
{
    Action* top;
    int size;
};
void actPush(ActionStack& st, actionType t, const Order& o)
{
    Action* a = new Action;
    a->type = t;
    a->order = o;
    a->next = st.top;
    st.top = a;
    st.size++;
}
void actClear(ActionStack& st)
{
    while (st.top != nullptr)
    {
        Action* nx = st.top->next;
        delete st.top;
        st.top = nx;
    }
    st.size = 0;
}
struct Service
{
    OrderList journal = {nullptr, nullptr, 0};
    int nextId = 101;
    Queue queue = {nullptr, 0};
    Ring masters = {nullptr, nullptr, 0};
    ActionStack actions = {nullptr, 0};
};
bool addOrder(Service& s)
{
    Order order;
    char buf[256];
    int v;
    cout << "Ім'я клієнта: ";
    if(!readLine(buf, 256)){
        return false;
    }
    if(!validName(buf)){
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return true;
    }
    strcpy(order.client.name, buf);

    cout << "Телефон (10 цифр): ";
    if (!readLine(buf, 256)) return false;
    if (!validPhone(buf))
    {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return true;
    }
    strcpy(order.client.phone, buf);
    cout <<  "Дата прийому (ДД.ММ.РРРР): ";
    if(!readLine(buf, 256)){
        return false;
    }
    if(!dateFormatOk(buf)){
        cout << "Помилка: дата має бути у форматі ДД.ММ.РРРР.\n";
        return true;
    }
    order.date = toDate(buf);
    if(!dateRealOk(order.date)){
        cout << "Помилка: некоректна дата.\n";
        return true;
    }
    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    if (!readLine(buf, 256)) return false;
    if (!oneTwoThree(buf, v))
    {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";
        return true;
    }
    order.type = (deviceType)v;

    if (order.type == deviceType::PHONE)       
    {
        cout << "Останні 6 цифр IMEI: ";
        if (!readLine(buf, 256)) return false;
        if (!validImei(buf))
        {
            cout << "Помилка: потрібно рівно 6 цифр.\n";
            return true;
        }
        parseInt(buf, order.info.imei);
    }
    else if (order.type == deviceType::LAPTOP)
    {
        cout << "Серійний номер: ";
        if (!readLine(buf, 256)) return false;
        if (!validSerial(buf))
        {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр.\n";
            return true;
        }
        strcpy(order.info.series, buf);
    }
    else
    {
        cout << "Діагональ (дюймів): ";
        if (!readLine(buf, 256)) return false;
        if (!validInches(buf, v))
        {
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100.\n";
            return true;
        }
        order.info.inches = v;
    }
    cout << "Опис несправності: ";
    if (!readLine(buf, 256)) return false;
    if (!validProblem(buf))
    {
        cout << "Помилка: опис має містити від 1 до 80 байтів.\n";
        return true;
    }
    strcpy(order.problem, buf);
    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if (!readLine(buf, 256)) return false;
    if (!oneTwoThree(buf, order.priority))
    {
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return true;
    }
    cout << "Вартість (обернений польський запис): ";
    if (!readLine(buf, 256)) return false;
    if (!evalRperN(buf, order.price)) return true;   
    order.id = s.nextId++;            
    order.status = Status::WAITING;
    order.master[0] = '\0';          
    OrderNode* node = listPushBack(s.journal, order);
    qInsert(s.queue, &node->data);
    actPush(s.actions, actionType::ADD, order);
    cout << "Замовлення №" << order.id << " додано: вартість " << order.price
         << " грн, у черзі на ремонт: " << waitingCount(s.journal) << ".\n";
    return true;
}

void printJournal(const Service& s)
{
    if(s.journal.size == 0){
        cout << "Журнал порожній.\n";
        return;
    }
    const char* line = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << line << '\n';
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n";
    cout << line << '\n';
    for (OrderNode* p = s.journal.head; p != nullptr; p = p->next)
    {
        cout << p->data << '\n';
    }
    cout << line << '\n';
    cout << "Усього замовлень: " << s.journal.size << ", у черзі на ремонт: " << waitingCount(s.journal) << '\n';
    
}
bool readMasters(Ring& r)
{
    char buf[256];
    int n;
    cout << "Кількість майстрів (від 1 до 5): ";
    if (!readLine(buf, 256)) return false;
    if (!parseInt(buf, n) || n < 1 || n > 5)
    {
        cout << "Помилка: кількість майстрів має бути від 1 до 5.\n";
        return false;
    }
    cout << "Імена майстрів через пробіл: ";
    if (!readLine(buf, 256)) return false;

    char names[5][24];
    int count = 0;
    bool ok = true;
    for (char* t = strtok(buf, " "); t != nullptr; t = strtok(nullptr, " "))
    {
        int len = strlen(t);
        bool latin = len >= 1 && len <= 23;
        for (int i = 0; i < len && latin; i++)
            if (!isLatin(t[i])) latin = false;
        if (!latin || count == n)
        {
            ok = false;
            break;
        }
        strcpy(names[count++], t);
    }
    if (!ok || count != n)
    {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів.\n";
        return false;
    }
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (strcmp(names[i], names[j]) == 0)
            {
                cout << "Помилка: імена майстрів не повинні повторюватися.\n";
                return false;
            }
    for (int i = 0; i < n; i++)
        ringAdd(r, names[i]);           
    return true;
}
void giveToMaster(Service& s)
{
    if (s.queue.head == nullptr)
    {
        cout << "Черга на ремонт порожня.\n";
        return;
    }
    Order* o = qPop(s.queue);       
    Master* m = s.masters.current;
    s.masters.current = m->next;        
    o->status = Status::REPAIR;         
    strcpy(o->master, m->name);
    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority
         << ") передано майстру " << m->name << ".\n";
    cout << "Несправність: " << o->problem << '\n';
    cout << "У черзі залишилось: " << waitingCount(s.journal) << '\n';
}
int readOrderId()
{
    char buf[256];
    int id;
    cout << "Номер замовлення: ";
    if (!readLine(buf, 256)) return -1;
    if (!parseInt(buf, id))
    {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return 0;
    }
    return id;
}
bool finishRepair(Service& s)
{
    int id = readOrderId();
    if (id < 0) return false;
    if (id == 0) return true;
    OrderNode* n = findById(s.journal, id);
    if (n == nullptr)
    {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return true;
    }
    Order& o = n->data;
    if (o.status == Status::WAITING)
    {
        cout << "Замовлення №" << id << " ще не передано майстру.\n";
        return true;
    }
    if (o.status == Status::DONE)
    {
        cout << "Замовлення №" << id << " уже завершено.\n";
        return true;
    }
    o.status = Status::DONE;
    Master* m = ringFind(s.masters, o.master);
    m->done++;
    m->revenue = m->revenue + o.price;   
    cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name
         << ": виконано " << m->done << ", виручка " << m->revenue << " грн.\n";
    return true;
}

bool removeOrder(Service& s)
{
    int id = readOrderId();
    if (id < 0) return false;
    if (id == 0) return true;
    OrderNode* n = findById(s.journal, id);
    if (n == nullptr)
    {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return true;
    }
    if (n->data.status != Status::WAITING)
    {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return true;
    }
    actPush(s.actions, actionType::REMOVE, n->data);   
    qRemove(s.queue, &n->data);                       
    listRemove(s.journal, n);                        
    cout << "Замовлення №" << id << " видалено. У журналі: " << s.journal.size
         << ", у черзі: " << waitingCount(s.journal) << ".\n";
    return true;
}
void undoLast(Service& s)
{
    if (s.actions.top == nullptr)
    {
        cout << "Немає дій для скасування.\n";
        return;
    }
    Action* a = s.actions.top;          
    s.actions.top = a->next;
    s.actions.size--;

    if (a->type == actionType::ADD)
    {
        OrderNode* n = findById(s.journal, a->order.id);
        if (n == nullptr || n->data.status != Status::WAITING)
        {
            cout << "Додавання замовлення №" << a->order.id
                 << " скасувати неможливо: його вже передано майстру.\n";
        }
        else
        {
            qRemove(s.queue, &n->data);
            listRemove(s.journal, n);
            cout << "Скасовано додавання замовлення №" << a->order.id
                 << ": його вилучено з журналу і черги.\n";
        }
    }
    else
    {
        OrderNode* n = listPushBack(s.journal, a->order);  
        qInsert(s.queue, &n->data);
        cout << "Скасовано видалення замовлення №" << a->order.id
             << ": його повернуто в кінець журналу і в чергу.\n";
    }
    delete a;
}
Money revenue(const OrderNode* p)
{
    if (p == nullptr) return {0, 0};   
    Money here = {0, 0};
    if (p->data.status == Status::DONE) here = p->data.price;
    return here + revenue(p->next);
}
bool goesBefore(const Order* a, const Order* b)
{
    if (b->price < a->price) return true;
    if (a->price < b->price) return false;
    return a->id < b->id;
}
void report(const Service& s)
{
    int n = s.journal.size;
    if (n == 0)
    {
        cout << "Журнал порожній.\n";
        return;
    }
    Order** arr = new Order*[n];        
    int i = 0;
    for (OrderNode* p = s.journal.head; p != nullptr; p = p->next)
        {
            arr[i++] = &p->data;
        }
    for (int k = 1; k < n; k++)     
    {
        Order* x = arr[k];
        int j = k - 1;
        while (j >= 0 && goesBefore(x, arr[j]))
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = x;
    }
    cout << "Замовлення за вартістю:\n";
    for (int k = 0; k < n; k++)
    {
        char price[16];
        sprintf(price, "%d.%02d", arr[k]->price.uah, arr[k]->price.coin);
        cout << "  №" << arr[k]->id << right << setw(11) << price
             << " грн  " << statusName(arr[k]->status) << '\n';
    }
    cout << "Різниця між найдорожчим і найдешевшим: " << arr[0]->price - arr[n - 1]->price << " грн\n";
    delete[] arr;                     

    cout << "Виручка за завершеними ремонтами: " << revenue(s.journal.head) << " грн\n";
    cout << "Майстри, починаючи з наступного в черзі:\n";
    Master* m = s.masters.current;
    do                          
    {
        cout << "  " << left << setw(13) << m->name << "виконано: " << m->done
             << ", виручка: " << m->revenue << " грн\n";
        m = m->next;
    } while (m != s.masters.current);
    cout << right;
}
void reverseJournal(OrderList& list)
{
    if (list.size == 0)
    {
        cout << "Журнал порожній.\n";
        return;
    }
    OrderNode* p = list.head;
    while (p != nullptr)
    {
        OrderNode* t = p->next;
        p->next = p->prev;
        p->prev = t;
        p = t;                      
    }
    OrderNode* t = list.head;
    list.head = list.tail;
    list.tail = t;
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head->data.id << ", останнім №" << list.tail->data.id << ".\n";
}
void printMenu()
{
    cout <<"\n1 - додати замовлення\n"
            "2 - журнал замовлень\n"
            "3 - видати замовлення майстру\n"
            "4 - завершити ремонт\n"
            "5 - видалити замовлення\n"
            "6 - скасувати останню дію\n"
            "7 - звіт\n"
            "8 - розвернути журнал\n"
            "0 - вихід\n";
}
void freeAll(Service& s)
{
    listClear(s.journal);
    qClear(s.queue);
    ringClear(s.masters);
    actClear(s.actions);
}
int main()
{
    Service service;
    if(!readMasters(service.masters))
    {
        freeAll(service);
        return 0;
    }
    char buf[256];
    bool isWorking = true;
    while (isWorking)
    {
        printMenu();
        cout << "Ваш вибір: ";
        if(!readLine(buf, 256)){
            break;
        }
        int choice;
        if(!parseInt(buf, choice)){
            cout << "Помилка: введіть номер пункту меню.\n";
            continue;
        }
        switch (choice)
        {
        case 1:
            isWorking = addOrder(service);
            break;
        case 2:
            printJournal(service);
            break;
        case 3:
            giveToMaster(service);
            break;
        case 4:
            isWorking =finishRepair(service);
            break;
        case 5:
            isWorking = removeOrder(service);
            break;
        case 6:
            undoLast(service);
            break;
        case 7:
            report(service);
            break;
        case 8:
            reverseJournal(service.journal);
            break;
        case 0:
            cout << "Вихід з програми.";
            isWorking = false;
            break;
        default:
            cout << "Помилка - пункту " << choice << " немає в меню.\n";
            break;
        }
    }
    freeAll(service);
}
    

