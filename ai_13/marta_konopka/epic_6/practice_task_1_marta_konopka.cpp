/* Сервісний центр: черга ремонтів
   Конопка Марта ШІ-13
*/

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

// Категорії прристроїв, етапи виконання ремонту та типи дій для скасування
enum class DeviceType{ PHONE = 1, LAPTOP, TV};
enum class Status{ WAITING, REPAIR, DONE};
enum class ActionType{ ADD, DELETE};

// Зберіганя грошових сум у цілих одиницях
struct Money{ 
    int hrn;
    int kop;
};

// Арифметичні операції та порівняння для грошових сум
Money operator+(const Money &a, const Money &b){
    Money result;

    int total = (a.hrn * 100 + a.kop) + (b.hrn * 100 + b.kop);

    result.hrn = total / 100;
    result.kop = total % 100;

    return result;
}

Money operator-(const Money &a, const Money &b){
    Money result;

    int total = (a.hrn * 100 + a.kop) - (b.hrn * 100 + b.kop);

    result.hrn = total / 100;
    result.kop = total % 100;

    return result;
}

Money operator*(const Money &a, int n){
    Money result;

    int total = (a.hrn * 100 + a.kop) * n;

    result.hrn = total / 100;
    result.kop = total % 100;

    return result;
}

bool operator<(const Money &a, const Money &b){
    
    int first = a.hrn * 100 + a.kop;
    int second = b.hrn * 100 + b.kop;

    return first < second;
}
// Форматоване виведення вартості з двома знаками після крапки
ostream& operator<<(ostream &os, const Money &m){
    os << fixed << setprecision(2) << m.hrn + m.kop / 100.0 << "грн" ;
    return os;
}

struct Date{
    int day;
    int month;
    int year;
};

struct Client{
    char name[16];
    char phone[11];
};
// Об'єднання: пристрій одночасно має лише один тип ідентифікатора
union DeviceInfo{
    int imei;
    char serial[12];
    int inches;
};
// Повна картка замовлення на ремонт
struct Order{
    int id;
    Client client;
    Date date;
    DeviceType device;
    DeviceInfo info;
    char problem[81];
    int priority;
    Money price;
    Status status;
    char master[24];
};
// Двозв'язний список для основного журналу замовлень
struct OrderNode{
    Order data;
    OrderNode *prev;
    OrderNode *next;
};

struct OrderList{
    OrderNode *head;
    OrderNode *tail;
    int size;
};
// Пріоритетна черга посилається на існуючі замовлення в журналі
struct QNode{
    Order *order;
    QNode *next;
};

struct PriorityQueue{
    QNode *head;
    int size;
};
// Кільцевий двозв'язний список майстрів для розподілу замовлень
struct Master{
    char name[24];
    int completed;
    Money revenue;
    Master *next;
};
// Стек історії операцій для скасування останнього додавання або видалення замовлення
struct Action{
    ActionType type;
    Order order;
    Action *next;
};

