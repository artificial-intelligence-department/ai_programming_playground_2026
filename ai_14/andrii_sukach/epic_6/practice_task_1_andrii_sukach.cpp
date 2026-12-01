/*
Задача: Сервісний центр: черга ремонтів
Виконав: Сукач Андрій (ШІ-14)
*/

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

enum class ActionType { 
    ADD, 
    REMOVE 
};

struct Money { 
    int hrn; 
    int kop;
};

Money operator+(const Money &a, const Money &b) {
    long long total = ((long long)a.hrn * 100 + a.kop) + ((long long)b.hrn * 100 + b.kop);
    return {(int)(total / 100), (int)(total % 100)};
}

Money operator-(const Money &a, const Money &b){
 long long diff = ((long long)a.hrn * 100 + a.kop) - ((long long)b.hrn * 100 + b.kop);
return {(int)(diff / 100), (int)(diff % 100)};
}

Money operator*(const Money &a, int k){
    long long total = ((long long)a.hrn*100 + a.kop)*k;
    return {(int)total/100, (int)total%100};
}

bool operator<(const Money &a, const Money &b){
    if((long long)a.hrn*100 + a.kop<(long long)b.hrn*100 + b.kop){
        return true;
    } else return false;
}

ostream& operator<<(ostream& os, const Money& m) {
    os << m.hrn << '.';
    if (m.kop < 10) os << '0';
    os << m.kop;
    return os;
}

struct Date{
int day;
int month;
int year;
}; 

struct Client{
char name[16];
char phoneNumber[11];
};

union DeviceInfo { 
    int imei; 
    char serial[12]; 
    int inches; 
};

struct Order{
    int n;
    Client client;
    Date date;
    DeviceInfo info;
    DeviceType type;
    Status status;
    char problem[81];
    int priority;
    Money price;
    char masterName[24];
};

