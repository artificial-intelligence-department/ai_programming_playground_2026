/*
    Задача: Сервісний центр: черга ремонтів
    Автор: Швець Аріна
    Група: ШІ-13
*/

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>

using namespace std;

const int INPUT_SIZE = 4096;
const long long MAX_PRICE = 10000000;

enum class DeviceType{
    PHONE = 1,
    LAPTOP,
    TV
};

enum class Status{
    WAITING,
    REPAIR,
    DONE
};

enum class ActionType{
    ADD,
    REMOVE
};

struct Money{
    int hrn;
    int kop;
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

union DeviceInfo{
    int imei;
    char serial[12];
    int inches;
};

struct Order{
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

struct OrderNode{
    Order order;
    OrderNode* prev;
    OrderNode* next;
};

struct OrderList{
    OrderNode* head;
    OrderNode* tail;
    int size;
};

struct QNode{
    Order* order;
    QNode* next;
};

struct Master{
    char name[24];
    int completed;
    Money earned;
    Master* next;
};

struct Action{
    ActionType type;
    Order order;
    Action* next;
};

struct MoneyNode{
    Money value;
    MoneyNode* next;
};

long long toKop(const Money& m){
    return 100LL * m.hrn + m.kop;
}

Money fromKop(long long value){
    return {int(value / 100), int(value % 100)};
}

Money operator+(const Money& a, const Money& b){
    return fromKop(toKop(a) + toKop(b));
}

Money operator-(const Money& a, const Money& b){
    return fromKop(toKop(a) - toKop(b));
}

Money operator*(const Money& a, int n){
    return fromKop(toKop(a) * n);
}

bool operator<(const Money& a, const Money& b){
    return toKop(a) < toKop(b);
}

ostream& operator<<(ostream& out, const Money& m){
    char text[32];
    sprintf(text, "%d.%02d", m.hrn, m.kop);
    return out << text;
}

bool readLine(const char* prompt, char* text, int capacity){
    cout << prompt;
    if (cin.getline(text, capacity)){
        return true;
    }
    cin.clear();
    char c;
    while (cin.get(c) && c != '\n'){
    }
    text[0] = '\0';
    return false;
}

bool error(const char* message){
    cout << "Помилка: " << message << '\n';
    return false;
}

bool isDigit(char c){
    return c >= '0' && c <= '9';
}

bool isLetter(char c){
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

bool validName(const char* text, int maximum){
    int n = strlen(text);
    if (n < 1 || n > maximum){
        return false;
    }
    for (int i = 0; i < n; i++){
        if (!isLetter(text[i])){
            return false;
        }
    }
    return true;
}

bool validDigits(const char* text, int length){
    if (int(strlen(text)) != length){
        return false;
    }
    for (int i = 0; i < length; i++){
        if (!isDigit(text[i])){
            return false;
        }
    }
    return true;
}

bool parseInt(const char* text, int& number){
    int i = 0;
    while (text[i] == ' ' || text[i] == '\t'){
        i++;
    }
    bool negative = text[i] == '-';
    if (text[i] == '-' || text[i] == '+'){
        i++;
    }
    if (!isDigit(text[i])){
        return false;
    }
    long long value = 0;
    while (isDigit(text[i])){
        value = value * 10 + text[i] - '0';
        if (value > 2147483647LL + negative){
            return false;
        }
        i++;
    }
    while (text[i] == ' ' || text[i] == '\t'){
        i++;
    }
    if (text[i] != '\0'){
        return false;
    }
    number = int(negative ? -value : value);
    return true;
}

bool readInt(const char* prompt, int& number){
    char text[INPUT_SIZE];
    return readLine(prompt, text, INPUT_SIZE) && parseInt(text, number);
}

bool parseDate(const char* text, Date& d){
    if (strlen(text) != 10 || text[2] != '.' || text[5] != '.'){
        return false;
    }
    for (int i = 0; i < 10; i++){
        if (i != 2 && i != 5 && !isDigit(text[i])){
            return false;
        }
    }
    sscanf(text, "%d.%d.%d", &d.day, &d.month, &d.year);
    if (d.year < 2000 || d.year > 2099 || d.month < 1 || d.month > 12){
        return false;
    }
    int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (d.year % 4 == 0){
        days[1] = 29;
    }
    return d.day >= 1 && d.day <= days[d.month - 1];
}

bool validSerial(const char* text){
    int n = strlen(text);
    if (n < 1 || n > 11){
        return false;
    }
    for (int i = 0; i < n; i++){
        if (!isDigit(text[i]) && !(text[i] >= 'A' && text[i] <= 'Z')){
            return false;
        }
    }
    return true;
}

void pushMoney(MoneyNode*& top, const Money& value){
    MoneyNode* node = new MoneyNode;
    node->value = value;
    node->next = top;
    top = node;
}

Money popMoney(MoneyNode*& top){
    MoneyNode* old = top;
    Money value = old->value;
    top = old->next;
    delete old;
    return value;
}

void clearMoney(MoneyNode*& top){
    while (top){
        popMoney(top);
    }
}

bool parseMoney(const char* text, Money& m){
    int i = 0;
    int hrn = 0;
    int kop = 0;
    while (isDigit(text[i])){
        if (i == 6){
            return false;
        }
        hrn = hrn * 10 + text[i] - '0';
        i++;
    }
    if (i == 0){
        return false;
    }
    if (text[i] == '.'){
        i++;
        if (!isDigit(text[i])){
            return false;
        }
        kop = (text[i] - '0') * 10;
        i++;
        if (isDigit(text[i])){
            kop += text[i] - '0';
            i++;
        }
    }
    if (text[i] != '\0'){
        return false;
    }
    m = {hrn, kop};
    return true;
}

bool rpnError(MoneyNode*& top, const char* message){
    clearMoney(top);
    cout << "Помилка у виразі: " << message << '\n';
    return false;
}

bool evalRPN(const char* expr, Money& res){
    char buffer[INPUT_SIZE];
    if (strlen(expr) >= INPUT_SIZE){
        return error("вираз задовгий.");
    }
    strcpy(buffer, expr);
    MoneyNode* top = nullptr;
    char* token = strtok(buffer, " \t");
    if (!token){
        return rpnError(top, "порожній вираз.");
    }
    while (token){
        Money value{};
        if (strlen(token) == 1 && strchr("+-*", token[0])){
            if (!top || !top->next){
                cout << "Помилка у виразі: для операції «" << token << "» бракує чисел.\n";
                clearMoney(top);
                return false;
            }
            Money b = popMoney(top);
            Money a = popMoney(top);
            switch (token[0]){
                case '+':
                    value = a + b;
                    break;
                case '-':
                    if (a < b){
                        return rpnError(top, "проміжний результат від'ємний.");
                    }
                    value = a - b;
                    break;
                case '*':
                    if (b.kop != 0 || b.hrn < 1 || b.hrn > 100){
                        return rpnError(top, "множник має бути цілим числом від 1 до 100.");
                    }
                    if (toKop(a) * b.hrn > MAX_PRICE){
                        return rpnError(top, "сума перевищує 100000.00 грн.");
                    }
                    value = a * b.hrn;
                    break;
            }
        }
        else if (!parseMoney(token, value)){
            cout << "Помилка у виразі: «" << token << "» не є числом або операцією.\n";
            clearMoney(top);
            return false;
        }
        if (toKop(value) > MAX_PRICE){
            return rpnError(top, "сума перевищує 100000.00 грн.");
        }
        pushMoney(top, value);
        token = strtok(nullptr, " \t");
    }
    if (top->next){
        int count = 0;
        for (MoneyNode* p = top; p; p = p->next){
            count++;
        }
        cout << "Помилка у виразі: у стеку залишилось чисел: " << count << ", а має бути одне.\n";
        clearMoney(top);
        return false;
    }
    res = popMoney(top);
    if (toKop(res) == 0){
        return rpnError(top, "кінцевий результат має бути більшим за 0.00 грн.");
    }
    return true;
}

OrderNode* appendOrder(OrderList& list, const Order& order){
    OrderNode* node = new OrderNode;
    node->order = order;
    node->prev = list.tail;
    node->next = nullptr;
    if (list.tail){
        list.tail->next = node;
    }
    else {
        list.head = node;
    }
    list.tail = node;
    list.size++;
    return node;
}

OrderNode* findById(const OrderList& list, int id){
    for (OrderNode* p = list.head; p; p = p->next){
        if (p->order.id == id){
            return p;
        }
    }
    return nullptr;
}

void eraseOrder(OrderList& list, OrderNode* node){
    if (node->prev){
        node->prev->next = node->next;
    }
    else {
        list.head = node->next;
    }
    if (node->next){
        node->next->prev = node->prev;
    }
    else {
        list.tail = node->prev;
    }
    delete node;
    list.size--;
}

void enqueue(QNode*& queue, Order* order){
    QNode* node = new QNode;
    node->order = order;
    node->next = nullptr;
    if (!queue || queue->order->priority < order->priority){
        node->next = queue;
        queue = node;
        return;
    }
    QNode* p = queue;
    while (p->next && p->next->order->priority >= order->priority){
        p = p->next;
    }
    node->next = p->next;
    p->next = node;
}

Order* dequeue(QNode*& queue){
    if (!queue){
        return nullptr;
    }
    QNode* old = queue;
    Order* order = old->order;
    queue = old->next;
    delete old;
    return order;
}

void removeFromQueue(QNode*& queue, int id){
    if (!queue){
        return;
    }
    if (queue->order->id == id){
        dequeue(queue);
        return;
    }
    QNode* p = queue;
    while (p->next && p->next->order->id != id){
        p = p->next;
    }
    if (p->next){
        QNode* old = p->next;
        p->next = old->next;
        delete old;
    }
}

int queueSize(const QNode* queue){
    int count = 0;
    while (queue){
        count++;
        queue = queue->next;
    }
    return count;
}

void pushAction(Action*& top, ActionType type, const Order& order){
    Action* node = new Action;
    node->type = type;
    node->order = order;
    node->next = top;
    top = node;
}

Action popAction(Action*& top){
    Action* old = top;
    Action value = *old;
    top = old->next;
    delete old;
    value.next = nullptr;
    return value;
}

bool readMasters(Master*& first){
    int n;
    if (!readInt("Кількість майстрів (від 1 до 5): ", n) || n < 1 || n > 5){
        return error("кількість майстрів має бути цілим числом від 1 до 5.");
    }
    char text[INPUT_SIZE];
    char names[5][24];
    if (!readLine("Імена майстрів через пробіл: ", text, INPUT_SIZE)){
        return error("некоректний рядок імен майстрів.");
    }
    char* token = strtok(text, " ");
    int count = 0;
    while (token && count < n && validName(token, 23)){
        for (int i = 0; i < count; i++){
            if (strcmp(names[i], token) == 0){
                return error("імена майстрів не повинні повторюватися.");
            }
        }
        strcpy(names[count], token);
        count++;
        token = strtok(nullptr, " ");
    }
    if (token || count != n){
        cout << "Помилка: кількість імен має дорівнювати " << n << ", кожне ім'я з латинських літер, до 23 символів.\n";
        return false;
    }
    Master* tail = nullptr;
    for (int i = 0; i < n; i++){
        Master* node = new Master{};
        node->completed = 0;
        node->earned = {0, 0};
        node->next = nullptr;
        strcpy(node->name, names[i]);
        if (!first){
            first = node;
        }
        else {
            tail->next = node;
        }
        tail = node;
    }
    tail->next = first;
    return true;
}

Master* findMaster(Master* first, const char* name){
    Master* p = first;
    do{
        if (strcmp(p->name, name) == 0){
            return p;
        }
        p = p->next;
    } while (p != first);
    return nullptr;
}

bool readOrder(Order& o){
    char text[INPUT_SIZE];
    int type;
    int number;
    if (!readLine("Ім'я клієнта: ", text, INPUT_SIZE) || !validName(text, 15)){
        return error("ім'я має містити від 1 до 15 латинських літер.");
    }
    strcpy(o.client.name, text);
    if (!readLine("Телефон (10 цифр): ", text, INPUT_SIZE) || !validDigits(text, 10) || text[0] != '0'){
        return error("телефон має складатися з 10 цифр і починатися з 0.");
    }
    strcpy(o.client.phone, text);
    if (!readLine("Дата прийому (ДД.ММ.РРРР): ", text, INPUT_SIZE) || !parseDate(text, o.date)){
        return error("некоректна дата.");
    }
    if (!readInt("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ", type) || type < 1 || type > 3){
        return error("тип пристрою має бути 1, 2 або 3.");
    }
    o.type = static_cast<DeviceType>(type);
    switch (o.type){
        case DeviceType::PHONE:
            if (!readLine("Останні 6 цифр IMEI: ", text, INPUT_SIZE) || !validDigits(text, 6)){
                return error("потрібно рівно 6 цифр.");
            }
            parseInt(text, number);
            o.info.imei = number;
            break;
        case DeviceType::LAPTOP:
            if (!readLine("Серійний номер: ", text, INPUT_SIZE) || !validSerial(text)){
                return error("серійний номер має містити від 1 до 11 великих латинських літер і цифр.");
            }
            o.info.serial[0] = '\0';
            strcpy(o.info.serial, text);
            break;
        case DeviceType::TV:
            if (!readInt("Діагональ (від 19 до 100 дюймів): ", number) || number < 19 || number > 100){
                return error("діагональ має бути від 19 до 100 дюймів.");
            }
            o.info.inches = number;
            break;
    }
    if (!readLine("Опис несправності: ", text, INPUT_SIZE) || strlen(text) < 1 || strlen(text) > 80){
        return error("опис має містити від 1 до 80 байтів.");
    }
    strcpy(o.problem, text);
    if (!readInt("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ", o.priority) || o.priority < 1 || o.priority > 3){
        return error("пріоритет має бути 1, 2 або 3.");
    }
    if (!readLine("Вартість (обернений польський запис): ", text, INPUT_SIZE)){
        return error("не вдалося зчитати вираз або він задовгий.");
    }
    return evalRPN(text, o.price);
}

const char* statusName(Status status){
    if (status == Status::WAITING){
        return "WAITING";
    }
    if (status == Status::REPAIR){
        return "REPAIR";
    }
    return "DONE";
}

ostream& operator<<(ostream& out, const Order& o){
    char date[32];
    char details[32];
    const char* type;
    sprintf(date, "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);
    if (o.type == DeviceType::PHONE){
        type = "PHONE";
        sprintf(details, "IMEI %06d", o.info.imei);
    }
    else if (o.type == DeviceType::LAPTOP){
        type = "LAPTOP";
        sprintf(details, "SN %s", o.info.serial);
    }
    else {
        type = "TV";
        sprintf(details, "%d inch", o.info.inches);
    }
    out << "| " << right << setw(10) << o.id << " | "
        << left << setw(15) << o.client.name << " | "
        << setw(10) << o.client.phone << " | " << setw(10) << date << " | "
        << setw(6) << type << " | " << setw(14) << details << " | "
        << right << setw(2) << o.priority << " | "
        << left << setw(7) << statusName(o.status) << " | "
        << right << setw(9) << o.price << " |\n";
    return out;
}

void addOrder(OrderList& list, QNode*& queue, Action*& history, int& nextId){
    Order order{};
    if (!readOrder(order)){
        return;
    }
    order.id = nextId;
    nextId++;
    order.status = Status::WAITING;
    OrderNode* node = appendOrder(list, order);
    enqueue(queue, &node->order);
    pushAction(history, ActionType::ADD, order);
    cout << "Замовлення №" << order.id << " додано: вартість " << order.price << " грн, у черзі на ремонт: " << queueSize(queue) << ".\n";
}

void showJournal(const OrderList& list, const QNode* queue){
    const char* border = "+------------+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    if (!list.head){
        cout << "Журнал порожній.\n";
    }
    else {
        cout << border << "|          № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n" << border;
        for (OrderNode* p = list.head; p; p = p->next){
            cout << p->order;
        }
        cout << border;
    }
    cout << "Усього замовлень: " << list.size << ", у черзі на ремонт: " << queueSize(queue) << '\n';
}

void assignOrder(QNode*& queue, Master*& nextMaster){
    Order* order = dequeue(queue);
    if (!order){
        cout << "Черга на ремонт порожня.\n";
        return;
    }
    order->status = Status::REPAIR;
    strcpy(order->master, nextMaster->name);
    cout << "Замовлення №" << order->id << " (пріоритет " << order->priority << ") передано майстру " << nextMaster->name << ".\n"
         << "Несправність: " << order->problem << '\n' << "У черзі залишилось: " << queueSize(queue) << '\n';
    nextMaster = nextMaster->next;
}

OrderNode* requestOrder(const OrderList& list){
    int id;
    if (!readInt("Номер замовлення: ", id)){
        error("номер замовлення має бути цілим числом.");
        return nullptr;
    }
    OrderNode* node = findById(list, id);
    if (!node){
        cout << "Замовлення №" << id << " не знайдено.\n";
    }
    return node;
}

void finishRepair(const OrderList& list, Master* masters){
    OrderNode* node = requestOrder(list);
    if (!node){
        return;
    }
    Order& o = node->order;
    if (o.status == Status::WAITING){
        cout << "Замовлення №" << o.id << " ще не передано майстру.\n";
        return;
    }
    if (o.status == Status::DONE){
        cout << "Замовлення №" << o.id << " уже завершено.\n";
        return;
    }
    Master* m = findMaster(masters, o.master);
    if (!m){
        return;
    }
    o.status = Status::DONE;
    m->completed++;
    m->earned = m->earned + o.price;
    cout << "Ремонт замовлення №" << o.id << " завершено. Майстер " << m->name << ": виконано " << m->completed << ", виручка " << m->earned << " грн.\n";
}

void deleteOrder(OrderList& list, QNode*& queue, Action*& history){
    OrderNode* node = requestOrder(list);
    if (!node){
        return;
    }
    if (node->order.status != Status::WAITING){
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return;
    }
    int id = node->order.id;
    pushAction(history, ActionType::REMOVE, node->order);
    removeFromQueue(queue, id);
    eraseOrder(list, node);
    cout << "Замовлення №" << id << " видалено. У журналі: " << list.size << ", у черзі: " << queueSize(queue) << ".\n";
}

void undoAction(OrderList& list, QNode*& queue, Action*& history){
    if (!history){
        cout << "Немає дій для скасування.\n";
        return;
    }
    Action action = popAction(history);
    int id = action.order.id;
    if (action.type == ActionType::REMOVE){
        OrderNode* node = appendOrder(list, action.order);
        enqueue(queue, &node->order);
        cout << "Скасовано видалення замовлення №" << id << ": його повернуто в кінець журналу і в чергу.\n";
    }
    else {
        OrderNode* node = findById(list, id);
        if (node && node->order.status == Status::WAITING){
            removeFromQueue(queue, id);
            eraseOrder(list, node);
            cout << "Скасовано додавання замовлення №" << id << ".\n";
        }
        else {
            cout << "Додавання замовлення №" << id << " скасувати неможливо: його вже передано майстру.\n";
        }
    }
}

Money revenue(const OrderNode* p){
    if (!p){
        return {0, 0};
    }
    if (p->order.status == Status::DONE){
        return p->order.price + revenue(p->next);
    }
    return revenue(p->next);
}

void sortOrders(Order** orders, int n){
    for (int i = 0; i < n - 1; i++){
        for (int j = 0; j < n - 1 - i; j++){
            Order* a = orders[j];
            Order* b = orders[j + 1];
            if (a->price < b->price || (toKop(a->price) == toKop(b->price) && a->id > b->id)){
                orders[j] = b;
                orders[j + 1] = a;
            }
        }
    }
}

void showReport(const OrderList& list, Master* nextMaster){
    Money difference{0, 0};
    if (!list.head){
        cout << "Журнал порожній.\n";
    }
    else {
        Order** orders = new Order*[list.size];
        int i = 0;
        for (OrderNode* p = list.head; p; p = p->next){
            orders[i] = &p->order;
            i++;
        }
        sortOrders(orders, list.size);
        cout << "Замовлення за вартістю:\n";
        for (i = 0; i < list.size; i++){
            cout << "  №" << orders[i]->id << "  " << right << setw(9) << orders[i]->price << " грн " << statusName(orders[i]->status) << '\n';
        }
        difference = orders[0]->price - orders[list.size - 1]->price;
        delete[] orders;
    }
    cout << "Різниця між найдорожчим і найдешевшим: " << difference << " грн\n" << "Виручка за завершеними ремонтами: " << revenue(list.head) << " грн\n"
         << "Майстри, починаючи з наступного в черзі:\n";
    Master* p = nextMaster;
    do{
        cout << "  " << left << setw(23) << p->name << " виконано: " << p->completed
             << ", виручка: " << p->earned << " грн\n";
        p = p->next;
    } while (p != nextMaster);
    cout << right;
}

void reverseJournal(OrderList& list){
    if (!list.head){
        cout << "Журнал порожній.\n";
        return;
    }
    OrderNode* p = list.head;
    while (p){
        OrderNode* next = p->next;
        p->next = p->prev;
        p->prev = next;
        p = next;
    }
    OrderNode* oldHead = list.head;
    list.head = list.tail;
    list.tail = oldHead;
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head->order.id << ", останнім №" << list.tail->order.id << ".\n";
}

void clearMasters(Master*& first){
    if (!first){
        return;
    }
    Master* p = first->next;
    while (p != first){
        Master* old = p;
        p = p->next;
        delete old;
    }
    delete first;
    first = nullptr;
}

void freeMemory(OrderList& list, QNode*& queue, Action*& history, Master*& masters){
    while (queue){
        dequeue(queue);
    }
    while (history){
        popAction(history);
    }
    while (list.head){
        eraseOrder(list, list.head);
    }
    clearMasters(masters);
}

void printMenu(){
    cout << "\n1. Додати замовлення\n";
    cout << "2. Журнал замовлень\n";
    cout << "3. Видати замовлення майстру\n";
    cout << "4. Завершити ремонт\n";
    cout << "5. Видалити замовлення\n";
    cout << "6. Скасувати останню дію\n";
    cout << "7. Звіт\n";
    cout << "8. Розвернути журнал\n";
    cout << "0. Вийти\n";
}

int main(){
    OrderList list;
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
    QNode* queue = nullptr;
    Action* history = nullptr;
    Master* masters = nullptr;
    if (!readMasters(masters)){
        return 0;
    }
    Master* nextMaster = masters;
    int nextId = 101;
    int choice = -1;
    do{
        printMenu();
        if (!readInt("Ваш вибір: ", choice)){
            if (!cin){
                break;
            }
            error("введіть номер пункту меню.");
            continue;
        }
        switch (choice){
            case 1:
                addOrder(list, queue, history, nextId);
                break;
            case 2:
                showJournal(list, queue);
                break;
            case 3:
                assignOrder(queue, nextMaster);
                break;
            case 4:
                finishRepair(list, masters);
                break;
            case 5:
                deleteOrder(list, queue, history);
                break;
            case 6:
                undoAction(list, queue, history);
                break;
            case 7:
                showReport(list, nextMaster);
                break;
            case 8:
                reverseJournal(list);
                break;
            case 0:
                break;
            default:
                cout << "Помилка: пункту " << choice << " немає в меню.\n";
        }
    } while (choice != 0 && cin);
    freeMemory(list, queue, history, masters);
    return 0;
}