struct ActionStack{
    Action *top;
};
// Допоміжний стек для обчислення вартості ремонту за обрненим польським записом
struct MoneyNode{
    Money value;
    MoneyNode *next;
};
// Перевірка, що ім'я складається лише з латинських літер
bool isValidWord(const char text[]){
    int len = strlen(text);

    if(len == 0){
        return false;
    }
    for (int i = 0; i < len; i++){
        if(!((text[i] >= 'A' && text[i] <= 'Z') || (text[i] >= 'a' && text[i] <= 'z'))){
            return false;
        } 
    }
    return true;
}
// Перевірка для безпечного зчитування рядка
bool readLine(char text[], int size){
    char t[512];

    if(!cin.getline(t, 512)){
        if(cin.fail() && !cin.eof()){
            cin.clear();
            cin.ignore(10000, '\n');
        }
        return false;
    }

    if(strlen(t) >= size){
        cout << "Помилка: рядок задовгий" << endl;
        return false; 
    }

    strcpy(text, t);
    return true;
}
// Валідація цілого невід'ємного числа 
bool parseInt(const char text[], int &number){
    if(text[0] == '\0'){
        return false;
    }

    int value = 0;

    for(int i = 0; text[i] != '\0'; i++){
        if(!isdigit(text[i])){
            return false;
        }

        value = value * 10 + (text[i] - '0');

        if(value > 100000000){
            return false;
        }
    }
    number = value;
    return true;
}
// Зчитування цілого числа як рядка,щоб уникнути поломки потоку cin при введенні літер замість цифер
bool readInt(int &number){
    char text[100];

    if(!readLine(text, 100)){
        return false;
    }
    return parseInt(text, number);
}
//Перевірка мобільного номера, має бути рівно 10 цифер
bool isvalidPhone(const char phone[]){
    if(strlen(phone) != 10 || phone[0] != '0'){
        return false;
    }

    for(int i = 0; i < 10; i++){
        if(!isdigit(phone[i])){
            return false;
        }
    }
    return true;
}
//Валідація календарної дати 
bool isvalidDate(const char text[], Date &date){
    if(strlen(text) != 10){
        return false;
    }

    if(text[2] != '.' || text[5] != '.'){
        return false;
    }

     for(int i = 0; i < 10; i++){
        if(i != 2 && i != 5 && !isdigit(text[i])){
            return false;
        }
    }
    date.day = (text[0] - '0') * 10 + text[1] - '0';
    date.month = (text[3] - '0') * 10 + text[4] - '0';
    date.year = (text[6] - '0') * 1000 + (text[7] - '0') * 100 + (text[8] - '0') * 10 + (text[9] - '0');

    if(date.year < 2000 || date.year > 2099){
        return false;
    }
    if(date.month < 1 || date.month > 12){
        return false;
    }

    int daysInMonth[12] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };

    if(date.year % 4 == 0){
        daysInMonth[1] = 29;
    }

    if((date.day < 1 || date.day > daysInMonth[date.month - 1])){
        return false;
    }
    return true;
}

int toKop(const Money &m){
    return m.hrn * 100 + m.kop;
}