ostream& operator<<(ostream& os, const Order& o) {
    // Форматуємо дату, деталі та ціну в тимчасові рядки
    char dateStr[12];
    snprintf(dateStr, sizeof(dateStr), "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);

    char detailsStr[20];
    const char* typeStr = "";
    switch (o.type) {
        case DeviceType::PHONE:
            typeStr = "PHONE";
            snprintf(detailsStr, sizeof(detailsStr), "IMEI %06d", o.info.imei);
            break;
        case DeviceType::LAPTOP:
        typeStr = "LAPTOP";
            snprintf(detailsStr, sizeof(detailsStr), "SN %s", o.info.serial);
            break;
         case DeviceType::TV:
        typeStr = "TV";
            snprintf(detailsStr, sizeof(detailsStr), "%d inch", o.info.inches);
            break;
        
    }

    const char* statusStr = "";
    switch (o.status) {
        case Status::WAITING:
            statusStr = "WAITING";
             break;
        case Status::REPAIR:
            statusStr = "REPAIR";
             break;
          case Status::DONE:
            statusStr = "DONE";
             break;
    }
  
    char priceStr[16];
    snprintf(priceStr, sizeof(priceStr), "%d.%02d", o.price.hrn, o.price.kop);

    // Виводимо рядок таблиці з фіксованою шириною колонок
    os << "| " << setw(3)  << right << o.n
       << " | " << setw(15) << left  << o.client.name
       << " | " << setw(10) << left  << o.client.phoneNumber
       << " | " << dateStr
       << " | " << setw(6)  << left  << typeStr
       << " | " << setw(14) << left  << detailsStr
       << " | " << setw(2)  << right << o.priority
       << " | " << setw(7)  << left  << statusStr
       << " | " << setw(9)  << right << priceStr << " |";

    return os;
}

struct OrderNode{
   Order order;
   OrderNode* prev;
   OrderNode* next;
};

 struct OrderList{
    int size = 0;
    OrderNode* head = nullptr;
    OrderNode* tail = nullptr;
 };

 struct QNode{
    Order* order;
    QNode* next;
 };

 struct Master{
    char name[24];
    int doneReapirs;
    Money receipt;
    Master* next;

 };

 

 struct Action{
    ActionType action;
    Order order;
    Action* next;
 };

 struct NumNode {
    Money val;
    NumNode* next;
};



Master* cinMaster();
void freeMaster(Master*& head);
bool cinOrder(Order& ord);
void clearStack(NumNode*& top);
bool readMoney(const char* s, Money& m);
bool evalRPN(const char* expr, Money& res);
void pushOrderBack(OrderList& list, const Order& ord);
void queue(QNode*& head, Order* ordPtr);
void journalOrder(const OrderList& journal, const QNode* queue);
void freeQueue(QNode*& head);
void freeHistory(Action*& top);
void freeJournal(OrderList& list);
void giveOrder(QNode*& queue, Master*& currentMaster);
OrderNode* findById(const OrderList& list, int id);
void finishRepair(OrderList& journal, Master* startMaster);
void deleteOrder(OrderList& journal, QNode*& queue, Action*& history);
void undoAction(OrderList& journal, QNode*& repairQueue, Action*& history);
Money revenue(const OrderNode *p);
void printReport(const OrderList& journal, Master* currentMaster);
void reverseJournal(OrderList& journal);

int main(){
Master* currentMaster = cinMaster();
    if (currentMaster == nullptr) return 0;

    OrderList journal;            // двозв'язний список усіх замовлень
    QNode* repairQueue = nullptr; // пріоритетна черга
    Action* history = nullptr;    // стек дій для скасування
    int nextId = 101;

    char choiceBuf[256];
    while (true) {
        cout << "\n Пункт  Операція" << endl;
cout << "1 Додати замовлення" << endl;
cout << "2 Журнал замовлень" << endl;
cout << "3 Видати замовлення майстру" << endl;
cout << "4 Завершити ремонт" << endl;
cout << "5 Видалити замовлення" << endl;
cout << "6 Скасувати останню дію"<< endl;
cout <<"7 Звіт" << endl;
cout << "8 Розвернути журнал"<< endl;
cout << "0 Вийти"<< endl;

cout << "Ваш вибір: ";
        if (!cin.getline(choiceBuf, sizeof(choiceBuf))) break;

        int choice = -1;
        if (strlen(choiceBuf) == 1 && isdigit((unsigned char)choiceBuf[0])) {
            choice = choiceBuf[0] - '0';
        }

        if (choice == 0) break;

        switch (choice) {
            case 1: {
                Order ord;
                if (cinOrder(ord)) {
                    ord.n = nextId++;
                    ord.status = Status::WAITING;
                    ord.masterName[0] = '\0';
                    pushOrderBack(journal, ord);
                    queue(repairQueue, &journal.tail->order);
                    history = new Action{ActionType::ADD, ord, history};
                    int qCount = 0;
                    for (QNode* q = repairQueue; q != nullptr; q = q->next) qCount++;
                    cout << "Замовлення №" << ord.n << " додано: вартість " << ord.price
                         << " грн, у черзі на ремонт: " << qCount << ".\n";
                }
                break;
            }
            case 2:
                journalOrder(journal, repairQueue);
                break;
            case 3:
                giveOrder(repairQueue, currentMaster);
                break;
            case 4:
                finishRepair( journal, currentMaster);
                break;
            case 5:
                deleteOrder(journal, repairQueue, history);
                break;
            case 6:
                undoAction(journal, repairQueue, history);
                break;
            case 7:
                printReport(journal, currentMaster);
                break;
            case 8:
                reverseJournal(journal); 
                break;
            default:
                cout << "Помилка: введіть пункт меню від 0 до 8.\n";
                break;
        }
    }

    freeQueue(repairQueue);
    freeHistory(history);
    freeJournal(journal);
    freeMaster(currentMaster);
    return 0;


}

Master* cinMaster() {
    char buf[256];
    cout << "Введіть кількість майстрів (від 1 до 5): ";
    if (!cin.getline(buf, sizeof(buf))) return nullptr;

    // Перевіряємо, що ввели рівно 1 символ і це цифра від '1' до '5'
    if (strlen(buf) != 1 || buf[0] < '1' || buf[0] > '5') {
        cout << "Помилка: кількість майстрів має бути від 1 до 5.\n";
        return nullptr;
    }
    int n = buf[0] - '0'; // перетворюємо символ у число 

    cout << "Введіть мена майстрів через пробіл: ";
    if (!cin.getline(buf, sizeof(buf))) return nullptr;
      int count = 0;
    char temp[256];
    strcpy(temp, buf);

    // рахуємо кількість слів
    char *token = strtok(temp, " ");
    while (token != nullptr) {//ділить на слова
        count++;
        token = strtok(nullptr, " ");
    }

    if (count != n) {
    cout << "Помилка: кількість імен має дорівнювати " << n
         << ", кожне ім'я з латинських літер, до 23 символів.\n";
    return nullptr;
}

char names[5][24];
strcpy(temp, buf);
token = strtok(temp, " ");
int i = 0;

while (token != nullptr) {
    int len = strlen(token);
    if (len < 1 || len > 23) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів.\n";
        return nullptr;
    }
    for (int j = 0; j < len; j++) {
        char c = token[j];
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))) {
            cout << "Помилка: кількість імен має дорівнювати " << n
                 << ", кожне ім'я з латинських літер, до 23 символів.\n";
            return nullptr;
        }
    }
    for (int k = 0; k < i; k++) {
        if (strcmp(names[k], token) == 0) {
            cout << "Помилка: імена майстрів не повинні повторюватися.\n";
            return nullptr;
        }
    }
    strcpy(names[i], token);
    i++;
    token = strtok(nullptr, " ");
}

