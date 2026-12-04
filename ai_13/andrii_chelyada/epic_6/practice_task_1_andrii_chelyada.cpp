// Practice Task Epic 6 «Сервісний центр: черга ремонтів», Челяда Андрій, ШІ-13
// Журнал (двозв'язний список), пріоритетна черга, кільце майстрів, стек дій, стек чисел для evalRPN
#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

// тип пристрою; PHONE = 1, щоб збігалось з вводом користувача (1, 2, 3)
enum class DeviceType {PHONE = 1, LAPTOP, TV};
// стан замовлення: очікує, у ремонті, завершено
enum class Status {WAITING, REPAIR, DONE};
// вид дії для стеку скасування: додавання або видалення
enum class  ActionType{ADD, REMOVE};

// гроші: гривні та копійки
struct Money{
    int hrn;
    int kop;
};

// дата прийому: день, місяць, рік
struct Date{
    int day;
    int month;
    int year;
};

// клієнт: ім'я і телефон
struct Client{
    char name[16];
    char phone[11];
};

// дані пристрою: заповнене лише одне поле, яке саме — каже тип пристрою
union DeviceInfo {int imei; char serial[12]; int inches;};

// замовлення з вкладеними структурами клієнта, дати й вартості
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

// вузол журналу: одне замовлення + зв'язки з сусідами
struct OrderNode{
    Order data;         // саме замовлення
    OrderNode *prev;    // попередній вузол (nullptr у першого)
    OrderNode *next;    // наступний вузол (nullptr в останнього)
};

// журнал замовлень: двозв'язний список
struct OrderList{
    OrderNode* head;    // перший вузол журналу
    OrderNode* tail;    // останній вузол журналу
    int size;           // скільки замовлень у журналі
};

// вузол пріоритетної черги: вказівник на замовлення з журналу
struct QNode{
    Order* order;   // адреса замовлення в журналі (не копія)
    QNode* next;    // наступний вузол черги
};

// майстер: ім'я, виконані ремонти, виручка; майстри утворюють кільце
struct Master{
    char mastername[24];
    int quantityDone;
    Money revenue;
    Master *next;
};

// вузол стеку чисел для обчислення виразу вартості (evalRPN)
struct StackNode{
    Money value;
    StackNode *next;
};

// запис стеку дій: що зробили і копія замовлення (для скасування)
struct Action{
    ActionType type;
    Order order;    // нове замовлення
    Action* next;
};


// гроші -> загальна кількість копійок
int toKop(const Money &m){
    return m.hrn * 100 + m.kop;
}

// копійки -> гроші (гривні та копійки)
Money fromKop(int kop){
    return{kop / 100, kop % 100};
}

// сума двох сум грошей
Money operator+(const Money &a, const Money &b){
    return fromKop(toKop(a) + toKop(b));
}

// різниця двох сум грошей
Money operator-(const Money &a, const Money &b){
    return fromKop(toKop(a) - toKop(b));
}

// гроші, помножені на кількість (однакові деталі)
Money operator*(const Money &a, int count){
    return fromKop(toKop(a) * count);
}

// чи перша сума менша за другу
bool operator<(const Money &a, const Money &b){
    return toKop(a) < toKop(b);
}

// друк грошей з двома знаками копійок, напр. 820.00
ostream &operator<<(ostream &os, const Money &m){
    return os << fixed << setprecision(2) << m.hrn + (m.kop / 100.0);
}

// тип пристрою словом для таблиці журналу
const char* typeName(DeviceType devtp){
    switch(devtp){
        case DeviceType::PHONE:
            return "PHONE";
        case DeviceType::LAPTOP:
            return "LAPTOP";
        case DeviceType::TV:
            return "TV";
    }
    return "";
}

// статус замовлення словом для таблиці журналу
const char* statusName(Status devst){
    switch (devst)
    {
    case Status::WAITING:
        return "WAITING";
    case Status::REPAIR:
        return "REPAIR";
    case Status::DONE:
        return "DONE";
    }
    return "";
}

