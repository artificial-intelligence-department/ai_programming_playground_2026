/*
Сервісний центр
Перерва Олександр
ШІ-11
*/
#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionType { ADD, REMOVE };

struct Money {
    int hrn;
    int kop;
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

union DeviceInfo {
    int imei;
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
    int priority;
    Money price;
    Status status;
    char master[24];
};

struct OrderNode {
    Order data;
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
    char name[24];
    int done;
    Money revenue;
    Master *next;
};

struct Action {
    ActionType kind;
    Order order;
    Action *next;
};

struct NumNode {
    Money value;
    NumNode *next;
};
const Money LIMIT = {100000, 0};
Money makeMoney(long long totalKop){
    Money m;
    m.hrn = (int)(totalKop / 100);
    m.kop = (int)(totalKop % 100);
    return m;
}

Money operator+(const Money &a, const Money &b){
    return makeMoney((long long)a.hrn * 100 + a.kop + (long long)b.hrn * 100 + b.kop);
}

Money operator-(const Money &a, const Money &b){
    return makeMoney((long long)a.hrn * 100 + a.kop - (long long)b.hrn * 100 - b.kop);
}

Money operator*(const Money &a, int k){
    return makeMoney(((long long)a.hrn * 100 + a.kop) * k);
}

bool operator<(const Money &a, const Money &b){
    return (long long)a.hrn * 100 + a.kop < (long long)b.hrn * 100 + b.kop;
}

ostream &operator<<(ostream &os, const Money &m){
    return os<<m.hrn<<'.'<<setfill('0')<<setw(2)<<m.kop<<setfill(' ');
}

const char *typeName(DeviceType type){
    if(type == DeviceType::PHONE) return "PHONE";
    if(type == DeviceType::LAPTOP) return "LAPTOP";
    return "TV";
}

const char *statusName(Status status){
    if(status == Status::WAITING) return "WAITING";
    if(status == Status::REPAIR) return "REPAIR";
    return "DONE";
}

ostream &operator<<(ostream &os, const Order &o){
    os<<"| "<<left<<setw(3)<<o.id<<" | "<<setw(15)<<o.client.name<<" | "
      <<setw(10)<<o.client.phone<<" | ";
    os<<setfill('0')<<right<<setw(2)<<o.date.day<<'.'<<setw(2)<<o.date.month<<'.'
      <<setw(4)<<o.date.year<<setfill(' ')<<left<<" | "<<setw(6)<<typeName(o.type)<<" | ";
    int used;
    if(o.type == DeviceType::PHONE){
        os<<"IMEI "<<setfill('0')<<right<<setw(6)<<o.info.imei<<setfill(' ')<<left;
        used = 11;
    } else if(o.type == DeviceType::LAPTOP){
        os<<"SN "<<o.info.serial;
        used = 3 + strlen(o.info.serial);
    } else{
        os<<o.info.inches<<" inch";
        used = (o.info.inches >= 100 ? 3 : 2) + 5;
    }
    int priceDigits = 1;
    for(int t = o.price.hrn; t >= 10; t /= 10){
        priceDigits++;
    }
    os<<setw(14 - used)<<""<<" | "<<setw(2)<<o.priority<<" | "<<setw(7)<<statusName(o.status)
      <<" | "<<setw(9 - (priceDigits + 3))<<""<<o.price<<" |"<<right;
    return os;
}

bool readLine(char *buf, int size){
    cin.getline(buf, size);
    return !cin.fail();
}

// стек, обернений польський запис
void push(NumNode *&top, const Money &value){
    NumNode *node = new NumNode;
    node->value = value;
    node->next = top;
    top = node;
}

Money pop(NumNode *&top){
    NumNode *node = top;
    Money value = node->value;
    top = node->next;
    delete node;
    return value;
}

bool pol(const char *ex, Money &res){
    char *copy = new char[strlen(ex) + 1];
    strcpy(copy, ex);
    NumNode *top = nullptr;
    int count = 0;
    bool ok = true;
    char *t = strtok(copy, " ");
    if(t == NULL){
        printf("Помилка\n");
        delete[] copy;
        return false;
    }
    while(t != NULL && ok){
        int i = 0, intPart = 0, intDigits = 0, fd = 0, fdDigits = 0;
        while(t[i] >= '0' && t[i] <= '9'){
            if(intDigits < 6) intPart = intPart * 10 + (t[i] - '0');
            intDigits++;
            i++;
        }
        bool isNum = (intDigits >= 1 && intDigits <= 6);
        if(t[i] == '.'){
            i++;
            while(t[i] >= '0' && t[i] <= '9'){
                if(fdDigits < 2) fd = fd * 10 + (t[i] - '0');
                fdDigits++;
                i++;
            }
            if(fdDigits == 0 || fdDigits > 2) isNum = false;
            if(fdDigits == 1) fd *= 10;
        }
        if(t[i] != '\0') isNum = false;
        if(isNum){
            Money value = {intPart, fd};
            if(LIMIT < value){
                printf("Помилка\n");
                ok = false;
            } else{
                push(top, value);
                count++;
            }
        } else if(strlen(t) == 1 && (*t == '+' || *t == '-' || *t == '*')){
            if(count < 2){
                printf("Помилка\n");
                ok = false;
            } else{
                Money b = pop(top);
                Money a = pop(top);
                count -= 2;
                Money r = {0, 0};
                if(*t == '+'){
                    r = a + b;
                } else if(*t == '-'){
                    if(a < b){
                        printf("Помилка\n");
                        ok = false;
                    } else{
                        r = a - b;
                    }
                } else{
                    if(b.kop != 0 || b.hrn < 1 || b.hrn > 100){
                        printf("Помилка.\n");
                        ok = false;
                    } else{
                        r = a * b.hrn;
                    }
                }
                if(ok && LIMIT < r){
                    printf("Помилка\n");
                    ok = false;
                }
                if(ok){
                    push(top, r);
                    count++;
                }
            }
        } else{
            printf("Помилка\n");
            ok = false;
        }
        t = strtok(NULL, " ");
    }
    if(ok && count != 1){
        printf("Помилка\n");
        ok = false;
    }
    if(ok){
        Money result = pop(top);
        Money zero = {0, 0};
        if(!(zero < result)){
            printf("Помилка: вартість має бути більшою за 0\n");
            ok = false;
        } else{
            res = result;
        }
    }
    while(top != nullptr){
        pop(top);
    }
    delete[] copy;
    return ok;
}

OrderNode *pushBack(OrderList &list, const Order &o){
    OrderNode *node = new OrderNode;
    node->data = o;
    node->prev = list.tail;
    node->next = nullptr;
    if(list.tail != nullptr){
        list.tail->next = node;
    } else{
        list.head = node;
    }
    list.tail = node;
    list.size++;
    return node;
}

OrderNode *findById(const OrderList &list, int id){
    OrderNode *p = list.head;
    while(p != nullptr){
        if(p->data.id == id) return p;
        p = p->next;
    }
    return nullptr;
}

void removeNode(OrderList &list, OrderNode *node){
    if(node->prev != nullptr){
        node->prev->next = node->next;
    } else{
        list.head = node->next;
    }
    if(node->next != nullptr){
        node->next->prev = node->prev;
    } else{
        list.tail = node->prev;
    }
    delete node;
    list.size--;
}

void reverseList(OrderList &list){
    OrderNode *p = list.head;
    while(p != nullptr){
        OrderNode *k = p->next;
        p->next = p->prev;
        p->prev = k;
        p = k;
    }
    OrderNode *k = list.head;
    list.head = list.tail;
    list.tail = k;
}

Money revenue(const OrderNode *p){
    Money zero = {0, 0};
    if(p == nullptr) return zero;
    Money rest = revenue(p->next);
    if(p->data.status == Status::DONE){
        rest = rest + p->data.price;
    }
    return rest;
}

// пріоритетна черга
void enqueue(QNode *&head, Order *o){
    QNode *node = new QNode;
    node->order = o;
    node->next = nullptr;
    if(head == nullptr || o->priority > head->order->priority){
        node->next = head;
        head = node;
        return;
    }
    QNode *cur = head;
    while(cur->next != nullptr && cur->next->order->priority >= o->priority){
        cur = cur->next;
    }
    node->next = cur->next;
    cur->next = node;
}

Order *dequeue(QNode *&head){
    QNode *node = head;
    Order *o = node->order;
    head = node->next;
    delete node;
    return o;
}

void remove(QNode *&head, const Order *o){
    QNode *prev = nullptr;
    QNode *cur = head;
    while(cur != nullptr){
        if(cur->order == o){
            if(prev == nullptr){
                head = cur->next;
            } else{
                prev->next = cur->next;
            }
            delete cur;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

int queueSize(const QNode *head){
    int count = 0;
    while(head != nullptr){
        count++;
        head = head->next;
    }
    return count;
}

// стек
void pushAction(Action *&top, ActionType kind, const Order &o){
    Action *node = new Action;
    node->kind = kind;
    node->order = o;
    node->next = top;
    top = node;
}

void popAction(Action *&top){
    Action *node = top;
    top = node->next;
    delete node;
}

// кільцевий список
Master *readMasters(){
    char line[256] = {};
    char names[5][24];
    printf("Кількість майстрів (від 1 до 5): ");
    if(!readLine(line, sizeof(line)) || strlen(line) != 1 || line[0] < '1' || line[0] > '5'){
        printf("Помилка: кількість майстрів має бути цілим числом від 1 до 5.\n");
        return nullptr;
    }
    int n = line[0] - '0';
    printf("Імена майстрів через пробіл: ");
    bool ok = readLine(line, sizeof(line));
    int count = 0;
    char *t = strtok(line, " ");
    while(ok && t != NULL){
        int len = strlen(t);
        if(count == n || len > 23){
            ok = false;
        }
        for(int i = 0; ok && i < len; i++){
            if(!((t[i] >= 'a' && t[i] <= 'z') || (t[i] >= 'A' && t[i] <= 'Z'))) ok = false;
        }
        if(ok){
            strcpy(names[count++], t);
            t = strtok(NULL, " ");
        }
    }
    if(!ok || count != n){
        printf("Помилка\n");
        return nullptr;
    }
    for(int i = 0; i < n - 1; i++){
        for(int j = i + 1; j < n; j++){
            if(strcmp(names[i], names[j]) == 0){
                printf("Помилка\n");
                return nullptr;
            }
        }
    }
    Master *first = nullptr, *last = nullptr;
    for(int i = 0; i < n; i++){
        Master *m = new Master;
        strcpy(m->name, names[i]);
        m->done = 0;
        m->revenue = makeMoney(0);
        m->next = nullptr;
        if(first == nullptr){
            first = m;
        } else{
            last->next = m;
        }
        last = m;
    }
    last->next = first;
    return first;
}

void addOrder(OrderList &list, QNode *&queue, Action *&actions, int &nextId){
    Order o;
    memset(&o, 0, sizeof(o));
    char line[256] = {};
    bool r;
    int len;
    bool ok;
    printf("Ім'я клієнта: ");
    r = readLine(line, sizeof(line));
    len = strlen(line);
    ok = (r && len >= 1 && len <= 15);
    for(int i = 0; ok && i < len; i++){
        if(!((line[i] >= 'a' && line[i] <= 'z') || (line[i] >= 'A' && line[i] <= 'Z'))) ok = false;
    }
    if(!ok){
        printf("Помилка: ім'я має містити від 1 до 15 латинських літер.\n");
        return;
    }
    strcpy(o.client.name, line);
    printf("Телефон (10 цифр): ");
    r = readLine(line, sizeof(line));
    len = strlen(line);
    ok = (r && len == 10 && line[0] == '0');
    for(int i = 0; ok && i < len; i++){
        if(line[i] < '0' || line[i] > '9') ok = false;
    }
    if(!ok){
        printf("Помилка: телефон має складатися з 10 цифр і починатися з 0.\n");
        return;
    }
    strcpy(o.client.phone, line);
    printf("Дата прийому (ДД.ММ.РРРР): ");
    r = readLine(line, sizeof(line));
    len = strlen(line);
    ok = (r && len == 10 && line[2] == '.' && line[5] == '.');
    for(int i = 0; ok && i < len; i++){
        if(i != 2 && i != 5 && (line[i] < '0' || line[i] > '9')) ok = false;
    }
    if(!ok){
        printf("Помилка: дата має бути у форматі ДД.ММ.РРРР.\n");
        return;
    }
    int day = (line[0] - '0') * 10 + (line[1] - '0');
    int month = (line[3] - '0') * 10 + (line[4] - '0');
    int year = (line[6] - '0') * 1000 + (line[7] - '0') * 100 + (line[8] - '0') * 10 + (line[9] - '0');
    int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if((year % 4 == 0 && year % 100 != 0) || year % 400 == 0) days[1] = 29;
    if(year < 2000 || year > 2099 || month < 1 || month > 12 || day < 1 || day > days[month - 1]){
        printf("Помилка: некоректна дата.\n");
        return;
    }
    o.date.day = day;
    o.date.month = month;
    o.date.year = year;

    printf("Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ");
    r = readLine(line, sizeof(line));
    if(!r || strlen(line) != 1 || line[0] < '1' || line[0] > '3'){
        printf("Помилка: тип пристрою має бути 1, 2 або 3.\n");
        return;
    }
    o.type = (DeviceType)(line[0] - '0');
    if(o.type == DeviceType::PHONE){
        printf("Останні 6 цифр IMEI: ");
        r = readLine(line, sizeof(line));
        len = strlen(line);
        ok = (r && len == 6);
        int imei = 0;
        for(int i = 0; ok && i < len; i++){
            if(line[i] < '0' || line[i] > '9') ok = false;
            else imei = imei * 10 + (line[i] - '0');
        }
        if(!ok){
            printf("Помилка: потрібно рівно 6 цифр.\n");
            return;
        }
        o.info.imei = imei;
    } else if(o.type == DeviceType::LAPTOP){
        printf("Серійний номер (до 11 символів): ");
        r = readLine(line, sizeof(line));
        len = strlen(line);
        ok = (r && len >= 1 && len <= 11);
        for(int i = 0; ok && i < len; i++){
            if(!((line[i] >= '0' && line[i] <= '9') || (line[i] >= 'A' && line[i] <= 'Z'))) ok = false;
        }
        if(!ok){
            printf("Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр.\n");
            return;
        }
        strcpy(o.info.serial, line);
    } else{
        printf("Діагональ (дюймів): ");
        r = readLine(line, sizeof(line));
        len = strlen(line);
        ok = (r && len >= 1 && len <= 3);
        int inches = 0;
        for(int i = 0; ok && i < len; i++){
            if(line[i] < '0' || line[i] > '9') ok = false;
            else inches = inches * 10 + (line[i] - '0');
        }
        if(!ok || inches < 19 || inches > 100){
            printf("Помилка: діагональ має бути цілим числом від 19 до 100.\n");
            return;
        }
        o.info.inches = inches;
    }
    printf("Опис несправності: ");
    r = readLine(line, sizeof(line));
    len = strlen(line);
    if(!r || len < 1 || len > 80){
        printf("Помилка: опис має містити від 1 до 80 байтів.\n");
        return;
    }
    strcpy(o.problem, line);
    printf("Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ");
    r = readLine(line, sizeof(line));
    if(!r || strlen(line) != 1 || line[0] < '1' || line[0] > '3'){
        printf("Помилка: пріоритет має бути 1, 2 або 3.\n");
        return;
    }
    o.priority = line[0] - '0';
    printf("Вартість (обернений польський запис): ");
    r = readLine(line, sizeof(line));
    if(!r){
        printf("Помилка у виразі: вираз занадто довгий.\n");
        return;
    }
    if(!pol(line, o.price)) return;
    o.id = nextId++;
    o.status = Status::WAITING;
    OrderNode *node = pushBack(list, o);
    enqueue(queue, &node->data);
    pushAction(actions, ActionType::ADD, o);
    cout<<"Замовлення №"<<o.id<<" додано: вартість "<<o.price<<" грн, у черзі на ремонт: "
        <<queueSize(queue)<<"."<<endl;
}

void showJournal(const OrderList &list, const QNode *queue){
    if(list.head == nullptr){
        printf("Журнал порожній.\n");
        return;
    }
    const char *line = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    printf("%s", line);
    printf("| №   | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  | Вартість  |\n");
    printf("%s", line);
    OrderNode *p = list.head;
    while(p != nullptr){
        cout<<p->data<<endl;
        p = p->next;
    }
    printf("%s", line);
    printf("Усього замовлень: %d, у черзі на ремонт: %d\n", list.size, queueSize(queue));
}

void assign(QNode *&queue, Master *&current){
    if(queue == nullptr){
        printf("Черга на ремонт порожня.\n");
        return;
    }
    Order *o = dequeue(queue);
    o->status = Status::REPAIR;
    strcpy(o->master, current->name);
    printf("Замовлення №%d (пріоритет %d) передано майстру %s.\n", o->id, o->priority, current->name);
    printf("Несправність: %s\n", o->problem);
    printf("У черзі залишилось: %d\n", queueSize(queue));
    current = current->next;
}

void finish(const OrderList &list, Master *current){
    char line[256] = {};
    printf("Номер замовлення: ");
    bool r = readLine(line, sizeof(line));
    int len = strlen(line);
    int id = 0;
    bool ok = (r && len >= 1 && len <= 9);
    for(int i = 0; ok && i < len; i++){
        if(line[i] < '0' || line[i] > '9') ok = false;
        else id = id * 10 + (line[i] - '0');
    }
    if(!ok){
        printf("Помилка: номер замовлення має бути цілим числом.\n");
        return;
    }
    OrderNode *node = findById(list, id);
    if(node == nullptr){
        printf("Замовлення №%d не знайдено.\n", id);
        return;
    }
    if(node->data.status == Status::WAITING){
        printf("Замовлення №%d ще не передано майстру.\n", id);
        return;
    }
    if(node->data.status == Status::DONE){
        printf("Замовлення №%d уже завершено.\n", id);
        return;
    }
    Master *m = current;
    do{
        if(strcmp(m->name, node->data.master) == 0) break;
        m = m->next;
    } while(m != current);
    node->data.status = Status::DONE;
    m->done++;
    m->revenue = m->revenue + node->data.price;
    cout<<"Ремонт замовлення №"<<id<<" завершено. Майстер "<<m->name<<": виконано "
        <<m->done<<", виручка "<<m->revenue<<" грн."<<endl;
}

void deleteOrder(OrderList &list, QNode *&queue, Action *&actions){
    char line[256] = {};
    printf("Номер замовлення: ");
    bool r = readLine(line, sizeof(line));
    int len = strlen(line);
    int id = 0;
    bool ok = (r && len >= 1 && len <= 9);
    for(int i = 0; ok && i < len; i++){
        if(line[i] < '0' || line[i] > '9') ok = false;
        else id = id * 10 + (line[i] - '0');
    }
    if(!ok){
        printf("Помилка\n");
        return;
    }
    OrderNode *node = findById(list, id);
    if(node == nullptr){
        printf("Замовлення №%d не знайдено.\n", id);
        return;
    }
    if(node->data.status != Status::WAITING){
        printf("Видалити можна лише замовлення, яке очікує в черзі\n");
        return;
    }
    pushAction(actions, ActionType::REMOVE, node->data);
    remove(queue, &node->data);
    removeNode(list, node);
    printf("Замовлення №%d видалено. У журналі: %d, у черзі: %d.\n", id, list.size, queueSize(queue));
}

void undo(OrderList &list, QNode *&queue, Action *&actions){
    if(actions == nullptr){
        printf("Немає дій для скасування\n");
        return;
    }
    int id = actions->order.id;
    if(actions->kind == ActionType::ADD){
        OrderNode *node = findById(list, id);
        if(node == nullptr){
            printf("Замовлення №%d не знайдено.\n", id);
        } else if(node->data.status != Status::WAITING){
            printf("Додавання замовлення №%d скасувати неможливо: його вже передано майстру\n", id);
        } else{
            remove(queue, &node->data);
            removeNode(list, node);
            printf("Скасовано додавання замовлення №%d: його вилучено з журналу і з черги\n", id);
        }
    } else{
        OrderNode *node = pushBack(list, actions->order);
        enqueue(queue, &node->data);
        printf("Скасовано видалення замовлення №%d: його повернуто в кінець журналу і в чергу\n", id);
    }
    popAction(actions);
}

void showReport(const OrderList &list, Master *current){
    if(list.head == nullptr){
        printf("Журнал порожній.\n");
        return;
    }
    int n = list.size;
    Order **arr = new Order*[n];
    OrderNode *p = list.head;
    for(int i = 0; i < n; i++){
        *(arr + i) = &p->data;
        p = p->next;
    }
    for(int i = 0; i < n - 1; i++){
        int best = i;
        for(int j = i + 1; j < n; j++){
            Order *a = *(arr + j);
            Order *b = *(arr + best);
            bool before = false;
            if(b->price < a->price){
                before = true;
            } else if(!(a->price < b->price) && a->id < b->id){
                before = true;
            }
            if(before){
                best = j;
            }
        }
        if(best != i){
            Order *k = *(arr + i);
            *(arr + i) = *(arr + best);
            *(arr + best) = k;
        }
    }
    printf("Замовлення за вартістю:\n");
    for(int i = 0; i < n; i++){
        cout<<"№"<<arr[i]->id<<" "<<arr[i]->price<<" грн "<<statusName(arr[i]->status)<<endl;
    }
    cout<<"Різниця між найдорожчим і найдешевшим: "<<(arr[0]->price - arr[n - 1]->price)<<" грн"<<endl;
    delete[] arr;
    arr = nullptr;
    cout<<"Виручка за завершеними ремонтами: "<<revenue(list.head)<<" грн"<<endl;
    printf("Майстри, починаючи з наступного в черзі:\n");
    Master *m = current;
    do{
        cout<<m->name<<" виконано: "<<m->done<<", виручка: "<<m->revenue<<" грн"<<endl;
        m = m->next;
    } while(m != current);
}

void reverseJournal(OrderList &list){
    if(list.head == nullptr){
        printf("Журнал порожній.\n");
        return;
    }
    reverseList(list);
    printf("Журнал розвернуто: тепер першим іде замовлення №%d, останнім №%d.\n", list.head->data.id, list.tail->data.id);
}

int main(){
    Master *masters = readMasters();
    if(masters == nullptr) return 1;
    Master *current = masters;
    OrderList list = {nullptr, nullptr, 0};
    QNode *queue = nullptr;
    Action *actions = nullptr;
    int nextId = 101;
    char line[64] = {};
    bool exit = false;
    do{
        printf("================================================\nВиберіть пункт меню:\n1 - Додати замовлення\n2 - Журнал замовлень\n3 - Видати замовлення майстру"
               "\n4 - Завершити ремонт\n5 - Видалити замовлення\n6 - Скасувати останню дію\n7 - Звіт\n8 - Розвернути журнал\n0 - Вихід з програми\n");
        printf("Ваш вибір: ");
        bool r = readLine(line, sizeof(line));
        int len = strlen(line);
        int menuOption = 0;
        if(!r){
            menuOption = -1;
        } else{
            bool ok = (r && len >= 1 && len <= 3);
            for(int i = 0; ok && i < len; i++){
                if(line[i] < '0' || line[i] > '9') ok = false;
                else menuOption = menuOption * 10 + (line[i] - '0');
            }
            if(!ok){
                printf("Помилка\n");
                menuOption = -2;
            } else if(menuOption > 8){
                printf("Помилка\n");
                menuOption = -2;
            }
        }
        switch(menuOption){
            case(1):
                addOrder(list, queue, actions, nextId);
                break;
            case(2):
                showJournal(list, queue);
                break;
            case(3):
                assign(queue, current);
                break;
            case(4):
                finish(list, current);
                break;
            case(5):
                deleteOrder(list, queue, actions);
                break;
            case(6):
                undo(list, queue, actions);
                break;
            case(7):
                showReport(list, current);
                break;
            case(8):
                reverseJournal(list);
                break;
            case(0):
            case(-1):
                exit = true;
                break;
            default:
                break;
        }
    } while(!exit);
    while(list.head != nullptr){
        removeNode(list, list.head);
    }
    while(queue != nullptr){
        dequeue(queue);
    }
    while(actions != nullptr){
        popAction(actions);
    }
    Master *last = masters;
    while(last->next != masters){
        last = last->next;
    }
    last->next = nullptr;
    while(masters != nullptr){
        Master *k = masters->next;
        delete masters;
        masters = k;
    }
}