Master* head = nullptr;
Master* tail = nullptr;
for (int i = 0; i < n; i++) {
    Master* node = new Master;
    strcpy(node->name, names[i]);
    node->doneReapirs = 0;
    node->receipt = {0, 0};
    node->next = nullptr;

    if (head == nullptr) {
        head = tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
}
tail->next = head; // останній майстер вказує на першого
return head;
}

void freeMaster(Master*& head){
if (head == nullptr) return;
    Master* curr = head;
    do {
        Master* temp = curr;
        curr = curr->next;
        delete temp;
    } while (curr != head);
    head = nullptr;
}

bool cinOrder(Order& ord){
//name
    char buf[256];
    while (true) {
    cout << "Введіть ім'я клієнта(Слово з латинських літер довжиною від 1 до 15): ";
    if (!cin.getline(buf, sizeof(buf))) return false;

    if (strlen(buf) < 1 || strlen(buf) > 15) {
        cout << "Помилка: ім'я має складатись з латинських літер і бути довжиною від 1 до 15.\n";
        continue;
    }
    int i = 0;
    for (; i < strlen(buf); i++){
        if(!(((buf[i]>='A') && (buf[i]<= 'Z')) || ((buf[i]>= 'a') && (buf[i]<= 'z')))){
             cout << "Помилка: ім'я має складатись з латинських літер і бути довжиною від 1 до 15.\n";
             break;
        }
    }
    if (i < strlen(buf)) continue;

    char name[16];
    for (int j = 0; j < strlen(buf); j++){
        name[j] = buf[j];
    }
strcpy(ord.client.name, buf);
break;
}

//phone
while (true) {
      cout << "Введіть телефон клієнта(10 цифр, перша цифра 0): ";
     if (!cin.getline(buf, sizeof(buf))) return false;

     if (strlen(buf) != 10 || buf[0] != '0') {
        cout << "Помилка: телефон має починатись з 0 і мати довжина 10\n";
        continue;
    }

char phone[11];
    int i = 0;
    for (; i < strlen(buf); i++){
        if(buf[i] <='9' && buf[i] >= '0'){
        phone[i] = buf[i];
    } else {cout << "Помилка: телефон має включати тільки цифри\n";
        break;}
    }
    if (i < strlen(buf)) continue;

strcpy(ord.client.phoneNumber, buf);
break;
}

//date
while (true) {
 cout << "Введіть дату прийому(Рівно ДД.ММ.РРРР з ведучими нулями, реальна дата, рік від 2000 до 2099): ";
    if (!cin.getline(buf, sizeof(buf))) return false;

    if (strlen(buf) != 10 || buf[2] != '.'||  buf[5] != '.'|| buf[0] >'3'|| buf[0] < '0'|| buf[1] > '9' || buf[1] < '0'|| buf[3]> '1'|| buf[3] < '0' || buf[4] <'0' || buf[4] > '9'|| buf[6] !='2' || buf[7] !='0'|| buf[8] <'0' || buf[8] > '9'|| buf[9] <'0' || buf[9] > '9' ){
        cout << "Помилка: дата прийому має мати формат:(Рівно ДД.ММ.РРРР з ведучими нулями, реальна дата, рік від 2000 до 2099)\n";
        continue;
    }

    int day;
        day = ((buf[0] - '0')*10)+(buf[1] - '0');

    int month;
        month = ((buf[3] - '0')*10)+(buf[4] - '0');

    int year;
        year = 2000+((buf[8] - '0')*10)+(buf[9] - '0');

        if(month > 12|| month < 1){
        cout << "Помилка: дата прийому має мати формат:(Рівно ДД.ММ.РРРР з ведучими нулями, реальна дата, рік від 2000 до 2099)\n";
        continue; 
        }

    if(day > 31|| day <1){
        cout << "Помилка: дата прийому має мати формат:(Рівно ДД.ММ.РРРР з ведучими нулями, реальна дата, рік від 2000 до 2099)\n";
       continue; 
    }
    
    if(month == 4 || month == 6 || month ==9 ||month == 11){
            if (day > 30|| day <1) {
        cout << "Помилка: дата прийому має мати формат:(Рівно ДД.ММ.РРРР з ведучими нулями, реальна дата, рік від 2000 до 2099)\n";
        continue;
    }
    }

    if(year % 4 == 0 && month == 2){
        if(day > 29|| day <1){
        cout << "Помилка: дата прийому має мати формат:(Рівно ДД.ММ.РРРР з ведучими нулями, реальна дата, рік від 2000 до 2099)\n";
        continue;
        }
    } else  if(month == 2){
        if(day > 28|| day <1){
        cout << "Помилка: дата прийому має мати формат:(Рівно ДД.ММ.РРРР з ведучими нулями, реальна дата, рік від 2000 до 2099)\n";
        continue;
        }
    }
    ord.date = {day, month, year};
    break;
}

    //type and info
    while (true) {
      cout << "Введіть тип пристрою(1= телефон, 2=ноутбук, 3=телевізор)";
     if (!cin.getline(buf, sizeof(buf))) return false;

     if (strlen(buf) != 1 || buf[0] !='1' && buf[0] !='2' && buf[0] !='3') {
        cout << "Помилка: введіть правильний тип пристрою(1= телефон, 2=ноутбук, 3=телевізор)\n";
        continue;
    }
    break;
}
int typeN= buf[0]-'0';

    if (typeN == 1){
    char type[6] = "PHONE";

        while (true) {
         cout << "Введіть IMEI(рівно 6 цифр)";
        if (!cin.getline(buf, sizeof(buf))) return false;

         if (strlen(buf) != 6) {
        cout << "Помилка: IMEI має мати рівно 6 цифр\n";
       continue;
         }
        char imei[6];
        int i = 0;
        for (; i < strlen(buf); i++){
        if(buf[i] <='9' && buf[i] >= '0'){
        imei[i] = buf[i];
                } else {cout << "Помилка: IMEI має тільки цифри(6)\n";
                break;
            }
        }
        if (i < strlen(buf)) continue;

        int imeiVal = 0;
        for (int j = 0; j < 6; j++) {
            imeiVal = imeiVal * 10 + (buf[j] - '0');
            }
        ord.type = DeviceType::PHONE;
        ord.info.imei = imeiVal;
        break;
        }
    } else if(typeN == 2){
    char type[7] = "LAPTOP";
        while (true) {
         cout << "Введіть серійний номер довжиною від 1 до 11 з великих латинських літер і цифр; ";
        if (!cin.getline(buf, sizeof(buf))) return false;

         if (strlen(buf) < 1 || strlen(buf) > 11) {
        cout << "Помилка: серійний номер має мати бути довжиною від 1 до 11\n";
       continue;
         }
        char serial[11];
        int i = 0;
        for (; i < strlen(buf); i++){
        if(buf[i] <='9' && buf[i] >= '0' || (buf[i] >= 'A' && buf[i] <= 'Z')){
        serial[i] = buf[i];
                } else {cout << "Помилка: серійний номер має складатись з великих латинських літер і цифр\n";
                break;}
            }
            if (i < strlen(buf)) continue;

            ord.type = DeviceType::LAPTOP;
            strcpy(ord.info.serial, buf);
            break;
        }
    } else {
        char type[3] = "TV";
        while (true) {
         cout << "Введіть довжину діагоналі телевізора( від 19 до 100 дюймів): ";
        if (!cin.getline(buf, sizeof(buf))) return false;

         if (strlen(buf) < 1 || strlen(buf) > 3) {
        cout << "Помилка: дожина діагоналі має бути від 19 до 100 дюймі) \n";
       continue;
         }
        int inches = 0;
        int i = 0;
        for (; i < strlen(buf); i++){
            if (buf[i] < '0' || buf[i] > '9') {
                cout << "Помилка: діагональ має бути числом від 19 до 100.\n";
                    break;
                }
            inches = inches * 10 + (buf[i] - '0');
            }
        if (i < strlen(buf)) continue;
        
        if (inches >100 || inches < 19){
         cout << "Помилка: дожина діагоналі має бути від 19 до 100 дюймі) \n";
        continue;
        }
    ord.type = DeviceType::TV;
    ord.info.inches = inches;
    break;
        }
    }

//problem
char problem[81];
while (true) {
  cout << "Введіть вашу проблему(до 40 кириличних літер і до 80 латинських літер) ";
    if (!cin.getline(buf, sizeof(buf))) return false;

     if (strlen(buf) < 1 || strlen(buf) > 80) {
        cout << "Помилка: повідомлення про проблему має складати з 40 кириличних або 80 латинських літер \n";
       continue;
        }

    for (int i =0; i< strlen(buf); i++){
        problem[i] = buf[i];
        }
        strcpy(ord.problem, buf);
        break;
    }
    //priority
  while (true) {
    cout << "Введіть пріоритет(1 звичайний, 2 підвищений, 3 терміновий): ";
    if (!cin.getline(buf, sizeof(buf))) return false;

    if (strlen(buf) != 1 || buf[0] < '1' || buf[0] > '3') {
        cout << "Помилка: пріоритеність має бути від 1 до 3.\n";
       continue;
    }
    int priority = buf[0] - '0';

    ord.priority = priority;
    break;
}
    //price
    while (true) {
cout << "Вартість (обернений польський запис): ";
if (!cin.getline(buf, sizeof(buf))) return false;
if (!evalRPN(buf, ord.price)) continue;
break;
    }

return true;
}