// рядок таблиці журналу для одного замовлення
ostream &operator<<(ostream &os, const Order &o){
    char frdate[11];    // дата з нулями: 03.11.2026
    sprintf(frdate, "%02d.%02d.%d", o.date.day, o.date.month, o.date.year);
    char dtls[20];      // стовпець «Деталі»: IMEI / SN / inch
    if(o.type == DeviceType::PHONE){
        sprintf(dtls, "IMEI %06d", o.info.imei);
    }
    else if(o.type == DeviceType::LAPTOP){
        sprintf(dtls, "SN %s", o.info.serial);
    }
    else{
        sprintf(dtls, "%d inch", o.info.inches);
    }
    os << "| " << left << setw(3) << o.id << " | " << setw(15) << o.client.name << " | " << setw(10) << o.client.phone << " | " << setw(10) << frdate << " | " << setw(6) << typeName(o.type) << " | " << setw(14) << dtls << " | " << setw(2) << o.priority << " | " << setw(7) << statusName(o.status) << " | " << right << setw(9) << o.price << " |";
    return os;
}

// покласти значення на верх стеку
void push(StackNode* &top, Money value){
    StackNode * newNode = new StackNode;
    newNode->value = value;
    newNode->next = top;
    top = newNode;
}

// зняти верхнє значення; false, якщо стек порожній
bool pop(StackNode* &top, Money &value){
    if(top == nullptr){
        return false;
    }
    value = top->value;
    StackNode* temp = top;
    top = top->next;
    delete temp;

    return true;
}

// звільнити всі вузли стеку
void destroyStack(StackNode* &top){
    Money trash;
    while(top != nullptr){
        pop(top, trash);
    }
}

// записати дію (додавання/видалення) з копією замовлення на вершину стеку дій
void pushAction(Action* &top, ActionType type, const Order& order){
    Action* newAction = new Action;
    newAction->type = type;
    newAction->order = order;
    newAction->next = top;
    top = newAction;
}

// зняти останню дію з вершини стеку дій; false, якщо стек порожній
bool popAction(Action* &top, ActionType& type, Order& order){
    if(top == nullptr){
        return false;
    }
    type = top->type;
    order = top->order;
    Action* temp = top;
    top = top->next;
    delete temp;
    return true;
}

// текст числа (напр. 345.99) -> Money; false, якщо формат неправильний
bool textToMoney(const char* text, Money &m){
    int hrn = 0;    // гривні
    int kop = 0;    // копійки
    int digitsBefore = 0;   // скільки цифр у гривнях (до крапки), має бути 1-6
    int digitsAfter = 0;    // скільки цифр у копійках (після крапки), має бути 1-2
    bool hasDot = false;    // чи вже зустріли крапку
    for(int i = 0; text[i] != '\0'; i++){
        if(text [i] == '.'){
            if(hasDot == true){
                return false;
            }
            else{
                hasDot = true;
            }
        }
        else if(isdigit(text[i])){
            if(!hasDot){
                hrn = hrn * 10 + (text[i] - '0');
                digitsBefore++;
            }
            else{
                kop = kop * 10 + (text[i] - '0');
                digitsAfter++;
            }
        }
        else{
            return false;
        }
    }
    // гривні: від 1 до 6 цифр
    if(digitsBefore == 0 || digitsBefore > 6){
        return false;
    }
    // якщо була крапка, після неї 1 або 2 цифри
    if(hasDot && (digitsAfter == 0 || digitsAfter > 2)){
        return false;
    }
    // одна цифра після крапки - це десятки копійок: 99.9 -> 90 коп.
    if(digitsAfter == 1){
        kop *= 10;
    }
    m.hrn = hrn;
    m.kop = kop;
    return true;
}

// рядок з цифр -> ціле число; false, якщо в рядку не лише цифри
bool textToInt(const char *text, int &value){
    if(text[0] == '\0'){
        return false;
    }
    else if(strlen(text) > 9){
        return false;
    }
    value = 0;    // число набираємо з нуля
    for(int i = 0; text[i] != '\0'; i++){
        if(!isdigit(text[i])){
            return false;
        }
        else{
            value = value * 10 + (text[i] - '0');
        }
    }
    return true;
}