Money fromKop(int total){
    Money result;

    result.hrn = total / 100;
    result.kop = total % 100;

    return result;
}
// Операції стеку(push, pop, очищення) для обчислення арифметичних виразів
void pushMoney(MoneyNode *&top, Money value){
    MoneyNode *node = new MoneyNode;

    node->value = value;
    node->next = top;

    top = node;
}
 bool popMoney(MoneyNode *&top, Money &value){
    if(top == nullptr){
        return false;
    }

    MoneyNode *t = top;
    value = t->value;
    top = top->next;

    delete t;
    return true;
 }

 void clearMoneyStack(MoneyNode *&top){
    while(top != nullptr){
        MoneyNode *t = top;
        top = top->next;
        delete t;
    }
}
// Перевірка грошового числа
bool parseMoney(const char token[], Money &result){
    if(token[0] == '\0'){
        return false;
    }
    int i = 0;
    int whole = 0;
    int decimal = 0;
    int decimalCount = 0;
    int wholeCount = 0;

    while(token[i] != '\0' && token[i] != '.'){
        if(!isdigit(token[i])){
            return false;
        }
        whole = whole * 10 + (token[i] - '0');
        wholeCount++;
        i++;
    }
    if(wholeCount == 0 || wholeCount > 6){
        return false;
    }
    if(token[i] == '.'){
        i++;

        while(token[i] != '\0'){
            if(!isdigit(token[i])){
                return false;
            }

            decimal = decimal * 10 + (token[i] - '0');
            decimalCount++;
            i++;
        }
        if(decimalCount == 0 || decimalCount > 2){
            return false;
        }
    }
    if(decimalCount == 1){
        decimal *= 10;
    }

    if(whole > 100000 || (whole == 100000 && decimal > 0)){
        return false;
    }

    result.hrn = whole;
    result.kop = decimal;

    return true;
}
// Обчислення вартості ремонту за оберненим польським записом
bool evalRPN(const char expr[], Money &result){
    char copy[512];

    if(strlen(expr) == 0 || strlen(expr) >= 512){
        cout << "Помилка: порожній або задовгий рядок." << endl;
        return false;
    }

    strcpy(copy, expr);
    MoneyNode *top = nullptr;

    char *token = strtok(copy, " \t");
    if(token == nullptr){
        cout << "Помилка: порожній вираз";
        return false;
    }
    while(token != nullptr){
        if(strcmp(token, "+") == 0 || strcmp(token, "-") == 0 || strcmp(token, "*") == 0){
            Money a, b;

            if(!popMoney(top,b) || !popMoney(top, a)){
                cout << " Помилка: для операції бракує чисел" << endl;
                clearMoneyStack(top);
                return false;
            }

            int first = toKop(a);
            int second = toKop(b);
            int answer = 0;

            if(strcmp(token, "+") == 0){
                answer = first + second;
            }
            if(strcmp(token, "-") == 0){
                answer = first - second;
            }
             if(strcmp(token, "*") == 0){
                if(b.kop != 0 || b.hrn < 1 || b.hrn > 100){
                    cout << "Помилка: множник має бути цілим числом від 1 до 100" << endl;
                    clearMoneyStack(top);
                    return false;
                }
                answer = first * b.hrn;
            }
            if(answer < 0){
                cout << "Помилка: проміжний результат від'ємний" << endl;
                clearMoneyStack(top);
                return false;
            }
            if(answer > 10000000){
                cout << "Помилка: сума перевищує 10000000 грн" << endl;
                clearMoneyStack(top);
                return false;
            }
            pushMoney(top, fromKop(answer));
        }
        else{
            Money value;
            if(!parseMoney(token, value)){
                cout << "Помилка: неправильне число або токен \" " << token << "\"." << endl; 
                clearMoneyStack(top);
                return false;
            }
            pushMoney(top,value);
        }
        token = strtok(nullptr, " \t");
    }
    if(top == nullptr){
        cout << "Помилка: вираз порожній" << endl;
        return false;
    }

    if (top->next != nullptr){
        cout << " Помилка: у виразі залишилися зайві числа" << endl;
         clearMoneyStack(top);
         return false;
    }
    popMoney(top, result);

    if(result.hrn == 0 && result.kop == 0){
        cout << "Помилка: вартість не може дорівнювати нулю" << endl;
        return false;
    }
    return true;
}
// Додавання нового замовленя в кінець журналу зі збереженням порядку надходження
void appendOrder(OrderList &list, const Order &order){
    OrderNode *node = new OrderNode;

    node->data = order;
    node->next = nullptr;
    node->prev = list.tail;

    if(list.head == nullptr){
        list.head = node;
        list.tail = node;
    }
    else{
        list.tail->next = node;
        list.tail = node;
    }
    list.size++;
}
// Пошук замовлення в журналі за унікальним номером
OrderNode* findById(const OrderList &list, int id){
    OrderNode *current = list.head;

    while(current != nullptr){
        if(current->data.id == id){
            return current;
        }
        current = current->next;
    }
    return nullptr;
}
// Видалення вузла з двозв'язного списку
bool removeOrder(OrderList &list, int id){
    OrderNode *current = findById(list, id);

    if(current == nullptr){
        return false;
    }

    if(current->prev != nullptr){
        current->prev->next = current->next;
    }
    else{
        list.head = current->next;
    }

    if(current->next != nullptr){
        current->next->prev = current->prev;
    }
     else{
        list.tail = current->prev;
    }

    delete current;
    list.size--; 
    return true;
}