void clearStack(NumNode*& top) {
    while (top != nullptr) {
        NumNode* tmp = top;
        top = top->next;
        delete tmp;
    }
}

// Простий розбір числа: до 6 цифр гривень і 1-2 цифри копійок після крапки
bool readMoney(const char* s, Money& m) {
    int i = 0, hrn = 0, kop = 0, digits = 0;

    while (isdigit((unsigned char)s[i])) {
        if (++digits > 6) return false;
        hrn = hrn * 10 + (s[i++] - '0');
    }
    if (digits == 0) return false;

    if (s[i] == '.') {
        i++;
        if (!isdigit((unsigned char)s[i])) return false;
        kop = (s[i++] - '0') * 10; // перша цифра після крапки 
        if (isdigit((unsigned char)s[i])) {
            kop += (s[i++] - '0'); // друга цифра, якщо є
        }
    }

    if (s[i] != '\0') return false; // зайві символи в кінці
    m = {hrn, kop};
    return true;
}

bool evalRPN(const char* expr, Money& res) {
    char buf[256];
    if (strlen(expr) >= sizeof(buf)) return false;
    strcpy(buf, expr);

    char* tok = strtok(buf, " ");
    if (tok == nullptr) {
        cout << "Помилка: вираз порожній.\n";
        return false;
    }

    NumNode* top = nullptr;
    while (tok != nullptr) {
        if (strcmp(tok, "+") == 0 || strcmp(tok, "-") == 0 || strcmp(tok, "*") == 0) {
            if (!top || !top->next) {
                cout << "Помилка: для операції «" << tok << "» бракує чисел.\n";
                clearStack(top);
                return false;
            }

            // Дістаємо два верхні числа: b (праве) і a (ліве)
            Money b = top->val;
            NumNode* tmp = top; 
            top = top->next; 
            delete tmp;

            Money a = top->val;
            tmp = top; 
            top = top->next; 
            delete tmp;

            Money step = {0, 0};
            if (tok[0] == '+') {
                step = a + b;
            } else if (tok[0] == '-') {
                step = a - b;
                if (step < Money{0, 0}) {
                    cout << "Помилка: проміжний результат від'ємний.\n";
                    clearStack(top);
                    return false;
                }
            } else {
                if (b.kop != 0 || b.hrn < 1 || b.hrn > 100) {
                    cout << "Помилка: множник має бути цілим числом від 1 до 100.\n";
                    clearStack(top);
                    return false;
                }
                step = a * b.hrn;
            }

            if (Money{100000, 0} < step) {
                cout << "Помилка: сума перевищує 100000.00 грн.\n";
                clearStack(top);
                return false;
            }
            top = new NumNode{step, top}; // push у стек
        } else {
            Money val;
            if (!readMoney(tok, val)) {
                cout << "Помилка: «" << tok << "» не є числом або операцією.\n";
                clearStack(top);
                return false;
            }
            if (Money{100000, 0} < val) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                clearStack(top);
                return false;
            }
            top = new NumNode{val, top}; // push у стек
        }
        tok = strtok(nullptr, " ");
    }

    if (top->next != nullptr) {
        int cnt = 0;
        for (NumNode* p = top; p; p = p->next) cnt++;
        cout << "Помилка: у стеку залишилось чисел: " << cnt << ", а має бути одне.\n";
        clearStack(top);
        return false;
    }

    res = top->val;
    delete top;

    if (res.hrn == 0 && res.kop == 0) {
        cout << "Помилка: вартість не може дорівнювати 0.00 грн.\n";
        return false;
    }
    return true;
}