// обчислити вартість з виразу в оберненому польському записі; false і повідомлення при помилці
bool evalRPN(const char* expr, Money &res){
    char copyexpr[200];    // копія виразу: strtok змінює рядок, а expr - const
    strcpy(copyexpr, expr);
    StackNode* top = nullptr;    // порожній стек чисел
    int nums = 0;    // скільки чисел зараз у стеку
    char *word = strtok(copyexpr, " ");
    while(word != nullptr){
        Money num;
        if((word[0] == '+' || word[0] == '-' || word[0] == '*') && word[1] == '\0'){
            Money leftNum;    // ліве число операції
            Money rightNum;    // праве число (знімається першим)
            if(!pop(top, rightNum) || !pop(top, leftNum)){
                cout << "Помилка у виразі: для операції «" << word << "» бракує чисел." << endl;
                destroyStack(top);
                return false;
            }
            else{
                nums = nums - 2;    // два числа зняли зі стеку
                Money result;    // результат операції
                if(word[0] == '+'){
                    result = leftNum + rightNum;
                }
                else if(word[0] == '-'){
                    if(leftNum < rightNum){
                        cout << "Помилка у виразі: проміжний результат від'ємний." << endl;
                        destroyStack(top);
                        return false;
                    }
                    else{
                        result = leftNum - rightNum;
                    }
                }
                else{
                    if(rightNum.kop != 0 || rightNum.hrn < 1 || rightNum.hrn > 100){
                        cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100." << endl;
                        destroyStack(top);
                        return false;
                    }
                    else{
                        result = leftNum * rightNum.hrn;
                    }
                }
                push(top, result);   // результат операції назад у стек
                if(toKop(result) > 10000000){
                    cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                    destroyStack(top);
                    return false;
                }
                nums++;
            }
        }
        else if(textToMoney(word, num)){
            push(top, num);
            if(toKop(num) > 10000000){
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                destroyStack(top);
                return false;
            }
            nums++;
        }
        else{
            cout << "Помилка у виразі: «" << word << "» не є числом або операцією." << endl;
            destroyStack(top);
            return false;
        }
        word = strtok(nullptr, " ");
    }
    if(nums == 0){
        cout << "Помилка у виразі: порожній вираз." << endl;
        destroyStack(top);
        return false;
    }
    else if(nums > 1){
        cout << "Помилка у виразі: у стеку залишилось чисел: " << nums << ", а має бути одне." << endl;
        destroyStack(top);
        return false;
    }
    
    pop(top, res);    // єдине число, що лишилось, - відповідь
    if(toKop(res) == 0){
        cout << "Помилка у виразі: вартість має бути більшою за 0.00 грн." << endl;
        destroyStack(top);
        return false;
    }
    destroyStack(top);
    return true;
}

// слово лише з латинських літер, довжиною від 1 до maxLength
bool isLatinWord(const char *word, int maxLength){
    if(strlen(word) == 0 || strlen(word) > maxLength){
        return false;
    }
    for(int i = 0; word[i] != '\0'; i++){
        if(!((word[i] >= 'a' && word[i] <= 'z') || (word[i] >= 'A' && word[i] <= 'Z'))){
            return false;
        }
    }
    return true;
}

// телефон: рівно 10 цифр, перша 0
bool isPhone(const char* phone){
    if(strlen(phone) != 10){
        return false;
    }
    else if(phone[0] != '0'){
        return false;
    }
    for(int i = 0; i < strlen(phone); i++){
        if(!isdigit(phone[i])){
            return false;
        }
    }
    return true;
}

// дата у форматі ДД.ММ.РРРР: реальна дата, рік 2000-2099; записується в date
bool isDate(const char* inputdate, Date &date){
    if(strlen(inputdate) != 10){
        return false;
    }
    else if(inputdate[2] != '.' || inputdate[5] != '.'){
        return false;
    }
    for(int i = 0; i < strlen(inputdate); i++){
        if(i == 2 || i == 5){
            continue;
        }
        if(!isdigit(inputdate[i])){
            return false;
        }
    }
    date.day = (inputdate[0] - '0') * 10 + (inputdate[1] - '0');
    date.month = (inputdate[3] - '0') * 10 + (inputdate[4] - '0');
    date.year = (inputdate[6] - '0') * 1000 + (inputdate[7] - '0') * 100 + (inputdate[8] - '0') * 10 + (inputdate[9] - '0');

    if(date.year < 2000 || date.year > 2099 || date.month < 1 || date.month > 12){
        return false;
    }

    int daysInMonth;                    // скільки днів у цьому місяці
    if(date.month == 2){
        if(date.year % 4 == 0 && (date.year % 100 != 0 || date.year % 400 == 0)){
            daysInMonth = 29;           // високосний рік
        }
        else{
            daysInMonth = 28;
        }
    }
    else if(date.month == 4 || date.month == 6 || date.month == 9 || date.month == 11){
        daysInMonth = 30;
    }
    else{
        daysInMonth = 31;
    }
    if(date.day < 1 || date.day > daysInMonth){
        return false;
    }
    return true;
}

