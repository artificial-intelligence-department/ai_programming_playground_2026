#include <iostream>
#include <iomanip> 
#include <cstdio> 
#include <cstring>
#include <cctype>
using namespace std;

enum class DeviceType {
    PHONE = 1, 
    LAPTOP, 
    TV 
};

enum class Status { 
    WAITING, 
    REPAIR, 
    DONE 
};

struct Money { 
    int hrn; 
    int kop; 
};

union DeviceInfo { 
    int imei; 
    char serial[12]; 
    int inches; 
};

struct Date { 
    int day; 
    int month; 
    int year;
};

struct Client {
    char name[16];
    char phone[11];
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
    char mastername[24];
};

struct OrderNode {
    Order data;
    OrderNode *next;
    OrderNode *prev;
};

struct OrderList {
    size_t size;
    OrderNode *head;
    OrderNode *tail;
};

struct QNode {
    Order *order = nullptr;
    QNode *next = nullptr;
};

struct Master {
    char name[24];
    int repair_count = 0;
    Money revenue{0, 0};
    Master *next = nullptr;
};

enum class ActionType {
    ADD,
    DELETE
};

struct Action {
    ActionType type;
    Order order_cpy;
    Action *next = nullptr;
};

struct NumNode {
    Money val;
    NumNode *next;
};

OrderList *createList()
{
    OrderList *list = new OrderList;
    list->size = 0;
    list->head = nullptr;
    list->tail = nullptr;
    return list;
}

Money makeMoney(long long totalKop)
{
    Money m;
    m.hrn = (int)totalKop / 100;
    m.kop = (int)totalKop % 100;
    return m;
}

long long tokop(const Money &m)
{
    return (long long)m.hrn * (long long)100 + (long long)m.kop;
}

Money operator+(const Money &a, const Money &b)
{
    return makeMoney(tokop(a) + tokop(b));
}

Money operator-(const Money &a, const Money &b)
{
    return makeMoney(tokop(a) - tokop(b));
}

Money operator*(const Money &a, long long k)
{
    return makeMoney(tokop(a) * k);
}

bool operator<(const Money &a, const Money &b)
{
    return (tokop(a) < tokop(b));
}

bool operator==(const Money &a, const Money &b)
{
    return tokop(a) == tokop(b);
}

ostream &operator<<(ostream &os, const Money &m)
{
    os << m.hrn << "." << setw(2) << setfill('0') << m.kop << setfill(' ') << " грн";
    return os;
}

void pushNum(NumNode *&top, const Money &val)
{
    NumNode *node = new NumNode;
    node->val = val;
    node->next = top;
    top = node;
}

bool popNum(NumNode *&top, Money &out)
{
    if (!top) return false;
    NumNode *temp = top;
    out = temp->val;
    top = temp->next;
    delete temp;
    return true;
}

void clearNumStack(NumNode *&top)
{
    Money d;
    while (popNum(top, d)){}
}

static const long long MAX_kop = 10000000;

bool parseMoneyToken(const char *tok, Money &out, bool &isInt, bool &toolarge)
{
    int len = strlen(tok);
    if (len == 0) return false;
    int dotPos = -1;
    for (int i = 0; i < len; i++){
        if (tok[i] == '.'){
            if (dotPos != -1) return false;
            dotPos = i;
        } else if (!isdigit(tok[i]))
        return false;
    }
    int intDigits = (dotPos == -1) ? len : dotPos;
    int fracDigits = (dotPos == -1) ? 0 : (len - dotPos - 1);
    if (intDigits < 1 || intDigits > 6 || fracDigits > 2) return false;
    long long hrnval = 0;
    for (int i = 0; i < intDigits; i++){
        hrnval = hrnval*10+(tok[i]-'0');
    }
    long long kopval = 0;
    if (fracDigits == 1){
        kopval = (tok[dotPos+1]-'0')*10;
    } else if (fracDigits == 2){
        kopval = (tok[dotPos+1]-'0')*10 + (tok[dotPos+2]-'0');
    }
    long long total = hrnval*100 + kopval;
    if (total > MAX_kop){
        toolarge = true;
        cout << "Помилка у виразі: сума перевищує 100000 грн." << endl;
        return false;
    }
    isInt = (dotPos == -1);
    out = makeMoney(total);
    return true;
}