bool isInQueue(PriorityQueue &queue, Order *order){
    QNode *current = queue.head;

    while(current != nullptr){
        if(current->order == order){
            return true;
        }
        current = current->next;
    }

    return false;
}
// Додавання замовлення в чергу за спаданням пріоритету 
void pushQueue(PriorityQueue &queue, Order *order){
    if(order == nullptr || isInQueue(queue, order)){
        return;
    }
    QNode *node = new QNode;

    node->order = order;
    node->next = nullptr;

    if(queue.head == nullptr || order->priority > queue.head->order->priority){

        node->next = queue.head;
        queue.head = node;
    }
    else{
        QNode *current = queue.head;

        while(current->next != nullptr && current->next->order->priority >= order->priority){
            current = current->next;
        }

        node->next = current->next;
        current->next = node;
    }
    queue.size++;
}
// Вилучення найпріоритетнішого замовлення для передачі в роботу майстру
Order* popQueue(PriorityQueue &queue){
    if(queue.head == nullptr){
        return nullptr;
    }

    QNode *t = queue.head;
    Order *order = t->order;

    queue.head = queue.head->next;

    delete t;
    queue.size--;

    return order;
}
// Видалення конкретного замовлення з черги
void removeFromQueue(PriorityQueue &queue, Order *order){
    QNode *current = queue.head;
    QNode *previous = nullptr;

    while(current != nullptr){
        if(current->order == order){
            if(previous == nullptr){
                queue.head = current->next;
            }
            else{
                previous->next = current->next;
            }
            delete current;
            queue.size--;
            return;
        }
        previous = current;
        current = current->next;
    }
}

void clearQueue(PriorityQueue &queue){
    while(queue.head != nullptr){
        QNode *t = queue.head;
        queue.head = queue.head->next;
        delete t;
    }

    queue.size = 0;
}
// Збереження виконаної операції у стек для можливості її подальшого скасування
void pushAction(ActionStack &stack, ActionType type, const Order &order){

    Action *node = new Action;

    node->type = type;
    node->order = order;
    node->next = stack.top;

    stack.top = node;
}

Action* popAction(ActionStack &stack){
    if(stack.top == nullptr){
        return nullptr;
    }

    Action *t = stack.top;
    stack.top = stack.top->next;

    return t;
}