// IMEI: рівно 6 цифр; число записується в imei
bool isImei(const char* text, int &imei){
    if(strlen(text) != 6){
        return false;
    }
    for(int i = 0; text[i] != '\0'; i++){
        if(!isdigit(text[i])){
            return false;
        }
    }
    return textToInt(text, imei);
}

// серійний номер: від 1 до 11 символів, лише великі латинські літери і цифри
bool isSerial(const char* serial){
    if(strlen(serial) == 0 || strlen(serial) > 11){
        return false;
    }
    for(int i = 0; serial[i] != '\0'; i++){
        if(!((serial[i] >= 'A' && serial[i] <= 'Z') || isdigit(serial[i]))){
            return false;
        }
    }
    return true;
}

// додати замовлення в кінець журналу; повертає новий вузол (знадобиться для черги)
OrderNode* addOrderToBack(OrderList &list, const Order &order){
    OrderNode* newOrder = new OrderNode;    // новий вузол журналу
    newOrder->data = order;    // копія замовлення у вузол
    newOrder->next = nullptr;
    newOrder->prev = list.tail;
    if(list.head == nullptr){
        list.head = newOrder;
    }
    else{
        list.tail->next = newOrder;
    }
    list.tail = newOrder;
    list.size++;    // у журналі на одне більше
    return newOrder;
}