void pushOrderBack(OrderList& list, const Order& ord){
    OrderNode* node = new OrderNode{ord, list.tail, nullptr};
    if (list.head == nullptr){
        list.head = list.tail = node;
    } else {
        list.tail->next = node; 
        list.tail = node;
    }
    list.size++;
}

void queue(QNode*& head, Order* ordPtr){
    if (head == nullptr || ordPtr->priority > head->order->priority){
        QNode* next = head;
        head = new QNode{ordPtr, head};
        } else{
        QNode* curr = head;
        while (curr->next != nullptr && curr->next->order->priority >= ordPtr->priority) {
            curr = curr->next;
        }
        curr->next = new QNode{ordPtr, curr->next};
        }
}

void journalOrder(const OrderList& journal, const QNode* queue){
    if(journal.size == 0) {
        cout << "Журнал порожній.\n";
    } else {
        cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n"
             << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n"
             << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";

        for (OrderNode* curr = journal.head; curr != nullptr; curr = curr->next) {
            cout << curr->order << "\n";
        }

        cout << "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
        int qCount = 0;
        for (const QNode* q = queue; q != nullptr; q = q->next) qCount++;
        cout << "Усього замовлень: " << journal.size << ", у черзі на ремонт: " << qCount << "\n";
    }
}