bool evalRNP(const char *expr, Money &res)
{
    NumNode *stack = nullptr;
    char buf[1005];
    strncpy(buf, expr, sizeof(buf)-1);
    buf[sizeof(buf) -1] = '\0';
    bool hasAnyToken = false;
    char *tok = strtok(buf, " ");
    while (tok != nullptr){
        hasAnyToken = true;
        if (strcmp(tok, "+") == 0 || strcmp(tok, "-") == 0 || strcmp(tok, "*") == 0){
            Money b, a;
            if (!popNum(stack, b) || !popNum(stack, a)){
                cout << "Помилка у виразі для операції \"" << tok << "\" бракує чисел." << endl;
                clearNumStack(stack);
                return false;
            }
            long long kopA = tokop(a);
            long long kopB = tokop(b);
            long long rkop = 0;
            if (tok[0] == '+'){
                rkop = kopA + kopB;
            } else if (tok[0] == '-'){
                rkop = kopA - kopB;
                if (rkop < 0) {
                    cout << "Від'ємне значення." << endl;
                    clearNumStack(stack);
                    return false;
                }
            } else {
                if (kopB < 100 || kopB > 10000 || (kopB % 100) != 0){
                    cout << "Множник повинен бути цілим числом від 1 до 100" << endl;
                    clearNumStack(stack);
                    return false;
                }
                int mult = (int)(kopB/100);
                rkop = kopA*mult;
            }
            if (rkop > MAX_kop){
                cout << "Помилка у виразі: сума перевищує 100000 грн." << endl;
                clearNumStack(stack);
                return false;
            }
            pushNum(stack, makeMoney(rkop));
        } else {
            Money val;
            bool isInt = false;
            bool toolarge = false;
            if (!parseMoneyToken(tok, val, isInt, toolarge)){
                if (!toolarge){
                    cout << tok << " не є числом чи оператором" << endl;
                }
                clearNumStack(stack);
                return false;
            }
            pushNum(stack, val);
        }
        tok = strtok(nullptr, " ");
    }
    if (!hasAnyToken){
        cout << "Вираз порожній." << endl;
        return false;
    }
    int count = 0;
    NumNode *cur = stack;
    while (cur != nullptr){
        count++;
        cur = cur->next;
    }
    if (count > 1){
        cout << "Зайві числа." << endl;
        clearNumStack(stack);
        return false;
    }
    if (!popNum(stack, res)){
        cout << "Порожній вираз." << endl; 
        return false;
    }
    if (tokop(res) == 0){
        cout << "Кінцевий результат дорівнює 0. Помилка." << endl;
        clearNumStack(stack);
        return false;
    }
    clearNumStack(stack);
    return true;
}

bool equealsIsIgnoreCase(const char *a, const char *b)
{
    while (*a && *b){
        char ca = tolower(*a);
        char cb = tolower(*b);
        if (ca != cb) return false;
        ++a;
        ++b;
    }
    return *a == '\0' && *b == '\0';
}

bool isOnlyDigits(const char *s, int exactlen)
{
    if (strlen(s) != (size_t)exactlen) return false;
    for (int i = 0; i < exactlen; ++i){
        if (!isdigit(s[i])) return false;
    }
    return true;
}

bool isValidSerial(const char *s){
    size_t len = strlen(s);
    if (len < 1 || len > 11) return false;
    for (size_t i = 0; i < len; i++){
        char ch = s[i];
        if (!isupper(ch) && !isdigit(ch)) return false;
    }
    return true;
}