void clearActions(ActionStack &stack){
    while(stack.top != nullptr){
        Action *t = stack.top;
        stack.top = stack.top->next;
        delete t;
    }
}
// Додавання майстра в кільцевий список 
void appendMaster(Master *&head, const char name[]){
    Master *node = new Master;

    strcpy(node->name, name);
    node->completed = 0;
    node->revenue.hrn = 0;
    node->revenue.kop = 0;

    if(head == nullptr){
        head = node;
        node->next = node;
    }
    else{
        Master *last = head;

        while(last->next != head){
            last = last->next;
        }

        last->next = node;
        node->next = head;
    }
}
// Пошук майстра в кільцевому списку
Master* findMaster(Master *head, const char name[]){
    if(head == nullptr){
        return nullptr;
    }

    Master *current = head;

    do{
        if(strcmp(current->name, name) == 0){
            return current;
        }
         current = current->next;
    }
    while(current != head);

    return nullptr;
}
// Форматоване виведення одного замовлення у вигляді рядка таблиці
ostream& operator<<(ostream &os, const Order &order){
    char type[10];
    char details[30];
    char status[10];
    char price[20];

    if(order.device == DeviceType::PHONE){
        strcpy(type, "PHONE");
        snprintf(details, sizeof(details), "IMEI %06d", order.info.imei);
    }

    else if (order.device == DeviceType::LAPTOP){
        strcpy(type, "LAPTOP");
        snprintf(details, sizeof(details), "SN %s", order.info.serial);
    }

    else{
        strcpy(type, "TV");
        snprintf(details, sizeof(details), "%d inch", order.info.inches);
    }

    if(order.status == Status::WAITING){
        strcpy(status, "WAITING");
    }
    else if (order.status == Status::REPAIR){
        strcpy(status, "REPAIR");
    }
    else{
        strcpy(status, "DONE");
    }

    snprintf(price, sizeof(price), "%d.%02d", order.price.hrn, order.price.kop);

    os << "| " << setw(3) << right << order.id
       << " | " << setw(15) << left << order.client.name
       << " | " << setw(10) << left << order.client.phone
       << " | ";

    if(order.date.day < 10){
        os << "0";
    }

    os << order.date.day << ".";

    if(order.date.month < 10){
        os << "0";
    }

    os << order.date.month << "." << order.date.year;

    os << " | " << setw(6) << left << type
       << " | " << setw(17) << left << details
       << " | " << setw(1) << right << order.priority
       << " | " << setw(8) << left << status
       << " | " << setw(13) << right << price
       << " |";
       
    return os;
}
// Виведення повного журналу замовлень і загальної статистики за кількістю заявок
void showMagazine(const OrderList &list, const PriorityQueue &queue){
    if(list.head == nullptr){
        cout << "Журнал порожній" << endl;
        return;
    }

    cout << "\n";
    cout << "+-----+-----------------+------------+------------+--------+-------------------+---+----------+---------------+\n";
    cout << "|  №  | " << setw(21) << left << "Клієнт"
         << " |  " << setw(15) << left << "Телефон"
         << "  | Дата       | Тип.   | Деталі            |Пр | Статус   | Вартість      |\n" ;
    cout << "+-----+-----------------+------------+------------+--------+-------------------+---+----------+---------------+\n";

    OrderNode *current = list.head;

    while(current != nullptr){
        cout << current->data << "\n";
        current = current->next;
    }

    cout << "+-----+-----------------+------------+------------+--------+-------------------+---+----------+---------------+\n";
    cout << "Усього замовлень: " << list.size
         << ", у черзі на ремонт: " << queue.size << "\n";
}
// Оформлення нового замовлення, валідація всіх полів
void addNewOrder(OrderList &list, PriorityQueue &queue, ActionStack &actions, int &nextId){
    Order order;
    char text[512];
    cout << "Ім'я клієнта: ";

    if(!readLine(order.client.name, 16) || !isValidWord(order.client.name)){
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
        return;
    }

    cout << "Телефон(10 цифр): ";

    if(!readLine(order.client.phone, 11) || !isvalidPhone(order.client.phone)){
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
        return;
    }

    cout << "Дата прийому (ДД.ММ.РРРР): ";

    if(!readLine(text, 512) || !isvalidDate(text, order.date)){
        cout << "Помилка: некоректна дата" << endl;
        return;
    }

    int type;

    cout << "Тип пристрою(1 телефон, 2  ноутбук, 3 телевізор): ";

    if(!readInt(type) || type < 1 || type > 3){
        cout << "Помилка: тип пристрою має бути 1, 2 або 3" << endl;
        return;
    }
    order.device = (DeviceType)type;

    // Валідація специфічного ідентифікатора залежно від обраного типу пристрою
    if(order.device == DeviceType::PHONE){
        cout << "Останні 6 цифр IMEI: ";

        if(!readLine(text, 512) || strlen(text) != 6){
            cout << "Помилка: потрібно рівно 6 цифр" << endl;
            return;
        }

        for(int i = 0; i < 6; i++){
            if(!isdigit(text[i])){
                cout << "Помилка: потрібно рівно 6 цифр" << endl;
                return;
            }
        }

        order.info.imei = 0;

        for(int i = 0; i < 6; i++){
            order.info.imei = order.info.imei * 10 + (text[i] - '0');
        }
    }
    else if(order.device == DeviceType::LAPTOP){
        cout << "Серійний номер ноутбука: ";

        if(!readLine(text, 512) || strlen(text) < 1 || strlen(text) > 11){
            cout << "Помилка: серійний номер має містити від 1 до 11 символів" << endl;
            return;
        }

        for(int i = 0; text[i] != '\0'; i++){
            if(!((text[i] >= 'A' && text[i] <= 'Z') || (text[i] >= '0' && text[i] <= '9'))) {
                cout << "Помилка: дозволені лише великі латинські літери та цифри" << endl;
                return;
            }
        }
        strcpy(order.info.serial, text);
    }
    else{
        int inches;
        
        cout << "Діагональ телевізора (19-100): ";
        if(!readInt(inches) || inches < 19 || inches > 100){
            cout << "Помилка: діагональ має бути від 19 до 100" << endl;
            return;
        }

        order.info.inches = inches;
    }

    cout << "Опис несправності: ";

    if(!readLine(order.problem, 81) || strlen(order.problem) < 1){
        cout << "Помилка: опис має містити від 1 до 80 байтів" << endl;
        return;
    }
    cout << "Пріоритет(1 звичайний, 2 підвищений, 3 терміновий): ";

    if(!readInt(order.priority) || order.priority < 1 || order.priority > 3){
        cout << "Помилка: пріоритет має бути 1, 2 або 3" << endl;
        return;
    }

    cout << "Вартість(обернений польський запис): ";
    
    if(!readLine(text, 512) || !evalRPN(text, order.price)){
        return;
    }

    order.id = nextId;
    nextId++;

    order.status = Status::WAITING;
    order.master[0] = '\0';
    
    appendOrder(list,order);
    OrderNode *added = list.tail;
    pushQueue(queue, &added->data);
    pushAction(actions, ActionType::ADD, order);

    cout << "Замовлення №" << order.id << " додано: вартість " << order.price << ", у черзі на ремонт: " << queue.size << ".\n";

}
// Призначення найпріоритетнішого замовлення майстру та перехід до наступного майстра
void pickupOrder(PriorityQueue &queue, Master *&nextMaster){
    if(queue.head == nullptr){
        cout << "Черга на ремонт порожня" << endl;
        return;
    }

    Order *order = popQueue(queue);

    strcpy(order->master, nextMaster->name);
    order->status = Status::REPAIR;

    cout << "Замовлення №" << order->id << " (пріоритет " << order->priority << ") передано майстру " << nextMaster->name << ".\n";
    cout << "Несправність: " << order->problem << endl;
    cout << "У черзі залшилось: " << queue.size << endl;

    nextMaster = nextMaster->next;
}
// Завершення ремонту, перевірка чи замовлення існує і перебуває в роботі
void completeRepair(OrderList &list, Master *masters){
    int id;

    cout << "Номер замовлення: ";
    if(!readInt(id)){
        cout << "Помилка: номер замовлення має бути цілим числом" << endl;
        return;
    }
    OrderNode *node = findById(list,id);

    if(node == nullptr){
        cout << "Замовлення №" << id << " не знайдено" << endl;
        return;
    }
    
    if(node->data.status == Status::WAITING){
        cout << "Замовлення №" << id << " ще не передано майстру" << endl;
        return;
    }
    if(node->data.status == Status::DONE){
        cout << "Замовлення №" << id << " уже завершено" << endl;
        return;
    }


    node->data.status = Status::DONE;

    Master *master = findMaster(masters, node ->data.master);

    if(master != nullptr){
        master->completed++;
        master->revenue = master->revenue + node->data.price;

        cout << "Ремонт замовлення №" << id << " завершено. Майстер " << master->name << ": виконано " << master->completed << ", виручка " << master->revenue << endl;
    }
}
// Видалення замовлення: дозволено лише для заявок у черзі очікування
void deleteOrder(OrderList &list, PriorityQueue &queue, ActionStack &actions){
    int id;

    cout << "Номер замовлення: ";
    
    if(!readInt(id)){
        cout << "Помилка: номер замовлення має бути цілим числом" << endl;
        return;
    }
    OrderNode *node = findById(list, id);

    if(node == nullptr){
        cout << "Замовлення №" << id << " не знайдено" << endl;
        return;
    }
    if(node->data.status != Status::WAITING){
        cout << "Видалити можна лише замовлення, яке очікує в черзі" << endl;
        return;
    }

    Order copy = node->data;

    removeFromQueue(queue, &node->data);
    removeOrder(list, id);

    pushAction(actions, ActionType::DELETE, copy);
    cout << "Замовлення №" << id << " видалено. У журналі: " << list.size << ", у черзі: " << queue.size << endl;
}
// Скасування останьої дії, скасовує додавання або повертає видалене замовлення
void cancelAction(OrderList &list, PriorityQueue &queue, ActionStack &actions){
    Action *action = popAction(actions);

    if(action == nullptr){
        cout << "Немає дій для скасування" << endl;
        return;
    }
    if(action->type == ActionType::ADD){
        OrderNode *node = findById(list, action->order.id);

        if(node == nullptr){
            cout << "Замовлення вже відсутнє" << endl;
        }
        else if(node->data.status != Status::WAITING){
            cout << "Додавання замовлення №" << action->order.id << " скасувати неможливо: його вже передано майстру" << endl;
        }
        else{
            removeFromQueue(queue, &node->data);
            removeOrder(list, action->order.id);

            cout << "Скасовано додавання замовлення №" << action->order.id << endl;  
        }
    }
    else{
        appendOrder(list, action->order);
        OrderNode *restored = list.tail;
        pushQueue(queue, &restored->data);

        cout << "Скасовано видалення замовлення №" << action->order.id << ": його повернуто в кінець журналу і в чергу" << endl;
    }
    delete action;
}
// Рекурсивний підрахунок загальної виручки за завершеними ремонтами
Money revenue(const OrderNode *p){
    if(p == nullptr){
        Money zero;
        zero.hrn = 0;
        zero.kop = 0;

        return zero;
    }
    Money rest = revenue(p->next);
    if(p->data.status == Status::DONE){
        return p->data.price + rest;
    }
    return rest;
}
// Формування звіту: сортування вказівників на замовлення без порушення порядку в журналі
void showReport(const OrderList &list, Master *nextMaster){
    if(list.head == nullptr){
        cout << "Журнал порожній" << endl;
        return;
    }
    Order **arr = new Order*[list.size];

    OrderNode *current = list.head;

    for(int i = 0; i < list.size; i++){
        arr[i] = &current->data;
        current = current->next;
    }
 // Сортування за зростанням вартості, а при однакових сумах за зростанням номера замовлення
    for(int i = 0; i < list.size - 1; i++){
        for(int j = 0; j < list.size - i - 1; j++){
        bool needSwap = false;
        if(arr[j + 1]->price < arr[j]->price){
            needSwap = true;
        }
        else if(!(arr[j]->price < arr[j + 1]->price) && arr[j]->id > arr[j + 1]->id){
            needSwap = true;
        }
          if(needSwap){
            Order *t = arr[j];
            arr[j] = arr[j + 1];
            arr[j + 1] = t;
          }
        }
    }
    cout << "\nЗамовлення за вартістю:\n";
    for(int i = 0; i < list.size; i++){
        cout << "№" << arr[i]->id << " " << arr[i]->price << " ";

        if(arr[i]->status == Status::WAITING){
            cout << "WAITING";
        }
        else if(arr[i]->status == Status::REPAIR){
            cout << "REPAIR";
        }
        else{
            cout << "DONE";
        }
        cout << "\n";
    }
    if(list.size > 1){
        Money difference = arr[list.size - 1]->price - arr[0]->price;

        cout << "Різниця між найдорожчим і найдешевшим: " << difference << "\n";
    }
    else{
        cout << "Різниця між найдорожчим і найдешевшим: 0.00 грн\n";
    }

    delete[] arr;

    Money totalRevenue = revenue(list.head);

    cout << "Виручка за завершеними ремонтами: " << totalRevenue << endl;
    cout << "Майстри, починаючи з наступного в черзі: \n";

    Master *currentMaster = nextMaster;

    if(currentMaster != nullptr){
        do{
            cout << currentMaster->name<< " виконано: " << currentMaster->completed <<", виручка: " << currentMaster->revenue << endl;
            currentMaster = currentMaster->next;
        }
        while(currentMaster != nextMaster);
    }
}
// Зміна напрямку обходу журналу на зворотний
void reverseMagazine(OrderList &list){
    if(list.head == nullptr){
        cout << "Журнал порожній" << endl;
        return;
    }
    OrderNode *current = list.head;
    while(current != nullptr){
        OrderNode *t = current->next;
        current->next = current->prev;
        current->prev = t;
        current = t; 
    }
    OrderNode *t = list.head;
    list.head = list.tail;
    list.tail = t;
    
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head->data.id << ", останнім №" << list.tail->data.id << endl;
}
// Функції звільнення динамічної пам'яті перед завершенням програми
void clearMagazine(OrderList &list){
    while(list.head != nullptr){
        OrderNode *t = list.head;
        list.head =list.head->next;
        delete t;
    }
    list.tail = nullptr;
    list.size = 0;
}