void freeQueue(QNode*& head) {
    while (head != nullptr) {
        QNode* tmp = head;
        head = head->next;
        delete tmp;
    }
}

void freeHistory(Action*& top) {
    while (top != nullptr) {
        Action* tmp = top;
        top = top->next;
        delete tmp;
    }
}

void freeJournal(OrderList& list) {
    OrderNode* curr = list.head;
    while (curr != nullptr) {
        OrderNode* nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

void giveOrder(QNode*& queue, Master*& currentMaster){
    if (queue == nullptr){
        cout << "Черга очікування порожня.\n";
        return;
    }
    QNode* top = queue;
    Order* ord = top->order; //забираємо з вузла черги вказівник на саме замовлення
    queue = queue->next;
    delete top;

    ord->status = Status::REPAIR;
    strcpy(ord->masterName, currentMaster->name);
    currentMaster = currentMaster->next;

    int rem = 0;
    for (QNode* q = queue; q != nullptr; q = q->next) rem++;
    cout << "Замовлення №" << ord->n << " (пріоритет " << ord->priority
         << ") передано майстру " << ord->masterName << ".\n";
    cout << "Несправність: " << ord->problem << "\n";
    cout << "У черзі залишилось: " << rem << "\n";
}

OrderNode* findById(const OrderList& list, int id) {
    OrderNode* curr = list.head;
    while (curr != nullptr) {
        if (curr->order.n == id) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

void finishRepair(OrderList& journal, Master* startMaster){
    if (journal.head == nullptr){
    cout << "Помилка: журнал замовлень порожній\n";
    return;
} else {
    char buf[256];
    int id = 0;
    while (true){
    id = 0;
    cout << "Введіть Номер замовлення (Ціле число): ";
    if (!cin.getline(buf, sizeof(buf))) return;
    if (strlen(buf) < 1 || strlen(buf) > 9 || buf[0] == '0'){
        cout << "Помилка: номер замовлення починається з 101 і є цілим числом\n";
        continue;
    }

        break;
    }

    for (int i = 0; i < strlen(buf); i++){
    if (!(buf[i] >= '0' && buf[i] <= '9')){
         cout << "Помилка: номер замовлення починається з 101 і є цілим числом\n";
        return;
    } else {
    id = id*10 + (buf[i]-'0');
            }
        }

    OrderNode* curr = findById(journal, id);
    if (curr == nullptr) {
        cout << "Помилка: замовлення з таким номером не знайдено\n";
        return;
    }

    if (curr->order.status == Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру.\n";
        return;
    }
    if (curr->order.status == Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено.\n";
        return;
    }

curr->order.status = Status::DONE;
Master* m = startMaster;

do {  
if(strcmp(m->name, curr->order.masterName) == 0){
    break;
}
m = m-> next;
} while (m != startMaster);
m->doneReapirs++;
m->receipt = m->receipt + curr->order.price;
cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name
     << ": виконано " << m->doneReapirs << ", виручка " << m->receipt << " грн.\n";
}
}

void deleteOrder(OrderList& journal, QNode*& queue, Action*& history){
     if (journal.head == nullptr){
    cout << "Помилка: журнал замовлень порожній\n";
    return;
} else {
    char buf[256];
    int id = 0;
    while (true){
    id = 0;
    cout << "Введіть Номер замовлення (Ціле число): ";
    if (!cin.getline(buf, sizeof(buf))) return;
    if (strlen(buf) < 1 || strlen(buf) > 9 || buf[0] == '0'){
        cout << "Помилка: номер замовлення починається з 101 і є цілим числом\n";
        continue;
    }

        break;
    }

    for (int i = 0; i < strlen(buf); i++){
    if (!(buf[i] >= '0' && buf[i] <= '9')){
         cout << "Помилка: номер замовлення починається з 101 і є цілим числом\n";
        return;
    } else {
    id = id*10 + (buf[i]-'0');
            }
        }


    OrderNode* curr = findById(journal, id);
    if (curr == nullptr) {
        cout << "Помилка: замовлення з таким номером не знайдено\n";
        return;
    }

if(curr->order.status != Status::WAITING){
    cout << "Помилка: Видалити можна лише замовлення зі статусом WAITING\n";
    return;
}
Order delOrder = curr->order;

//видалення з черги
if (queue != nullptr && queue->order->n == id) {
    QNode* temp = queue;
    queue = queue->next;
    delete temp;
} else if (queue != nullptr) {
    QNode* q = queue;
    while (q->next != nullptr && q->next->order->n != id) {
        q = q->next;
    }
    if (q->next != nullptr) {
        QNode* temp = q->next;
        q->next = temp->next;
        delete temp;
    }
}

//видалення з журналу
if (curr->prev != nullptr) {
    curr->prev->next = curr->next;
} else {
    journal.head = curr->next;
}

if (curr->next != nullptr) {
    curr->next->prev = curr->prev;
} else {
    journal.tail = curr->prev;
}

delete curr;
journal.size--;


history = new Action{ActionType::REMOVE, delOrder, history};
int qCount = 0;
for (QNode* q = queue; q != nullptr; q = q->next) qCount++;
cout << "Замовлення №" << id << " видалено. У журналі: " << journal.size
     << ", у черзі: " << qCount << ".\n";
    }
}




void undoAction(OrderList& journal, QNode*& repairQueue, Action*& history){
 if(history == nullptr){
    cout << "Нема дій для скасування" << endl;
    return;
 }

Action* act = history;
history = history->next;

if(act->action == ActionType::ADD){
    OrderNode* curr = findById(journal, act->order.n);

    if(curr == nullptr || curr->order.status != Status::WAITING){
        cout << "Помилка: неможливо скасувати — замовлення вже в роботі або виконане.\n";
        delete act;
        return;
    } else if (curr == nullptr || curr->order.status == Status::WAITING){
        //видалення з черги
        if (repairQueue != nullptr && repairQueue->order->n == act->order.n) {
            QNode* temp = repairQueue;
            repairQueue = repairQueue->next;
            delete temp;
            } else if (repairQueue != nullptr) {
            QNode* q = repairQueue;
            while (q->next != nullptr && q->next->order->n != act->order.n) {
            q = q->next;
            }
            if (q->next != nullptr) {
            QNode* temp = q->next;
            q->next = temp->next;
            delete temp;
        }
    }

        //видалення з журналу
    if (curr->prev != nullptr) {
        curr->prev->next = curr->next;
    } else {
        journal.head = curr->next;
    }

    if (curr->next != nullptr) {
        curr->next->prev = curr->prev;
    } else {
        journal.tail = curr->prev;
    }

    delete curr;
    journal.size--;
     cout <<" Скасовано додавання замовлення №" << act->order.n << " його видалено з журналу і в черги." << endl;
    }
    } else if (act->action == ActionType::REMOVE){
        pushOrderBack(journal, act->order);
        queue(repairQueue, &journal.tail->order);
        cout <<" Скасовано видалення замовлення №" << act->order.n << " його повернуто в кінець журналу і в чергу." << endl;
    }
    delete act;
}

Money revenue(const OrderNode *p){
   if (p == nullptr) return {0, 0};
   if (p->order.status == Status::DONE){
    return p->order.price + revenue(p->next);
   } else {
    return revenue(p->next);
   }
}

void printReport(const OrderList& journal, Master* currentMaster){
    cout << "Замовлення за вартістю:" << endl;
    if(journal.size == 0){
        cout << "Журнал порожній." << endl;
        cout << "Різниця між найдорожчим і найдешевшим: 0.00 грн" << endl;
    }
    if(journal.size > 0){
        Order** arr = new Order*[journal.size];

        OrderNode* curr = journal.head;
        int idx = 0;
        while (curr != nullptr) {
         arr[idx] = &curr->order;
         idx++;
        curr = curr->next;
        }

        for (int i = 0; i < journal.size; i++){
             for (int j = 0; j < journal.size - 1; j++){
        bool needSwap = false;
        if (arr[j]->price < arr[j + 1]->price) {
        needSwap = true; // ліве дешевше за праве -> міняємо, бо треба за спаданням
        } else if (!(arr[j]->price < arr[j + 1]->price) && !(arr[j + 1]->price < arr[j]->price)) {
            // ціни рівні -> перевіряємо номери (мають іти за зростанням)
         if (arr[j]->n > arr[j + 1]->n) {
        needSwap = true;
        }
    }

if (needSwap) {
    Order* tmp = arr[j];
    arr[j] = arr[j + 1];
    arr[j + 1] = tmp;
                }
             }
        }
        const char* statusStr = "";
        for (int i = 0; i < journal.size; i++){
            if (arr[i]->status == Status::DONE){
                statusStr = "DONE";
            } else if (arr[i]->status == Status::WAITING){
                statusStr = "WAITING";
            } else if (arr[i]->status == Status::REPAIR){
                statusStr = "REPAIR";
        }

        cout << "  №" << arr[i]->n << "  " << setw(8) << right << arr[i]->price << " грн  " << statusStr << "\n";
    }

    Money diff = arr[0]->price - arr[journal.size - 1]->price;
    cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн\n";
    delete[] arr;
}


cout << "Виручка за завершеними ремонтами: " << revenue(journal.head) << " грн\n";
    cout << "Майстри, починаючи з наступного в черзі:\n";
    Master* m = currentMaster;
    do {
        cout << "  " << setw(12) << left << m->name
             << "виконано: " << m->doneReapirs
             << ", виручка: " << m->receipt << " грн\n";
        m = m->next;
} 
while (m != currentMaster);

}

void reverseJournal(OrderList& journal) {
    if (journal.head == nullptr) {
        cout << "Журнал порожній.\n";
        return;
    }

    OrderNode* curr = journal.head;
    while (curr != nullptr) {
        OrderNode* tmp = curr->prev;
        curr->prev = curr->next;
        curr->next = tmp;
        curr = curr->prev; // йдемо далі через новий prev (це старий next)
    }

    OrderNode* tmp = journal.head;
    journal.head = journal.tail;
    journal.tail = tmp;

    cout << "Журнал розвернуто: тепер першим іде замовлення №" << journal.head->order.n
         << ", останнім №" << journal.tail->order.n << ".\n";
}