bool dateValidation(Order &new_order)
{
    char date[11] = {0};
    cin.getline(date, sizeof(date));
    if (cin.fail()){
        cout << "> Неправильний ввід дати. Додавання скасовано." << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        return false;
    }
    if (date[2] != '.' || date[5] != '.'){
        cout << "> Відсутні . як розділення. Додавання скасовано." << endl;
        return false;
    }
    for (int i = 0; i < 10; i++){
        if (!isdigit(date[i]) && i != 2 && i != 5){
            cout << "> Неправильний ввід дати. Додавання скасовано." << endl;
            return false;
        }
    }
    int day = 0;
    day += ((date[0]-'0'))*10;
    day += (date[1]-'0');
    int month = 0;
    month += ((date[3]-'0'))*10;
    month += (date[4]-'0');
    int year = 0;
    int mult = 1;
    for (int i = 9; i >= 6; i--){
        year += ((date[i]-'0'))*mult;
        mult *= 10;
    }
    int month_len[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (year < 2000 || year > 2099){
        cout << "> Некоректна рік. Додавання скасовано." << endl;
        return false;
    }
    if ((year % 4 == 0 && (year % 100 != 0)) || (year % 400 == 0)){
        month_len[1] += 1;
    }
    if (month > 12 || month == 0){
        cout << "> Некоректний місяць. Додавання скасовано." << endl;
        return false;
    } else if (month_len[month-1] < day || day == 0){
        cout << "> Некоректний день. Додавання скасовано." << endl;
        return false;
    }
    new_order.date.day = day;
    new_order.date.month = month;
    new_order.date.year = year;
    return true;
}

bool intValid(int &temp)
{
    cin >> temp;
    if (cin.fail() || cin.peek() != '\n'){
        cout << "> Неприпустиме значення. Додавання скасовано." << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        return false;
    }
    cin.ignore(1000, '\n');
    return true;
}

void enqueuePriority(QNode *&qhead, Order *ordPtr)
{
    QNode *newNode = new QNode;
    newNode->order = ordPtr;
    newNode->next = nullptr;
    if (!qhead || ordPtr->priority > qhead->order->priority){
        newNode->next = qhead;
        qhead = newNode;
        return;
    }
    QNode *cur = qhead;
    while (cur->next && cur->next->order->priority >= ordPtr->priority){
        cur = cur->next;
    }
    newNode->next = cur->next;
    cur->next = newNode;
}

void removeFromQueue(QNode *&qhead, const Order *ordPtr)
{
    if (qhead == nullptr) return;
    if (qhead->order == ordPtr){
        QNode *temp = qhead;
        qhead = qhead->next;
        delete temp;
        return;
    }
    QNode *cur = qhead;
    while (cur->next && cur->next->order != ordPtr){
        cur = cur->next;
    }
    if (cur->next){
        QNode *temp = cur->next;
        cur->next = temp->next;
        delete temp;
    }
}

size_t getQueueSize(const QNode *qhead)
{
    size_t sz = 0;
    while (qhead){
        sz++;
        qhead = qhead->next;
    }
    return sz;
}

void pushAction(Action *&top, ActionType type, const Order &ord)
{
    Action *node = new Action;
    node->type = type;
    node->order_cpy = ord;
    node->next = top;
    top = node;
}

bool popAction(Action *&top, Action &out)
{
    if (top == nullptr) return false;
    Action *temp = top;
    out = *temp;
    top = temp->next;
    delete temp;
    return true;
}

OrderNode *findById(const OrderList &list, int id)
{
    OrderNode *cur = list.head;
    while (cur){
        if (cur->data.id == id) return cur;
        cur = cur->next;
    }
    return nullptr;
}

Master *findMasterByName(Master *master, const char *name)
{
    Master *cur = master;
    do {
        if (equealsIsIgnoreCase(cur->name, name)){
            return cur;
        }
        cur = cur->next;
    } while (cur != master);
    return nullptr;  
}

ostream &operator<<(ostream &os, const Order &o)
{
    char typeStr[7] = {'\0'};
    char devtype[20];
    if (o.type == DeviceType::PHONE){
        strcpy(typeStr, "PHONE");
        sprintf(devtype, "IMEI %06d", o.info.imei);
    } else if (o.type == DeviceType::LAPTOP){
        strcpy(typeStr, "LAPTOP");
        sprintf(devtype, "SN %s", o.info.serial);
    } else {
        strcpy(typeStr, "TV");
        sprintf(devtype, "%d inch", o.info.inches);
    }
    char date[12];
    sprintf(date, "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);
    char price[16];
    sprintf(price, "%d.%02d", o.price.hrn, o.price.kop);

    char status[8];
    if (o.status == Status::WAITING){
        strcpy(status, "WAITING");
    } else if (o.status == Status::REPAIR){
        strcpy(status, "REPAIR");
    } else {
        strcpy(status, "DONE");
    }

    os << "| " << setw(3) << right << o.id << " | " << setw(15) << left << o.client.name << " | " << setw(10) << left << o.client.phone << " | " << setw(10) << left << date << " | " << setw(6) << left << typeStr << " | " << setw(14) << left << devtype << " | " << setw(2) << right << o.priority << " | " << setw(7) << left << status << " | " << setw(9) << right << price << " |";
    return os;
}

Money revenue (const OrderNode *p)
{
    if (p == nullptr) return Money{0, 0};
    Money current = (p->data.status == Status::DONE) ? p->data.price : Money{0, 0};
    return current + revenue(p->next);
}

bool AddOrder(OrderList &list, QNode *&qhead, Action *&actStack, int &next_id)
{
    Order new_order;
    new_order.status = Status::WAITING;
    new_order.mastername[0] = '\0';
    char buf[256];
    cout << "Ім'я клієнта: ";
    cin.getline(buf, sizeof(buf));
    size_t len = strlen(buf);
    if (len < 1 || len > 15){
        cout << "Ім'я має містити від 1 до 15 латинських букв" << endl;
        return false;
    }
    for (size_t i = 0; i < len; i++){
        if (!isalpha(buf[i])){
            cout << "Ім'я має складатися з латинських букв" << endl;
            return false;
        }
    }
    strcpy(new_order.client.name, buf);

    cout << "Телефон (10 цифр): ";
    cin.getline(buf, sizeof(buf));
    if (!isOnlyDigits(buf, 10) || buf[0] != '0'){
        cout << "Ім'я має складатися з 10 цифр і починатися з 0" << endl;
        return false;
    }
    strcpy(new_order.client.phone, buf);

    cout << "Дата (ДД.ММ.РРРР): ";
    if (!dateValidation(new_order)){
        return false;
    }

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    int temp = 0;
    if (!intValid(temp)){
        return false;
    } else if (temp < 1 || temp > 3){
        cout << "> Типу " << temp << " не існує. Додавання скасовано.";
        return false;
    } else {
        new_order.type = static_cast<DeviceType>(temp);
    }

    switch (new_order.type){
        case DeviceType::PHONE:
            cout << "Останні 6 цифр IMEI: ";
            cin.getline(buf, sizeof(buf));
            if (!isOnlyDigits(buf, 6)){
                cout << "Потрібно 6 цифр" << endl;
                return false;
            } else {
                int mult = 100000;
                new_order.info.imei = 0;
                for (int i = 0; buf[i] != '\0'; i++){
                    new_order.info.imei += (buf[i]-'0')*mult;
                    mult /= 10;
                }
            }
            break;
        case DeviceType::LAPTOP:
            cout << "Серія ноутбука: ";
            cin.getline(buf, sizeof(buf));
            if (!isValidSerial(buf)){
                cout << "Серійний номер має містити від 1 до 11 великих латинських літер або цифр" << endl;
                return false;
            } else {
                strcpy(new_order.info.serial, buf);
            }
            break;
        case DeviceType::TV:
            cout << "Розмір екрану: ";
            if (!intValid(temp)){
                return false;
            } else if (temp < 19 || temp > 100){
                cout << "Розмір повинен бути від 19 до 100 дюймів." << endl;
                return false;
            } else {
                new_order.info.inches = temp;
            }
            break;
    }

    cout << "Опис несправності: ";
    cin.getline(buf, sizeof(buf));
    size_t problen = strlen(buf);
    if (problen < 1 || problen > 80){
        cout << "Опис Несправності має бути від 1 до 80 латинських літер або від 1 до 40 кириличних літер." << endl;
        return false;
    }
    strcpy(new_order.problem, buf);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if (!intValid(temp)){
        return false;
    } else if (temp < 1 || temp > 3){
        cout << "> Пріоритету " << temp << " не існує. Додавання скасовано." << endl;
        return false;
    } else {
        new_order.priority = temp;
    }

    cout << "Вартість (обернений польський запис): ";
    char sum[1005];
    cin.getline(sum, sizeof(sum));
    if (!evalRNP(sum, new_order.price)){
        return false;
    }

    new_order.id = next_id++;
    OrderNode *node = new OrderNode{new_order, nullptr, list.tail};
    if (list.tail){
        list.tail->next = node;
    } else {
        list.head = node;
    }
    list.tail = node;
    list.size++;
    
    enqueuePriority(qhead, &(node->data));
    pushAction(actStack, ActionType::ADD, node->data);
    cout << "Замовлення №" << new_order.id << " додано: вартість " << new_order.price << ", у черзі на ремонт: " << getQueueSize(qhead) << endl;
    return true;
}

void printJournal(const OrderList &list, const QNode *qhead)
{
    if (list.size == 0){
        cout << "Журнал порожній." << endl;
        return;
    }
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+" << endl;
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |" << endl;
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+" << endl;
    OrderNode *cur = list.head;
    while (cur){
        cout << cur->data << endl;
        cur = cur->next;
    }
    cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+" << endl;
    cout << "Усього замовлень: " << list.size << ", у черзі на ремонт: " << getQueueSize(qhead) << endl;
}

void assignToMaster(QNode *&qhead, Master *&currentMaster)
{
    if (!qhead){
        cout << "Черга на ремонт порожня." << endl;
        return;
    }
    Order *ord = qhead->order;
    QNode *temp = qhead;
    qhead = qhead->next;
    delete temp;
    ord->status = Status::REPAIR;
    strcpy(ord->mastername, currentMaster->name);
    cout << "Замовлення №" << ord->id << " (пріоритет " << ord->priority << ") передано майстру " << currentMaster->name << "." << endl;
    cout << "Несправність: " << ord->problem << endl;
    cout << "У черзі залишилось: " << getQueueSize(qhead) << endl;
    currentMaster = currentMaster->next;
}

void completeRepair(OrderList &list, Master *currMaster)
{
    cout << "Номер замовлення: ";
    char buf[128];
    cin.getline(buf, sizeof(buf));
    for (size_t i = 0; buf[i] != '\0'; i++){
        if (!isdigit(buf[i])){
            cout << "Номер замовлення має бути цілим числом." << endl;
            return;
        }
    }
    if (strlen(buf) == 0){
        cout << "Номер замовлення має бути цілим числом." << endl;
        return;
    }
    int mult = 100;
    int id = 0;
    for (int i = 0; buf[i] != '\0'; i++){
        id += (buf[i]-'0')*mult;
        mult /= 10;
    }
    OrderNode *node = findById(list, id);
    if (node == nullptr){
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    } else if (node->data.status == Status::WAITING){
        cout << "Замовлення №" << id << " ще не передано майстру." << endl;
        return;
    } else if (node->data.status == Status::DONE){
        cout << "Замовлення №" << id << " уже завершено." << endl;
        return;
    } 
    node->data.status = Status::DONE;
    cout << "Замовлення №" << id << " завершено. Майстер " << node->data.mastername << ": виконано 1, виручка " << node->data.price << "." << endl;
    Master *m = findMasterByName(currMaster, node->data.mastername);
    if (m != nullptr){
        m->repair_count++;
        m->revenue = m->revenue + node->data.price;
    }
}

void deleteOrder(OrderList &list, QNode *&qhead, Action *&actStack)
{
    cout << "Номер замовлення: ";
    char buf[128];
    cin.getline(buf, sizeof(buf));
    for (int i = 0; buf[i] != '\0'; i++){
        if (!isdigit(buf[i])){
            cout << "Номер замовлення повинен бути цілим числом." << endl;
            return;
        }
    }
    if (strlen(buf) == 0){
        cout << "Номер замовлення повинен бути цілим числом." << endl;
        return;
    }
    int mult = 100;
    int id = 0;
    for (int i = 0; buf[i] != '\0'; i++){
        id += (buf[i]-'0')*mult;
        mult /= 10;
    }
    OrderNode *node = findById(list, id);
    if (node == nullptr){
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    } else if (node->data.status != Status::WAITING){
        cout << "Видалити можна лише замовлення в черзі." << endl;
        return;
    }
    pushAction(actStack, ActionType::DELETE, node->data);
    removeFromQueue(qhead, &(node->data));
    if (node->prev){
        node->prev->next = node->next;
    } else {
        list.head = node->next;
    }
    if (node->next){
        node->next->prev = node->prev;
    } else {
        list.tail = node->prev;
    }
    delete node;
    list.size--;
    cout << "Замовлення №" << id << " видалено. У журналі: " << list.size << " , у черзі: " << getQueueSize(qhead) << "." << endl;
}

void undoLastAction(OrderList &list, QNode *&qhead, Action *&actStack)
{
    Action act;
    if (!popAction(actStack, act)){
        cout << "Нема дій для скасування." << endl;\
        return;
    }
    if (act.type == ActionType::ADD){
        OrderNode *node = findById(list, act.order_cpy.id);
        if (node != nullptr && node->data.status == Status::WAITING){
            removeFromQueue(qhead, &(node->data));
            if (node->prev != nullptr){
                node->prev->next = node->next;
            } else {
                list.head = node->next;
            }
            if (node->next){
                node->next->prev = node->prev;
            } else {
                list.tail = node->prev;
            }
            delete node;
            list.size--;
            cout << "Скасовано додавання замовлення №" << act.order_cpy.id << "." << endl;
        } else {
            cout << "Додавання замовлення №" << act.order_cpy.id << " неможливо скасувати. Його уже передано майстру." << endl;
        }
    } else if (act.type == ActionType::DELETE){
        OrderNode *node = new OrderNode{act.order_cpy, nullptr, list.tail};
        if (list.tail != nullptr){
            list.tail->next = node;
        } else {
            list.head = node;
            list.tail = node;
            list.size++;
        }
        enqueuePriority(qhead, &(node->data));
        cout << "Скасовано видалення замовлення №" << act.order_cpy.id << ". Його повернуто в кінець журналу і в чергу." << endl;
    }
}

void report(const OrderList &list, Master *currMaster)
{
    if (list.size == 0){
        cout << "Журнал порожній." << endl;
        return;
    }
    Order **arr = new Order*[list.size];
    OrderNode *cur = list.head;
    for (size_t i = 0; i < list.size; i++){
        arr[i] = &(cur->data);
        cur = cur->next;
    }
    for (size_t i = 0; i < list.size - 1; i++){
        for (size_t j = 0; j < list.size - i - 1; j++){
            bool swapNeeded = false;
            if (arr[j]->price < arr[j+1]->price){
                swapNeeded = true;
            } else if (arr[j]->price == arr[j+1]->price){
                if (arr[j]->id > arr[j+1]->id){
                    swapNeeded = true;
                }
            }
            if (swapNeeded){
                Order *temp = arr[i];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
    cout << "Замовлення за вартістю:" << endl;
    for (size_t i = 0; i < list.size; i++){
        char status[8];
        if (arr[i]->status == Status::WAITING){
            strcpy(status, "WAITING");
        } else if (arr[i]->status == Status::REPAIR){
            strcpy(status, "REPAIR");
        } else {
            strcpy(status, "DONE");
        }
        cout << " №" << arr[i]->id << " " << setw(9) << arr[i]->price << " " << status << endl;
    }
    Money maxPrice = arr[0]->price;
    Money minPrice = arr[list.size - 1]->price;
    Money diff = maxPrice - minPrice;

    cout << "Різниця між найдорощим і найдешевшим замовленнями: " << diff << endl;
    cout << "Виручка за завершення ремонту: " << revenue(list.head) << endl;
    delete[] arr;
    cout << "Майстри, починаючи з наступного в черзі: " << endl;
    Master *m = currMaster;
    if (m != nullptr){
        do{
            cout << " " << setw(12) << left << m->name << "виконано: " << m->repair_count << ", виручка: " << m->revenue << endl;
            m = m->next;
        } while(m != currMaster);
    }
}

void reverseJournal(OrderList &list)
{
    if (list.size == 0){
        cout << "Журнал порожній." << endl;
        return;
    }
    OrderNode *cur = list.head;
    OrderNode *temp = nullptr;
    while (cur){
        temp = cur->prev;
        cur->prev = cur->next;
        cur->next = temp;
        cur = cur->prev;
    }
    temp = list.head;
    list.head = list.tail;
    list.tail = temp;
    cout << "Журнал розвернуто. Тепер першим є замовлення №" << list.head->data.id << ", останнім №" << list.tail->data.id << "." << endl;
}

int main()
{
    OrderList *list = createList();
    QNode *qhead = nullptr;
    Action *actStack = nullptr;

    int n = 0;
    cout << "Кількість майстрів (від 1 до 5): ";
    cin >> n;
    if (cin.fail()){
        cout << "Неприпустиме значення." << endl;
        return 1;
    } else if (n < 1 || n > 5){
        cout << "Неприпустима кількість майстрів." << endl;
        return 1;
    }
    cin.ignore(1000, '\n');

    cout << "Уведіть імена майстрів (лише латинка, до 23 символів): ";
    char buf[400] = {0};
    cin.getline(buf, 400);
    if (cin.fail() || strlen(buf) == 0){
        cout << "Неможливо прочитати імена." << endl;
        delete list;
        return 1;
    }
    Master *mHead = nullptr;
    Master *mTail = nullptr;
    int masterCount = 0;
    char *token = strtok(buf, " ");
    while (token != nullptr){
        masterCount++;
        size_t tlen = strlen(token);
        if (tlen < 1 || tlen > 23){
            cout << "Ім'я має містити від 1 до 23 латинцьких літер" << endl;
            delete list;
            return 1;
        }
        for (size_t i = 0; i < tlen; i++){
            if (!isalpha(token[i])){
                cout << "Ім'я має містити від 1 до 23 латинцьких літер" << endl;
                delete list;
                return 1;
            }
        }
        Master *currCheck = mHead;
        while (currCheck){
            if (equealsIsIgnoreCase(currCheck->name, token)){
                cout << "Помилка імена майстрів не повинні повторюватися." << endl;
                Master *p = mHead;
                while (p){
                    Master *next = p->next;
                    delete p;
                    p = next;
                }
                delete list;
                return 1;
            }
            currCheck = currCheck->next;
        }
        Master *mNode = new Master;
        strcpy(mNode->name, token);
        mNode->repair_count = 0;
        mNode->next = nullptr;
        if (mHead == nullptr){
            mHead = mNode;
            mTail = mNode;
        } else {
            mTail->next = mNode;
            mTail = mNode;
        }
        token = strtok(nullptr, " ");
    }

    if (masterCount != n){
        cout << "Кількість вказаних імен не відповідає їх кількості." << endl;
        Master *p = mHead;
        while (p){
            Master *next = p->next;
            delete p;
            p = next;
        }
        delete list;
        return 1;
    }
    mTail->next = mHead;
    Master *currentMaster = mHead;

    int action;
    int id = 101;
    bool leave = false;
    do {
        cout << " > Menu" << endl;
        cout << "1 < Додати замовлення" << endl;
        cout << "2 < Журнал замовлень" << endl;
        cout << "3 < Видати замовлення майстру" << endl;
        cout << "4 < Завершити ремонт" << endl;
        cout << "5 < Видалити замовлення" << endl;
        cout << "6 < Скасувати останню дію" << endl;
        cout << "7 < Звіт" << endl;
        cout << "8 < Розвернути журнал" << endl;
        cout << "0 < Вийти" << endl;
        cout << "> ";
        cin >> action;
        cin.ignore(1000, '\n');
        if (cin.fail()){
            cout << "Неприпустиме значення" << endl; 
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        switch (action){
            case 0:
                leave = true;
                break;
            case 1:
                AddOrder(*list, qhead, actStack, id);
                break;
            case 2:
                printJournal(*list, qhead);
                break;
            case 3:
                assignToMaster(qhead, currentMaster);
                break;
            case 4:
                completeRepair(*list, currentMaster);
                break;
            case 5:
                deleteOrder(*list, qhead, actStack);
                break;
            case 6:
                undoLastAction(*list, qhead, actStack);
                break;
            case 7:
                report(*list, currentMaster);
                break;
            case 8:
                reverseJournal(*list);
                break;
            default:
                cout << "Пункту " << action << " нема" << endl;
                break;
        }
    } while (!leave);

    OrderNode *curr = list->head;
    while (curr != nullptr){
        OrderNode *next = curr->next;
        delete curr;
        curr = next;
    }
    delete list;

    while (qhead){
        QNode *next = qhead->next;
        delete qhead;
        qhead = next;
    }

    Action temp;
    popAction(actStack, temp);
    if (mHead) {
        mTail->next = nullptr;
        while (mHead){
            Master *next = mHead->next;
            delete mHead;
            mHead = next;
        }
    }

    return 0;
}