void clearMasters(Master *&head){
    if(head == nullptr){
        return;
    }
    Master *current = head->next;
    while(current != head){
        Master *t = current;
        current = current->next;
        delete t;
    }
    delete head;
    head = nullptr;
}
// Ініціалізація бригади майстрів: перевіряє кількість, формат імен, дублікати
bool createMasters(Master *&head, Master *&nextMaster){
    int count;

    cout << "Кількість майстрів (від 1 до 5): ";
    if(!readInt(count) || count < 1 || count > 5){
        cout << "Помилка: кількість майстрів має бути від 1 до 5\n";
        return false;
    }
    char name[5][24];
    char line[512];
    cout << "Імена майстрів через пробіл: ";

    if(!readLine(line, 512)){
    cout << "Помилка введення імен.\n";
    return false;
    }
    int found = 0;
    char *token = strtok(line, " ");

    while(token != nullptr){
        if(found >= count || strlen(token) > 23 || !isValidWord(token)){
            cout << "Помилка: некоректні імена майстрів\n";
            return false;
        }
        strcpy(name[found], token);
        found++;

        token = strtok(nullptr, " ");
    }
    if(found != count){
        cout << "Помилка: кількість імен має дорівнювати " << count << endl;
        return false;
    }
    for(int i = 0; i < count; i++){
        for(int j = i + 1; j < count; j++){
            if(strcmp(name[i], name[j]) == 0){
                cout << "Помилка: імена не мають повторюватися" << endl;
                return false;
            }
        }
    }
    for(int i = 0; i < count; i++){
        appendMaster(head,name[i]);
    }
    nextMaster = head;
    return true;
}

