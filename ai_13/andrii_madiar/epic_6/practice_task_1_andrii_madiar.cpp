/*
Задача:  Сервісний центр: черга ремонтів
Автор:   Мадяр Андрій
Група:   ШІ-13
*/
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cctype>
#include <cstdio>
using namespace std;
//Структури, юніони
enum class DeviceType{ PHONE = 1, LAPTOP, TV};
enum class Status{ WAITING, REPAIR, DONE};
enum class ActionType{ ADD, REMOVE};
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
    char cName[16];
    char phone[11];
};
union DeviceInfo{
    int imei;
    char serial[12];
    int inches;
};
struct Master{
    char name[24];
    int done = 0;
    Money made = {0, 0};
    Master* next = nullptr;
};
struct Order{
    int id;
    Client client;
    Date date;
    DeviceType type;
    DeviceInfo info;
    char problem[81];
    int prior;
    Money price;
    Status status;
    char master[24];
};
struct OrderNode{
    Order data;
    OrderNode* next = nullptr;
    OrderNode* prev = nullptr;
};
struct OrderList{
    OrderNode* head = nullptr;
    OrderNode* tail = nullptr;
    int size = 0;
};
struct QNode{
    Order* order;
    QNode* next = nullptr;
};
struct QPrior{
    QNode* head = nullptr;
    int size = 0;
};
struct Action{
    ActionType type;
    Order order;
    Action* next;
};
struct PolishNode{
    int num;
    PolishNode* next;
};
//перевантаження операторів і відповідні допоміжні функції перед ними(їх ще можна буде заюзати деінде)
int inKop(const Money &h){
    return h.hrn * 100 + h.kop;
}
Money inMon(int kop){
    return {kop / 100 ,kop % 100};
}
Money operator+(const Money &h, const Money &k){
    return inMon(inKop(h) + inKop(k));
}
Money operator-(const Money &h, const Money &k){
    return inMon(inKop(h) - inKop(k));
}
Money operator*(const Money &h, int k){
    return inMon(inKop(h) * k);
}
bool operator<(const Money &h, const Money &k){
    return inKop(h) < inKop(k);
}
void MonToText(const Money &h, char *buf){
    sprintf(buf, "%d.%02d", h.hrn, h.kop);//записує інтові в масив наче вони текст
}
ostream &operator<<(ostream &os, const Money &h){
    char buf[16];
    MonToText(h, buf);
    return os << buf;
}
const char *switchType(DeviceType type){
    switch(type){
        case DeviceType::PHONE: return "PHONE";
        case DeviceType::LAPTOP: return "LAPTOP";
        default: return "TV";
    }
}
const char *switchStatus(Status status){
    switch(status){
        case Status::WAITING: return "WAITING";
        case Status::REPAIR: return "REPAIR";
        default: return "DONE";
    }
}
ostream& operator<<(ostream &os, const Order &o) {
    char date[16], details[24], price[16];
    sprintf(date, "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);
    if(o.type == DeviceType::PHONE){
        sprintf(details, "IMEI %06d", o.info.imei);
    }else if(o.type == DeviceType::LAPTOP){
        sprintf(details, "SN %s", o.info.serial);//знову спрінтф щоб записати як текст
    }else{
        sprintf(details, "%d inch", o.info.inches);
    }
    MonToText(o.price, price);

    os << "| " << right << setw(3) << o.id
       << " | " << left << setw(15) << o.client.cName
       << " | " << setw(10) << o.client.phone
       << " | " << date
       << " | " << setw(6) << switchType(o.type)
       << " | " << setw(14) << details
       << " | " << right << setw(2) << o.prior
       << " | " << left << setw(7) << switchStatus(o.status)
       << " | " << right << setw(9) << price
       << " |";
    return os;
}
//робота з двозвязним списком
void listPushTail(OrderList &list, const Order &order){
    OrderNode *node = new OrderNode;
    node->data = order;
    node->prev = list.tail;
    node->next = nullptr;
    if(list.tail != nullptr){
        list.tail->next = node;
    }else{
        list.head = node;
    }
    list.tail = node;
    list.size++;
}
OrderNode* findwId(const OrderList &list, int id){
    for(OrderNode* p = list.head; p!= nullptr; p = p->next){
        if(p->data.id == id)return p;
    }
    return nullptr;
}
void listNodeRm(OrderList &list, OrderNode *node){
    if(node->prev != nullptr){
        node->prev->next = node->next;
    }else list.head = node->next;
    if(node->next != nullptr){//перевіряємо позиції prev i net залежно від результату видаляємо певним способом
        node->next->prev = node->prev;
    }else list.tail = node->prev;
    list.size--;
}
void listReverse(OrderList &list){
    OrderNode *p = list.head;
    while(p != nullptr){
        OrderNode *next = p->next;
        p->next = p->prev;
        p->prev = next;
        p = next;
    }//спочатку міняємо напрямок всіх вказівників, потім місцями голову і хвіст
    OrderNode* temp = list.head;
    list.head = list.tail;
    list.tail = temp;
}
void listEmpty(OrderList &list){
    OrderNode *p = list.head;
    while(p != nullptr){
        OrderNode *next = p->next;
        delete p;//очищає дані в купі вкізівником на них
        p = next;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}
//робота з чергою
void QPush(QPrior &q, Order *order){
    QNode *node = new QNode{order, nullptr};
    if(q.head == nullptr ||q.head->order->prior < order->prior){
        node->next = q.head;
        q.head = node;
    }else {
        QNode* p = q.head;
        while(p->next != nullptr && p->next->order->prior >= order->prior)p = p->next;
        node->next = p->next;//шукаєм той що підходить по умовах і вставляєм
        p->next = node;
    }
    q.size++;
}
Order* QPop(QPrior &q){
    if(q.head == nullptr) return nullptr;
    QNode* node = q.head;
    Order* order = node->order;
    q.head = node->next;
    delete node;
    q.size--;
    return order;//вертаємо вказівник на видалену з черги ноду
}
void QRm(QPrior &q, const Order* order){
    QNode* prev = nullptr;
    for(QNode* p = q.head; p != nullptr; prev = p, p = p->next){
        if(p->order == order){
            (prev != nullptr) ? (prev->next = p->next) : (q.head = p->next);
            delete p;
            q.size--;
            return;
        }
    }
}
void QEmpty(QPrior &q){
    while(q.head != nullptr)QPop(q);
}
//для роботи зі стеком історії дєйствій
void actionPush(Action* &top, ActionType type, const Order &order){
    Action* newTop = new Action;
    newTop->type = type;
    newTop->order = order;//створюєм нову дію яка отримує значення потім стає новою вершиною стеку
    newTop->next = top;
    top = newTop;
}
void actionEmpty(Action* &top){
    while(top != nullptr){//повне очищення стеку
        Action* next = top->next;
        delete top;
        top = next;
    }
}
//для кільцевого списку працівників
void addMaster(Master* &first, Master* &last, const char *name){
    Master* m = new Master;
    strcpy(m->name, name);
    m->done = 0;
    m->made = {0, 0};
    m->next = nullptr;
    (first == nullptr) ? (first = m) : (last->next = m);
    last = m;
}
Master* findMaster(Master* loop, const char *name){
    if(loop == nullptr)return nullptr;
    Master* p = loop;
    do{//треба через do while бо треба зробити хоч один крок щоб p зрушилося з *loop
        if(strcmp(p->name, name) == 0)return p;
        p = p->next;
    }while(p != loop);
    return nullptr;
}
void mastersEmpty(Master* &loop){
    if(loop == nullptr)return;
    Master* p = loop->next;
    while(p != loop){//а тут вже без різниці з якого починати дії
        Master* next = p->next;
        delete p;
        p = next;
    }
    delete loop;
    loop = nullptr;
}
//функції для оберненого польського запису LIFO
void polPush(PolishNode* &top, int kop){
    PolishNode* newTop = new PolishNode;
    newTop->num = kop;
    newTop->next = top;
    top = newTop;
}//кожен новий елемент стає вершиною
int polPop(PolishNode* &top){
    PolishNode* node = top;
    int kop = node->num;
    top = node->next;
    delete node;
    return kop;
}
void polEmpty(PolishNode* &top){
    while(top != nullptr)polPop(top);
}
bool convertToKop(const char *buf, int &kop){
    int whole = 0, drobove = 0, wholeCount = 0, droboveCount = 0;
    const char *p = buf;
    while(isdigit((unsigned char)*p)){
        whole = whole * 10 + (*p - '0');
        wholeCount++;
        p++;
    }
    if(wholeCount == 0 || wholeCount > 6)return false;
    if(*p == '.'){
        p++;
        while(isdigit((unsigned char)*p)){
        drobove = drobove * 10 + (*p - '0');
        droboveCount++;
        p++;
    }//== 0 для випадків якщо просто крапка без нічого після неї
    if(droboveCount == 0 || droboveCount > 2)return false;
    if(droboveCount == 1)drobove *= 10;
    }
    if(*p != '\0')return false;
    kop = whole * 100 + drobove;
    return true;
}
bool evalArifmetic(const char *expression, Money &res){
    char cpy[256];
    strcpy(cpy, expression);
    PolishNode* stack = nullptr;
    int count = 0;
    bool haveTok = false;
    for(char *tok = strtok(cpy, " "); tok != nullptr; tok = strtok(nullptr, " ")){
        haveTok = true;
        bool isAction = (strcmp(tok, "+") == 0 || strcmp(tok, "-") == 0 || strcmp(tok, "*") == 0);
        if(!isAction){
            int kop = 0;
            if(!convertToKop(tok, kop)){
                printf("Помилка у виразі: «%s» не є числом або операцією.\n", tok);
                polEmpty(stack);
                return false;
            }
            if(kop > 10000000){
                printf("Помилка у виразі: сума перевищує 100000.00 грн.\n");
                polEmpty(stack);
                return false;
            }
            polPush(stack, kop);
            count++;
            continue;
        }
        if(count < 2){
            printf("Помилка у виразі: для операції «%s» бракує чисел.\n", tok);
            polEmpty(stack);
            return false;
        }
        int b = polPop(stack);
        int a = polPop(stack);
        count -= 2;
        int result = 0;
        if(tok[0] == '+'){
            result = a+b;
        }else if(tok[0] == '-'){
            result = a-b;
            if(result < 0){
                printf("Помилка у виразі: проміжний результат від'ємний.\n");
                polEmpty(stack);
                return false;
            }
        }else{
            if(b % 100 != 0 || b / 100 < 1 || b / 100 > 100){
                printf("Помилка у виразі: множник має бути цілим числом від 1 до 100.\n");
                polEmpty(stack);
                return false;
            }
            result = a * (b / 100);//бо ми все рахуєм у копійках
        }
        if(result > 10000000){
                printf("Помилка у виразі: сума перевищує 100000.00 грн.\n");
                polEmpty(stack);
                return false;
        }
        polPush(stack, result);
        count++;
    }
    if(!haveTok){
        printf("Помилка у виразі: вираз порожній.\n");
        return false;
    }
    if(count != 1){
        printf("Помилка у виразі: у стеку залишилось чисел: %d, а має бути одне.\n", count);
        polEmpty(stack);
        return false;
    }
    int total = polPop(stack);
    if(total == 0){
        printf("Помилка у виразі: вартість має бути більшою за 0.00 грн.\n");
        return false;
    }
    res = inMon(total);
    return true;
}
//функції для валідації вводу
int getTheLine(char* buf, int size){//1 - успіх, 0 - ctrl+Z, -1 - задовгий
    cin.getline(buf, size);
    if(cin.fail()){
        if(cin.eof()){
            buf[0] = '\0';
            return 0;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        buf[0] = '\0';
        return -1;
    }
    return 1;
}
bool convertToNum(const char *s, int &value){
    if(*s == '\0')return false;
    int result = 0;
    for(const char *p = s; *p != '\0'; p++){
        if(!isdigit((unsigned char)*p) || result > 100000)return false;
        result = result * 10 + (*p - '0');
    }
    value = result;
    return true;
}
bool isLatin(const char *s, int maxLen){
    int len = strlen(s);
    if(len < 1 || len > maxLen)return false;
    for(const char *p = s; *p != '\0'; p++){
        if(!((*p >= 'A' && *p <= 'Z')||(*p >= 'a' && *p <= 'z')))return false;
    }
    return true;
}
bool isPhoneNum(const char *s){
    if(strlen(s) != 10 || s[0] != '0')return false;
    for(const char *p = s; *p != '\0'; p++){
        if(!isdigit((unsigned char)*p)) return false;
    }
    return true;
}
bool isDate(const char *s, Date &date, bool &formatTrue){
    formatTrue = false;
    if(strlen(s) != 10 || s[2] != '.' || s[5] != '.')return false;
    for(int i = 0; i<10; i++){
        if(i == 2 || i == 5)continue;
        if(!isdigit((unsigned char)s[i]))return false;
    }
    formatTrue = true;
    date.day = (s[0] - '0') * 10 + (s[1] - '0');
    date.month = (s[3] - '0') * 10 + (s[4] - '0');
    date.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
    if(date.month < 1 || date.month > 12 || date.year < 2000 || date.year > 2099)return false;
    int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool vysokosniy = (date.year % 4 == 0);
    if(vysokosniy) daysInMonth[1] = 29;
    return (date.day >= 1 && date.day <= daysInMonth[date.month - 1]);
}
bool readMasters(Master* &loop){
    char line[256];
    int n;
    cout << "Кількість майстрів (від 1 до 5): ";
    if(getTheLine(line, sizeof(line)) != 1 || !convertToNum(line, n) || n < 1 ||n > 5){
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5.\n";
        return false;
    }
    cout << "Імена майстрів через пробіл: ";
    int res = getTheLine(line, sizeof(line));
    char names[5][24];
    int count = 0;
    bool cont = (res == 1);
    for( char* tok = strtok(line, " "); cont && tok != nullptr; tok = strtok(nullptr, " ")){
        if(count == n || !isLatin(tok, 23)){
            cont = false;
        }else strcpy(names[count++], tok);
    }
        if(!cont || count != n){
            printf("Помилка: кількість імен має дорівнювати %d, кожне ім'я з латинських літер, до 23 символів.\n", n);
            return false;
        }
        for(int i = 0; i<n; i++){
        for(int j = i+1; j<n; j++){
            if(strcmp(names[i], names[j]) == 0){
                cout << "Помилка: імена майстрів не повинні повторюватися.\n";
                return false;
            }
        }
    }
    Master* first = nullptr;
    Master* last = nullptr;
    for(int i = 0; i<n; i++){
        addMaster(first, last, names[i]);
    }
    last->next = first;
    loop = first;
    return true;
}
int readId(int &id){
        char txt[64];
        cout << "Номер замовлення: ";
        int res = getTheLine(txt, sizeof(txt));
        if(res == 0)return 0;
        if(res == -1 || !convertToNum(txt, id)){
            cout << "Помилка: номер замовлення має бути цілим числом.\n";
            return -1;
        }
        return 1;
}
//і нарешті функції свіча в мейні(+допоміжні для них)
Money revenue(const OrderNode* p){
    if(p == nullptr) return {0, 0};
    Money rest = revenue(p->next);//вик вказівника для інших
    return (p->data.status == Status::DONE) ? (p->data.price + rest) :(rest);
}
void sortOrders(Order** arr, int n){
    for(int i = 0; i < n-1; i++){
        for (int j = i+1; j < n; j++){
            bool swapNeeded = (arr[i]->price < arr[j]->price) ||
                (!(arr[j]->price < arr[i]->price) && arr[j]->id < arr[i]->id);
            if(swapNeeded){
                Order* temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}
void rmOrder(OrderList &list, QPrior &q, OrderNode* node){
    QRm(q, &node->data);
    listNodeRm(list, node);
    delete node;
}
//пункт 1
void addOrder(OrderList &list, QPrior &q, Action* &actions, int &nextId){
    Order order = {};
    char txt[256];
    int value;
    cout << "Ім'я клієнта: ";
    if(getTheLine(txt, sizeof(txt)) == 0)return;
    if(!isLatin(txt, 15)){
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return;
    }
    strcpy(order.client.cName, txt);
    cout << "Телефон (10 цифр): ";
    if(getTheLine(txt, sizeof(txt)) == 0)return;
    if(!isPhoneNum(txt)){
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return;
    }
    strcpy(order.client.phone, txt);
    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if(getTheLine(txt, sizeof(txt)) == 0)return;
    bool formatTrue;
    if(!isDate(txt, order.date, formatTrue)){
       printf(formatTrue ? "Помилка: некоректна дата.\n" : "Помилка: дата має бути у форматі ДД.ММ.РРРР.\n");
        return; 
    }
    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    if(getTheLine(txt, sizeof(txt)) == 0)return;
    if(!convertToNum(txt, value) || value < 1 || value > 3){
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";
        return;
    }
    order.type = static_cast<DeviceType>(value);
    if(order.type == DeviceType::PHONE){
        cout << "Останні 6 цифр IMEI:";
        if(getTheLine(txt, sizeof(txt)) == 0)return;
        if(strlen(txt) != 6 || !convertToNum(txt, value)){
            cout << "Помилка: потрібно рівно 6 цифр.\n";
            return;
        }
        order.info.imei = value;
    }else if(order.type == DeviceType::LAPTOP){
        cout << "Серійний номер: ";
        if(getTheLine(txt, sizeof(txt)) == 0)return;
        int len = strlen(txt);
        bool b = (len >= 1 && len <= 11);
        for(int i = 0; b && i<len; i++){
            if(!isdigit((unsigned char)txt[i]) && !(txt[i] >= 'A' && txt[i] <= 'Z'))b = false;
        }
        if(!b){
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр.\n";
            return;
        }
        strcpy(order.info.serial, txt);
    }else{
        cout << "Діагональ(дюймів): ";
        if(getTheLine(txt, sizeof(txt)) == 0)return;
        if(!convertToNum(txt, value) || value < 19 || value > 100){
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100 дюймів.\n";
            return;
        }
        order.info.inches = value;
    }
    cout << "Опис несправності: ";
    if(getTheLine(txt, sizeof(txt)) == 0)return;
    int len = strlen(txt);
    if(len < 1 || len > 80){
        cout << "Помилка: опис має містити від 1 до 80 байтів (до 80 латинських або 40 кириличних літер).\n";
        return;
    }
    strcpy(order.problem, txt);
    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if(getTheLine(txt, sizeof(txt)) == 0)return;
    if(!convertToNum(txt, value) || value < 1 || value > 3){
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return;
    }
    order.prior = value;
    cout << "Вартість (обернений польський запис): ";
    int r = getTheLine(txt, sizeof(txt));
    if(r == 0)return;
    if(r == -1){
        cout << "Помилка у виразі: вираз задовгий.\n";
        return;
    }
    if(!evalArifmetic(txt, order.price))return;

    order.id = nextId++;
    order.status = Status::WAITING;
    order.master[0] = '\0'; 
    listPushTail(list, order);
    QPush(q, &list.tail->data);
    actionPush(actions, ActionType::ADD, order);
    cout << "Замовлення №" << order.id << " додано: вартість " << order.price
              << " грн, у черзі на ремонт: " << q.size << ".\n";
}
//Пункт 2
void showJournal(const OrderList &list, const QPrior &q){
    if(list.head == nullptr){
        cout << "Журнал порожній.\n";
        return;
    }
    const char *borderRow = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    printf("%s\n", borderRow);
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n";
    printf("%s\n", borderRow);
    for(OrderNode* p = list.head; p != nullptr; p = p->next){
        cout << p->data << "\n";//вивід форматований перевантаженням оператора <<
    }
    printf("%s\n", borderRow);
    printf("Усього замовлень: %d, у черзі на ремонт: %d\n", list.size, q.size);
}
//Пункт 3
void giveOrder(QPrior &q, Master* &current){
    Order* order = QPop(q);
    if(order == nullptr){
        cout << "Черга на ремонт порожня.\n";
        return;
    }
    order->status = Status::REPAIR;
    strcpy(order->master, current->name);
    printf("Замовлення №%d (пріоритет %d) передано майстру %s.\n", order->id, order->prior, current->name);
    printf("Несправність: %s\n", order->problem);
    printf("У черзі залишилося: %d\n", q.size);
    current = current->next;
}
//Пункт 4
void completeRepair(OrderList &list, Master* loop){
    int id;
    if(readId(id) != 1)return;
    OrderNode* node = findwId(list, id);
    if(node == nullptr){
        printf("Замовлення №%d не знайдено.\n", id);
        return;
    }
    Order &order = node->data;
    if(order.status == Status::WAITING){
        printf("Замовлення №%d ще не передано майстру.\n", id);
        return;
    }
    if(order.status == Status::DONE){
        printf("Замовлення №%d уже завершено.\n", id);
        return;
    }
    Master* master = findMaster(loop, order.master);
    order.status = Status::DONE;
    master->done++;
    master->made = master->made + order.price;
    cout << "Ремонт замовлення №" << id << " завершено. Майстер " << master->name
              << ": виконано " << master->done << ", виручка " << master->made << " грн.\n";
}
//пункт 5
void deleteOrder(OrderList &list, QPrior &q, Action* &actions){
    int id;
    if(readId(id) != 1)return;
    OrderNode* node = findwId(list, id);
    if(node == nullptr){
        printf("Замовлення №%d не знайдено.\n", id);
        return;
    }
    if(node->data.status != Status::WAITING){
    printf("Видалити можна лише замовлення, яке очікує в черзі.\n");
    return;
    }
    actionPush(actions, ActionType::REMOVE, node->data);
    rmOrder(list, q, node);
    printf("Замовлення №%d видалено. У журналі: %d, у черзі: %d.\n", id, list.size, q.size);
}
//Пункт 6
void undoAction(OrderList &list, QPrior &q, Action* &actions){
    if(actions == nullptr){
        cout << "Нема дії що можна скасувати.\n";
        return;
    }
    Action* a = actions;
    actions = a->next;
    int id = a->order.id;
    if(a->type == ActionType::ADD){
        OrderNode* node = findwId(list, id);
        if(node == nullptr){
            printf("Замовлення №%d уже немає в журналі.\n", id);
        }else if(node->data.status != Status::WAITING){
            printf("Додавання замовлення №%d скасувати неможливо: його вже передано майстру.\n", id);
        }else{
            rmOrder(list, q, node);
            printf("Скасовано додавання замовлення №%d: його вилучено з журналу і черги.\n", id);
        }
    }else{//перевірка на взагалі наявність дій є, тому якщо остання дія не додавання - то вона є видаленням
        listPushTail(list, a->order);
        QPush(q, &list.tail->data);
        printf("Скасовано видалення замовлення №%d: його повернуто в кінець журналу і в чергу.\n", id);
    }
    delete a;
}
void Report(const OrderList &list, Master* curr){
    if(list.head == nullptr){
        cout << "Журнал порожній\n";
    }else{
        Order** arr = new Order*[list.size];
        int i = 0;
        for(OrderNode* p = list.head; p != nullptr; p = p->next){
            arr[i++] = &p->data;
        }
        sortOrders(arr, list.size);
        cout << "Замовлення за прибутком:\n";
        for(int i = 0; i<list.size; i++){
            char price[16];
            MonToText(arr[i]->price, price);
            printf("№%-4d%10s грн  %s\n", arr[i]->id, price, switchStatus(arr[i]->status));
        }
        Money diff = arr[0]->price - arr[list.size-1]->price;
        delete[] arr;
        cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн.\n";
        cout << "Виручка за зробленими ремонтами " << revenue(list.head) << " грн\n";
    }
    cout << "Майстри починаючи з наступного в черзі:\n";
    Master* m = curr;
    do{
        printf("  %-12s виконано: %d, виручка: ", m->name, m->done);
        cout << m->made << " грн\n";
        m = m->next;
    }while(m != curr);
}
//Пункт 8
void reverseJournal(OrderList &list){
    if(list.head == nullptr){
        cout << "Журнал порожній\n";
        return;
    }
    listReverse(list);
    printf("Журнал розвернуто: тепер першим йде замовлення №%d, останнім № %d\n", list.head->data.id, list.tail->data.id);
}
int main(){
    Master* curr = nullptr;
    if(!readMasters(curr))return 1;

    OrderList list = {nullptr, nullptr, 0};
    QPrior q = {nullptr, 0};
    Action* actions = nullptr;
    int nextId = 101, choice = -1;
    char txt[64];
    do{
        cout << "\n1. Додати замовлення\n" 
        << "2.Журнал замовлень\n"
        << "3.Видати замовлення майстру\n"
        << "4.Завершити ремонт\n"
        << "5.Видалити замовлення\n"
        << "6.Скасувати останню дію\n"
        << "7.Звіт\n"
        << "8.Розвернути журнал\n"
        << "0.Вийти\n";
        while(true){
            cout << "Вибір за вами: ";
            int t = getTheLine(txt, sizeof(txt));
            if(t == 0){
                choice = 0;
                break;
            }
            if(t == -1 || !convertToNum(txt, choice)){
                cout << "Помилка: введіть пункт меню\n";
            }else if(choice > 8){
                cout << "Помилка: такого пункту в меню нема\n";
            }else break;
        }
        cout << "\n";
        switch(choice){
            case 1: addOrder(list, q, actions, nextId);
            break;
            case 2: showJournal(list, q);
            break;
            case 3: giveOrder(q, curr);
            break;
            case 4: completeRepair(list, curr);
            break;
            case 5: deleteOrder(list, q, actions);
            break;
            case 6: undoAction(list, q, actions);
            break;
            case 7: Report(list, curr);
            break;
            case 8: reverseJournal(list);
            break;
            case 0: break;
        }
    }while(choice != 0);
    QEmpty(q);
    listEmpty(list);
    actionEmpty(actions);
    mastersEmpty(curr);    
    return 0;
}