// знайти вузол журналу за номером замовлення; nullptr, якщо немає
OrderNode* findById(const OrderList &list, int id){
    OrderNode* p = list.head;    // p іде від голови журналу
    while(p != nullptr){
        if(p->data.id == id){
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

// вилучити вузол з будь-якого місця журналу і звільнити його
void removeOrderNode(OrderList &list, OrderNode* deleteNode){
    if(deleteNode->prev != nullptr){
        deleteNode->prev->next = deleteNode->next;
    }
    else{
        list.head = deleteNode->next;
    }

    if(deleteNode->next != nullptr){
        deleteNode->next->prev = deleteNode->prev;
    }
    else{
        list.tail = deleteNode->prev;
    }

    delete deleteNode;    // звільнити вузол
    list.size--;    // у журналі на одне менше
}

// виручка за завершеними ремонтами, рекурсивно від p до кінця журналу
Money revenue(const OrderNode *p){
    if(p == nullptr){
        return {0, 0};
    }
    Money next = revenue(p->next);    // рекурсія: виручка решти журналу
    if(p->data.status == Status::DONE){
        return (next + p->data.price);
    }
    else{
        return next;
    }
}

// поставити замовлення в чергу за пріоритетом (рівні - у порядку надходження)
void enqueue(QNode* &head, Order* order){
    QNode* newQNode = new QNode;    // новий вузол черги
    newQNode->order = order;
    newQNode->next = nullptr;
    if(head == nullptr || newQNode->order->priority > head->order->priority){
        newQNode->next = head;
        head = newQNode;
        return;
    }
    QNode* p = head;    // p шукатиме місце
    while(p->next != nullptr && p->next->order->priority >= order->priority){
        p = p->next;
    }
    newQNode->next = p->next;    // новий бере за руку наступника p
    p->next = newQNode;    // p бере за руку новий вузол
}

// кількість замовлень у черзі
int queueSize(const QNode* head){
    int counter = 0;    // лічильник
    while (head != nullptr){
        counter++;
        head = head->next;
    }
    return counter;
}

// зняти замовлення з голови черги; nullptr, якщо черга порожня
Order* dequeue(QNode* &head){
    if(head == nullptr){
        return nullptr;
    }
    Order* orderHead = head->order;    // замовлення з голови черги
    QNode* temp = head;
    head = head->next;
    delete temp;
    return orderHead;
}

// вилучити з черги вузол з цим замовленням (пункт 5)
void removeFromQueue(QNode* &head, Order* order){
    if(head == nullptr){
        return;
    }
    // замовлення в голові черги
    if(head->order == order){
        QNode* temp = head;
        head = head->next;
        delete temp;
        return;
    }

    QNode* p = head;    // p шукатиме місце
    while(p->next != nullptr && p->next->order != order){
        p = p->next;
    }
    if(p->next == nullptr){
        return;
    }
    QNode* temp = p->next;
    p->next = temp->next;
    delete temp;
}

// ввід полів нового замовлення з перевірками; false при першій помилці
bool inputOrder(Order &order){
    char inptorder[200];    // буфер для кожного рядка вводу
    cout << "Ім'я клієнта: ";
    cin.getline(inptorder, 200);
    if(!isLatinWord(inptorder, 15)){
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
        return false;
    }
    else{
        strcpy(order.client.name, inptorder);
    }

    cout << "Телефон (10 цифр): ";
    cin.getline(inptorder, 200);
    if(!isPhone(inptorder)){
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
        return false;
    }
    else{
        strcpy(order.client.phone, inptorder);
    }

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    cin.getline(inptorder, 200);
    if(!isDate(inptorder, order.date)){
        cout << "Помилка: некоректна дата." << endl;
        return false;
    }

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    cin.getline(inptorder, 200);
    int inptType;    // тип пристрою числом (1, 2, 3)
    if(textToInt(inptorder, inptType) == false || inptType < 1 || inptType > 3){
        cout << "Помилка: тип має бути 1, 2 або 3." << endl;
        return false;
    }
    else{
        if(inptType == 1){
            order.type = DeviceType::PHONE;    // число 1 -> PHONE
        }
        else if(inptType == 2){
            order.type = DeviceType::LAPTOP;
        }
        else{
            order.type = DeviceType::TV;
        }
    }

    // у union заповнюємо тільки те поле, яке відповідає типу
    if(order.type == DeviceType::PHONE){
        cout << "Останні 6 цифр IMEI: ";
        cin.getline(inptorder, 200);
        if(!isImei(inptorder, order.info.imei)){
            cout << "Помилка: потрібно рівно 6 цифр." << endl;
            return false;
        }
    }
    else if(order.type == DeviceType::LAPTOP){
        cout << "Серійний номер (до 11 символів: A-Z, 0-9): ";
        cin.getline(inptorder, 200);
        if(!isSerial(inptorder)){
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер або цифр." << endl;
            return false;
        }
        else{
            strcpy(order.info.serial, inptorder);    // серійник у поле union
        }
    }
    else{
        cout << "Діагональ (19-100 дюймів): ";
        cin.getline(inptorder, 200);
        if(!textToInt(inptorder, order.info.inches) || order.info.inches < 19 || order.info.inches > 100){
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100." << endl;
            return false;
        }
    }

    // опис несправності: від 1 до 80 байтів (кирилична літера = 2 байти)
    cout << "Опис несправності: ";
    cin.getline(inptorder, 200);
    if(strlen(inptorder) == 0 || strlen(inptorder) > 80){
        cout << "Помилка: опис має містити від 1 до 80 символів." << endl;
        return false;
    }
    else{
        strcpy(order.problem, inptorder);
    }

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    cin.getline(inptorder, 200);
    if(!textToInt(inptorder, order.priority) || order.priority < 1 || order.priority > 3){
        cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl;
        return false;
    }

    cout << "Вартість (обернений польський запис): ";
    cin.getline(inptorder, 200);
    if(!evalRPN(inptorder, order.price)){
        return false;
    }

    return true;
}

// ввід кількості та імен майстрів і побудова кільця
bool readMasters(Master* &first){
    char line[200];    // буфер для рядка вводу
    cout << "Кількість майстрів (від 1 до 5): ";
    cin.getline(line, 200);
    int quantity;
    if(!textToInt(line, quantity) || quantity < 1 || quantity > 5){
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5." << endl;
        return false;
    }
    cout << "Імена майстрів через пробіл: ";
    cin.getline(line, 200);
    char names[5][24];    // до 5 імен по 23 літери + '\0'
    int wordCounter = 0;    // скільки імен уже прочитали

    char *word = strtok(line, " ");     // перше слово
    while(word != nullptr){
        if(wordCounter == 5 || !isLatinWord(word, 23)){
            cout << "Помилка: кількість імен має дорівнювати " << quantity << ", кожне ім'я з латинських літер, до 23 символів." << endl;
            return false;
        }
        strcpy(names[wordCounter], word);
        wordCounter++;
        word = strtok(nullptr, " ");     // наступне слово
    }
    if(wordCounter != quantity){
        cout << "Помилка: кількість імен має дорівнювати " << quantity << ", кожне ім'я з латинських літер, до 23 символів." << endl;
        return false;
    }
    for(int i = 0; i < wordCounter; i++){
        for(int j = i + 1; j < wordCounter; j++){
            if(strcmp(names[i], names[j]) == 0){
                cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
                return false;
            }
        }
    }

    Master *last = nullptr;    // останній доданий майстер
    for(int i = 0; i < wordCounter; i++){
        Master *newMaster = new Master;
        strcpy(newMaster->mastername, names[i]);
        newMaster->quantityDone = 0;
        newMaster->revenue = {0, 0};
        newMaster->next = nullptr;
        if(first == nullptr){
            first = newMaster;          // перший майстер
        }
        else{
            last->next = newMaster;     // попередній вказує на нового
        }
        last = newMaster;               // новий тепер останній
    }
    last->next = first;                 // замкнути кільце: останній вказує на першого

    return true;
}

// знайти майстра в кільці за ім'ям (обхід do while); nullptr, якщо немає
Master* findMaster(Master* master, const char* searchedName){
    Master* p = master;
    do{
        if(strcmp(p->mastername, searchedName) == 0){
            return p;
        }
        p = p->next;
    }
    while(p != master);
    return nullptr;
}

// зчитати номер замовлення (пункти 4 і 5); false, якщо не ціле число
bool readOrderId(int &id){
    cout << "Номер замовлення: ";
    char idText[200];
    cin.getline(idText, 200);
    if(!textToInt(idText, id)){
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return false;
    }
    return true;
}

// показ пунктів меню
void showMenu(){
    cout << endl;
    cout << "1 - Додати замовлення" << endl;
    cout << "2 - Журнал замовлень" << endl;
    cout << "3 - Видати замовлення майстру" << endl;
    cout << "4 - Завершити ремонт" << endl;
    cout << "5 - Видалити замовлення" << endl;
    cout << "6 - Скасувати останню дію" << endl;
    cout << "7 - Звіт" << endl;
    cout << "8 - Розвернути журнал" << endl;
    cout << "0 - Вийти" << endl;
}

// пункт 1: ввести замовлення, видати номер, додати в журнал
void addOrder(OrderList &list, int &nextOrder, QNode* &head, Action* &action){
    Order order;    // нове замовлення
    if(!inputOrder(order)){
        return;
    }
    order.id = nextOrder;    // номер видається тільки після успішного вводу
    nextOrder++;
    order.status = Status::WAITING;    // нове замовлення очікує в черзі
    order.master[0] = '\0';    // майстра ще немає
    OrderNode* node = addOrderToBack(list, order);    // у журнал (запам'ятати вузол)
    enqueue(head, &node->data);    // у чергу - адресу замовлення з журналу
    pushAction(action, ActionType::ADD, node->data);    // у стек дій - копію
    cout << "Замовлення №" << order.id << " додано: вартість " << order.price << " грн, у черзі на ремонт: " << queueSize(head)<< "." << endl;
}

// пункт 2: журнал замовлень таблицею від head до tail
void printJournal(const OrderList &list, const QNode* head){
    if(list.head == nullptr){
        cout << "Журнал порожній." << endl;
        return;
    }
    const char *line = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << line << endl;
    cout << "| №   | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  | Вартість  |" << endl;
    cout << line << endl;
    OrderNode *p = list.head;
    while(p != nullptr){
        cout << p->data << endl;    // рядок друкує operator<< для Order
        p = p->next;
    }
    cout << line << endl;
    cout << "Усього замовлень: " << list.size << ", у черзі на ремонт: " << queueSize(head) << endl;
}

// пункт 3: видати замовлення з голови черги наступному майстру в кільці
void assignOrder(QNode* &head, Master* &curMaster){
    Order* order = dequeue(head);    // взяти з голови черги
    if(order == nullptr){
        cout << "Черга на ремонт порожня." << endl;
        return;
    }
    order->status = Status::REPAIR;    // видно і в журналі, бо це те саме замовлення
    strcpy(order->master, curMaster->mastername);
    cout << "Замовлення №" << order->id << " (пріоритет " << order->priority << ")" << " передано майстру " << curMaster->mastername << "." << endl;
    cout << "Несправність: " << order->problem << endl;
    cout << "У черзі залишилось: " << queueSize(head) << endl;
    curMaster = curMaster->next;    // наступне отримає наступний майстер у кільці
}

// пункт 4: завершити ремонт, зарахувати його майстру
void completeOrder(const OrderList &list, Master* master){
    int num;    // номер замовлення
    if(!readOrderId(num)){
        return;
    }
    OrderNode* node = findById(list, num);
    if(node == nullptr){
        cout << "Замовлення №" << num << " не знайдено." << endl;
        return;
    }
    if(node->data.status == Status::WAITING){
        cout << "Замовлення №" << num << " ще не передано майстру." << endl;
        return;
    }
    else if(node->data.status == Status::DONE){
        cout << "Замовлення №" << num << " уже завершено." << endl;
        return;
    }

    node->data.status = Status::DONE;    // ремонт завершено
    Master* repairMaster = findMaster(master, node->data.master);    // майстер за ім'ям із замовлення
    repairMaster->quantityDone++;    // +1 виконаний ремонт
    repairMaster->revenue = repairMaster->revenue + node->data.price;    // operator+ для Money
    cout << "Ремонт замовлення №" << num << " завершено. Майстер " << repairMaster->mastername << ": виконано " << repairMaster->quantityDone << ", виручка " << repairMaster->revenue << " грн." << endl;
}

// пункт 5: видалити замовлення, що очікує, з черги і з журналу
void deleteOrder(OrderList &list, QNode* &head, Action* &action){
    int num;    // номер замовлення
    if(!readOrderId(num)){
        return;
    }
    OrderNode* node = findById(list, num);
    if(node == nullptr){
        cout << "Замовлення №" << num << " не знайдено." << endl;
        return;
    }
    if(node->data.status != Status::WAITING){
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }
    removeFromQueue(head, &node->data);   // спершу з черги, поки вузол ще існує
    pushAction(action, ActionType::REMOVE, node->data);    // копія в стек дій до видалення вузла
    removeOrderNode(list, node);    // вилучити з журналу і звільнити
    cout << "Замовлення №" << num << " видалено. У журналі: " << list.size << ", у черзі: " << queueSize(head) << "." << endl;
}

// пункт 6: скасувати останню дію (додавання або видалення)
void undoAction(OrderList &list, QNode* &head, Action* &action){
    ActionType acttype;    // вид останньої дії
    Order orders;    // копія замовлення зі стеку дій
    if(!popAction(action, acttype, orders)){
        cout << "Немає дій для скасування." << endl;
        return;
    }
    if(acttype == ActionType::ADD){
        OrderNode* node = findById(list, orders.id);    // де це замовлення зараз у журналі
        if(node == nullptr || node->data.status != Status::WAITING){
            cout << "Додавання замовлення №" << orders.id << " скасувати неможливо: його вже передано майстру." << endl;
            return;
        }
        removeFromQueue(head, &node->data);
        removeOrderNode(list, node);    // вилучити з журналу і звільнити
        cout << "Скасовано додавання замовлення №" << orders.id << endl;
    }
    else{
        OrderNode* node = addOrderToBack(list, orders);    // повернути копію в кінець журналу
        enqueue(head, &node->data);    // у чергу - адресу замовлення з журналу
        cout << "Скасовано видалення замовлення №" << orders.id << ": його повернуто в кінець журналу і в чергу." << endl;
    }
}

// пункт 8: розвернути журнал на місці (поміняти prev і next у кожному вузлі)
void reverseList(OrderList &list){
    if(list.head == nullptr){
        cout << "Журнал порожній." << endl;
        return;
    }
    OrderNode* p = list.head;    // p іде від голови журналу
    while(p != nullptr){
        OrderNode* temp;    // тимчасовий для обміну prev і next
        temp = p->next;
        p->next = p->prev;
        p->prev = temp;
        p = p->prev;
    }
    OrderNode* tempList;    // тимчасовий для обміну head і tail
    tempList = list.head;
    list.head = list.tail;
    list.tail = tempList;

    cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head->data.id << ", останнім №" << list.tail->data.id << "." << endl;
}

// пункт 7: звіт - замовлення за вартістю, різниця, виручка, майстри по колу
void report(const OrderList &list, Master* currentMaster){
    if(list.size == 0){
        cout << "Журнал порожній." << endl;
        return;
    }
    Order** arr = new Order*[list.size];    // динамічний масив адрес замовлень
    OrderNode* p = list.head;    // p іде від голови журналу
    for(int i = 0; p != nullptr; i++){
        arr[i] = &p->data;
        p = p->next;
    }

    // сортування бульбашкою: за спаданням вартості, при рівній вартості - за зростанням номера
    for(int i = 0; i < list.size - 1; i++){
        for(int j = 0; j < list.size - 1 - i; j++){
            bool cheaper = arr[j]->price < arr[j + 1]->price;
            bool samePrice = !(arr[j]->price < arr[j + 1]->price) && !(arr[j + 1]->price < arr[j]->price);
            if(cheaper || (samePrice && arr[j]->id > arr[j + 1]->id)){
                Order* temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    cout << "Замовлення за вартістю:" << endl;
    for(int i = 0; i < list.size; i++){
        cout << " №" << arr[i]->id << " " << arr[i]->price << " грн " << statusName(arr[i]->status) << endl;
    }

    cout << "Різниця між найдорожчим і найдешевшим: " << (arr[0]->price - arr[list.size - 1]->price) << " грн" << endl;
    delete[] arr;    // масив створено через new[]
    cout << "Виручка за завершеними ремонтами: " << revenue(list.head) << " грн" << endl;

    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    Master* m = currentMaster;    // починаємо з того, хто отримає наступне
    do{
        cout << " " << m->mastername << " виконано: " << m->quantityDone << ", виручка: " << m->revenue << " грн" << endl;
        m = m->next;
    }
    while(m != currentMaster);
}

// звільнити всі вузли журналу
void destroyJournal(OrderList &list){
    OrderNode* p = list.head;    // p іде від голови журналу
    while(p != nullptr){
        OrderNode* nextNode = p->next;   // запам'ятати наступного, поки p ще існує
        delete p;
        p = nextNode;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

// звільнити всі вузли черги (самі замовлення живуть у журналі, їх тут не чіпаємо)
void destroyQueue(QNode* &head){
    while(head != nullptr){
        QNode* temp = head;
        head = head->next;
        delete temp;
    }
}

// звільнити всі записи стеку дій
void destroyActions(Action* &top){
    while(top != nullptr){
        Action* temp = top;
        top = top->next;
        delete temp;
    }
}

// звільнити кільце майстрів: обхід do while, бо останній вказує на першого
void destroyMasters(Master* &first){
    if(first == nullptr){
        return;
    }
    Master* p = first;
    do{
        Master* nextMaster = p->next;   // запам'ятати наступного, поки p ще існує
        delete p;
        p = nextMaster;
    }
    while(p != first);
    first = nullptr;
}

// головна функція: майстри, потім меню до виходу
int main(){
    Master *masters = nullptr;    // кільце майстрів (вказує на наступного в черзі)
    OrderList list = {nullptr, nullptr,0};    // порожній журнал
    int nextOrder = 101;    // номери видаються з 101
    QNode* queue = nullptr;    // порожня пріоритетна черга
    Action* action = nullptr;    // порожній стек дій
    if(readMasters(masters) == false){
        return 0;
    }

    char input[200];    // рядок з вибором пункту меню
    while(true){
        showMenu();
        cout << "Ваш вибір: ";
        if(!cin.getline(input, 200)){
            break;
        }
        int choice;    // номер пункту меню
        if(!textToInt(input, choice)){
            cout << "Помилка: введіть номер пункту меню." << endl;
            continue;
        }
        if(choice == 0){
            break;
        }

        switch(choice){
            case 1:
                addOrder(list, nextOrder, queue, action);
                break;
            case 2:
                printJournal(list, queue);
                break;
            case 3:
                assignOrder(queue, masters);
                break;
            case 4:
                completeOrder(list, masters);
                break;
            case 5:
                deleteOrder(list, queue, action);
                break;
            case 6:
                undoAction(list, queue, action);
                break;
            case 7:
                report(list, masters);
                break;
            case 8:
                reverseList(list);
                break;
            default:
                cout << "Помилка: пункту " << choice << " немає в меню." << endl;
        }
    }

    // пункт 0 або кінець вводу: звільнити всю динамічну пам'ять
    destroyJournal(list);
    destroyQueue(queue);
    destroyActions(action);
    destroyMasters(masters);
    return 0;
}