int main(){
    OrderList list;
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
    PriorityQueue queue;
    queue.head = nullptr;
    queue.size = 0;
    ActionStack actions;
    actions.top = nullptr;
    Master *masters = nullptr;
    Master *nextMaster = nullptr;
    int nextId = 101;
    if(!createMasters(masters, nextMaster)){
        clearMasters(masters);
        return 0;
    }
    int choice;
    do{
        cout << "\n =========Меню=========\n";
        cout << "1. Додати замовлення" << endl;
        cout << "2. Журнал замовлень" << endl;
        cout << "3. Видати замовлення майстру" << endl;
        cout << "4. Завершити ремонт" << endl;
        cout << "5. Видалити замовлення" << endl;
        cout << "6. Скасувати останню дію" << endl;
        cout << "7. Звіт" << endl;
        cout << "8. Розвернути журнал" << endl;
        cout << "0. Вийти" << endl;
        cout << "Ваш вибір: ";

        if(!readInt(choice)){
            if(cin.eof()){
                break;
            }
            cout << "Помилка: введіть номер пункту меню" << endl;
            continue;
        }
        switch(choice){
            case 1: 
            addNewOrder(list, queue, actions, nextId);
            break;
            case 2:
            showMagazine(list, queue);
            break;
            case 3: 
            pickupOrder(queue, nextMaster);
            break;
            case 4: 
            completeRepair(list, masters);
            break;
            case 5: 
            deleteOrder(list, queue, actions);
            break;
            case 6:
            cancelAction(list, queue, actions);
            break;
            case 7:
            showReport(list, nextMaster);
            break;
            case 8: 
            reverseMagazine(list);
            break;
            case 0:
            cout << "Програму завершено" << endl;
            break;
            default: 
            cout << "Помилка: оберіть номер з пункту меню" << endl;
        }
    }
    
    while(choice != 0);

    // Звільнення динамічної пам'яті перед виходом з програми
    clearMagazine(list);
    clearQueue(queue);
    clearActions(actions);
    clearMasters(masters);

    return 0;
}