#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;

enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionType { ADD, DELETE };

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
    char masterName[24];
};

struct Master{
    char name[24];
    int doneRepairs;
    Money income;
    Master* next;
};

// Журнал замовлень
struct OrderNode{
    Order data;
    OrderNode* prev;
    OrderNode* next;
};

struct OrderList{
    OrderNode* head;
    OrderNode* tail;
    int size;
};

// Пріоритетна черга
struct QNode{
    Order* order;
    QNode* next;
};

// Запис стеку дій
struct Action{
    ActionType type;
    Order orderCopy;
    Action* next;
};

struct RpnNode{
    long long kop;
    RpnNode* next;
};


Money operator+(const Money& a, const Money& b){
    long long total = (long long)a.hrn * 100 + a.kop + (long long)b.hrn * 100 + b.kop;
    return {(int)(total / 100), (int)(total % 100)};
}

Money operator-(const Money& a, const Money& b){
    long long total = ((long long)a.hrn * 100 + a.kop) - ((long long)b.hrn * 100 + b.kop);
    return {(int)(total / 100), (int)(total % 100)};
}

Money operator*(const Money& a, int count){
    long long total = ((long long)a.hrn * 100 + a.kop) * count;
    return {(int)(total / 100), (int)(total % 100)};
}

bool operator<(const Money& a, const Money& b){
    if(a.hrn != b.hrn) return a.hrn < b.hrn;
    return a.kop < b.kop;
}

ostream& operator<<(ostream& os, const Money& m){
    char buf[32];
    sprintf(buf, "%d.%02d", m.hrn, m.kop);
    os << buf;
    return os;
}

ostream& operator<<(ostream& os, const Order& o){
    const char* typeStr = (o.type == DeviceType::PHONE) ? "PHONE"
    : (o.type == DeviceType::LAPTOP) ? "LAPTOP" : "TV";
    
    const char* statusStr = (o.status == Status::WAITING) ? "WAITING" :
    (o.status == Status::REPAIR) ? "REPAIR" : "DONE";

    char infoStr[24];
    if(o.type == DeviceType::PHONE){
        sprintf(infoStr, "IMEI %06d", o.info.imei); // %06d зберігає ведучі нулі (наприклад, 001207)
    }else if(o.type == DeviceType::LAPTOP){
        sprintf(infoStr, "SN %s", o.info.serial);
    }else{
        sprintf(infoStr, "%d inch", o.info.inches);
    }

    char row[256];
    sprintf(row, "| %3d | %-15s | %-10s | %02d.%02d.%04d | %-6s | %-14s | %2d | %-7s | %6d.%02d |",
            o.id,
            o.client.name,
            o.client.phone,
            o.date.day, o.date.month, o.date.year,
            typeStr,
            infoStr,
            o.priority,
            statusStr,
            o.price.hrn, o.price.kop);

    os << row;
    return os;
}

// Перевірка імені майстра
bool isValidName(const char* s, int maxLen = 23){
    int len = strlen(s);
    if(len < 1 || len > maxLen) return false;

    for(int i = 0; i < len; i++){
        if(!isalpha(s[i])) return false;
    }
    return true;
}

// Перевірка дати
bool isValidDate(const char* s, Date& d){
    if(strlen(s) != 10 || s[2] != '.' || s[5] != '.') return false;

    for(int i = 0; i < 10; i++){
        if(i == 2 || i == 5) continue;
        if(!isdigit(s[i])) return false;
    }

    d.day = (s[0] - '0') * 10 + (s[1] - '0');
    d.month = (s[3] - '0') * 10 + (s[4] - '0');
    d.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
    
    if(d.year < 2000 || d.year > 2099 || d.month < 1 || d.month > 12) return false;

    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if(d.year % 4 == 0 && (d.year % 100 != 0 || d.year % 400 == 0)){
        daysInMonth[1] = 29;
    }

    return d.day >= 1 && d.day <= daysInMonth[d.month - 1];
}

// Операції над стеком

void pushRpn(RpnNode*& top, long long kop){
    top = new RpnNode{kop, top};
}

bool popRpn(RpnNode*& top, long long& kop){
    if(!top) return false;
    RpnNode* tmp = top;
    kop = tmp->kop;
    top = top->next;
    delete tmp;
    return true;
}

void clearRpn(RpnNode*& top){
    while(top){
        RpnNode* tmp = top;
        top = top->next;
        delete tmp;
    }
}

// Переведення у копійки
bool parseMoney(const char* tok, long long& kop){
    int len = strlen(tok);
    int dot = -1;
    for(int i = 0; i < len; i++){
        if(tok[i] == '.'){
            if(dot != -1) return false;
            dot = i;
        }else if(!isdigit(tok[i])) return false;
    }

    int intLen = (dot == -1) ? len : dot;
    if(intLen < 1 || intLen > 6) return false;
    long long hrn = 0;
    for(int i = 0; i < intLen; i++) hrn = hrn * 10 + (tok[i] - '0');

    long long c = 0;
    if(dot != -1){
        int fracLen = len - dot - 1;
        if(fracLen < 1 || fracLen > 2) return false; // 1 або 2 цифри після крапки
        c = (tok[dot + 1] - '0') * 10 + (fracLen == 2 ? (tok[dot + 2] - '0') : 0);
    }

    kop = hrn * 100 + c;
    return true;
}

// Обчислення вартості в польському записі
bool evalRPN(const char* expr, Money& res){
    const long long MAX_KOP = 10000000LL;

    char buf[256];
    strncpy(buf, expr, 255);
    buf[255] = '\0';

    RpnNode* top = nullptr;
    char* tok = strtok(buf, " ");
    if(!tok){
        cout << "Помилка у виразі: порожній вираз.\n";
        return false;
    }

    while(tok != 0){
        if(strcmp(tok, "+") == 0 || strcmp(tok, "-") == 0 || strcmp(tok, "*") == 0){
            long long a = 0, b = 0;

            if(!popRpn(top, b) || !popRpn(top, a)){
                cout << "Помилка у виразі: для операції «" << tok << "» бракує чисел.\n";
                clearRpn(top);
                return false;
            }
            long long calc = 0;
            if(tok[0] == '+') calc = a + b;
            else if(tok[0] == '-') calc = a - b;
            else{
                if(b%100 != 0 || b / 100 < 1 || b / 100 > 100){
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                    clearRpn(top);
                    return false;
                }
                calc = a * (b / 100);
            }
            // Перевірка обмежень після кожного кроку
            if(calc < 0){
                cout << "Помилка у виразі: проміжний результат від'ємний.\n";
                clearRpn(top);
                return false;
            }
            if(calc > MAX_KOP){
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                clearRpn(top);
                return false;
            }

            pushRpn(top, calc);
        }else{
            long long val = 0;
            if(!parseMoney(tok, val)){
                cout << "Помилка у виразі: «" << tok << "» не є числом або операцією.\n";
                clearRpn(top);
                return false;
            }
            if(val > MAX_KOP){
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                clearRpn(top);
                return false;
            }
            pushRpn(top, val);
        }
        tok = strtok(nullptr, " ");
    }
    long long finalKop = 0;
    popRpn(top, finalKop);
    if(top != nullptr){
        int left = 1;
        for(RpnNode* p = top; p != nullptr; p = p->next) left++;
        cout << "Помилка у виразі: у стеку залишилось чисел: " << left << ", а має бути одне.\n";
        clearRpn(top);
        return false;
    }

    if(finalKop == 0){
        cout << "Помилка у виразі: кінцевий результат не може дорівнювати 0.00 грн.\n";
        return false;
    }

    res = {(int)(finalKop / 100), (int)(finalKop % 100)};
    return true;
    
}

// Пошук дублікатів імен в кільцевому списку
Master* findMaster(Master* head, const char* name){
    if(!head) return nullptr;
    Master* cur = head;
    do{
        if(strcmp(cur->name, name) == 0) return cur;
        cur = cur->next;
    }while(cur != head);
    return nullptr;
}

// Звільнення пам'яті кільцевого списку майстрів
void freeMasters(Master*& head){
    if(!head) return;
    Master* cur = head->next;
    while(cur != head){
        Master* tmp = cur;
        cur = cur->next;
        delete tmp;
    }
    delete head;
    head = nullptr;
}

// Додавання замовлення в кінець журналу
void appendOrder(OrderList& list, const Order& ord){
    OrderNode* node = new OrderNode{ord, list.tail, nullptr};
    if(list.tail) list.tail->next = node;
    else list.head = node;
    list.tail = node;
    list.size++;
}

// Пошук вузла замовлення в журналі за ід
OrderNode* findById(const OrderList& list, int id){
    for(OrderNode* cur = list.head; cur != nullptr; cur = cur->next){
        if(cur->data.id == id) return cur;
    }
    return nullptr;
}

// Вилучення вузла з двозв'язного списку
void removeOrderNode(OrderList& list, OrderNode* node){
    if(!node) return;

    if(node->prev) node->prev->next = node->next;
    else list.head = node->next;

    if(node->next) node->next->prev = node->prev;
    else list.tail = node->prev;

    list.size--;
    delete node;
}

// Пріоритетна черга
void pushQueue(QNode*& qHead, int& qSize, Order* ord){
QNode* node = new QNode{ord, nullptr};

  if(!qHead || ord->priority > qHead->order->priority){
        node->next = qHead;
        qHead = node;
    }else{
        QNode* cur = qHead;
        while(cur->next && cur->next->order->priority >= ord->priority){
            cur = cur->next;
        }
        node->next = cur->next;
        cur->next = node;
    }
    qSize++;
}

Order* popQueue(QNode*& qHead, int& qSize){
    if(!qHead) return nullptr;

    QNode* tmp = qHead;
    Order* ord = tmp->order;
    qHead = qHead->next;
    delete tmp;
    qSize--;

    return ord;
}

void removeFromQueue(QNode*& qHead, int& qSize, const Order* target){
    QNode* cur = qHead;
    QNode* prev = nullptr;

    while(cur != nullptr){
        if(cur->order == target){
            if(prev) prev->next = cur->next;
            else qHead = cur->next;

            delete cur;
            qSize--;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

// Запис дії на вершину стеку скасування
void pushAction(Action*& top, ActionType type, const Order& ord){
    top = new Action{type, ord, top};
}

// Видати замовлення майстру
void assignOrder(QNode*& qHead, int& qSize, Master*& currentMaster){
    if(!qHead){
        cout << "Черга на ремонт порожня\n";
        return;
    }
    Order* ord = popQueue(qHead, qSize);
    ord->status = Status::REPAIR;
    strcpy(ord->masterName, currentMaster->name);

    cout << "Замовлення №" << ord->id << " (пріоритет " << ord->priority
         << ") передано майстру " << currentMaster->name << ".\n";
    cout << "Несправність: " << ord->problem << '\n';
    cout << "У черзі залишилось: " << qSize << '\n';
    
    currentMaster = currentMaster->next;
}

// Завершити ремонт замовлення і нарахувати виручку майстру
void completeOrder(OrderList& journal, Master* masterHead){
    char line[256];
    cout << "Номер замовлення: ";
    if(!cin.getline(line, sizeof(line))) return;

    int len = strlen(line);
    if(len < 1 || len > 9){
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return;
    }
    int id = 0;
    for(int i = 0; i < len; i++){
        if(!isdigit((unsigned char)line[i])){
            cout << "Помилка: номер замовлення має бути цілим числом.\n";
            return;
        }
        id = id * 10 + (line[i] - '0');
    }

    OrderNode* node = findById(journal, id);
    if(!node){
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }

    Order& ord = node->data;

    if(ord.status == Status::WAITING){
        cout << "Замовлення №" << ord.id << " ще не передано майстру.\n";
        return;
    }
    if(ord.status == Status::DONE){
        cout << "Замовлення №" << ord.id << " уже завершено.\n";
        return;
    }

    ord.status = Status::DONE;

    Master* m = findMaster(masterHead, ord.masterName);
    if(m){
        m->doneRepairs++;
        m->income = m->income + ord.price; 
        cout << "Ремонт замовлення №" << ord.id << " завершено. Майстер " << m->name
             << ": виконано " << m->doneRepairs << ", виручка " << m->income << " грн.\n";
    }
}

// Видалити замовлення
void deleteOrder(OrderList& journal, QNode*& qHead, int& qSize, Action*& undoTop){
    char line[256];
    cout << "Номер замовлення: ";
    if(!cin.getline(line, sizeof(line))) return;

    int len = strlen(line);
    if(len < 1 || len > 9){
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return;
    }
    int id = 0;
    for(int i = 0; i < len; i++){
        if(!isdigit((unsigned char)line[i])){
            cout << "Помилка: номер замовлення має бути цілим числом.\n";
            return;
        }
        id = id * 10 + (line[i] - '0');
    }

    OrderNode* node = findById(journal, id);
    if(!node){
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }

    if(node->data.status != Status::WAITING){
        cout << "Видалити можна тільки замовлення в черзі.\n";
        return;
    }

    pushAction(undoTop, ActionType::DELETE, node->data);
    removeFromQueue(qHead, qSize, &node->data);
    removeOrderNode(journal, node);

    cout << "Замовлення №" << id << " видалено. У журналі: " << journal.size
         << ", у черзі: " << qSize << ".\n";
}

// Скасувати останню дію зі стеку
void undoAction(OrderList& journal, QNode*& qHead, int& qSize, Action*& undoTop){
    if(!undoTop){
        cout << "Немає дій для скасування.\n";
        return;
    }
    Action* act = undoTop;
    undoTop = undoTop->next;

    if(act->type == ActionType::ADD){
        OrderNode* node = findById(journal, act->orderCopy.id);

        if(!node || node->data.status != Status::WAITING){
            cout << "Додавання замовлення №" << act->orderCopy.id
                 << " скасувати неможливо: його вже передано майстру.\n";
        }else{
            removeFromQueue(qHead, qSize, &node->data);
            removeOrderNode(journal, node);
            cout << "Скасовано додавання замовлення №" << act->orderCopy.id
                 << ": його видалено з журналу і черги.\n";
        }
    }else if(act->type == ActionType::DELETE){
        Order ord = act->orderCopy;
        ord.status = Status::WAITING;
        ord.masterName[0] = '\0';

        appendOrder(journal, ord);
        pushQueue(qHead, qSize, &journal.tail->data);

        cout << "Скасовано видалення замовлення №" << ord.id
             << ": його повернуто в кінець журналу і в чергу.\n";
    }

    delete act;
}

// Рекурсивний підрахунок виручки за завершеними ремонтами
Money revenue(const OrderNode* p){
    if(!p) return {0, 0};

    Money rest = revenue(p->next);
    if(p->data.status == Status::DONE){
        return p->data.price + rest;
    }
    return rest;
}

// Звіт
void showReport(const OrderList& journal, Master* currentMaster){
    if(journal.size == 0){
        cout << "Замовлень немає.\n";
    }else{
        Order** arr = new Order*[journal.size];
        int idx = 0;
        for(OrderNode* cur = journal.head; cur != nullptr; cur = cur->next){
            arr[idx++] = &cur->data;
        }

        // Сортування за спаданням вартості 
        for(int i = 0; i < journal.size - 1; i++){
            for(int j = 0; j < journal.size - i - 1; j++){
                bool samePrice = (arr[j]->price.hrn == arr[j + 1]->price.hrn &&
                                  arr[j]->price.kop == arr[j + 1]->price.kop);

                if((arr[j]->price < arr[j + 1]->price) ||
                   (samePrice && arr[j]->id > arr[j + 1]->id)){
                    Order* tmp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = tmp;
                }
            }
        }

        cout << "Замовлення за вартістю:\n";
        for(int i = 0; i < journal.size; i++){
            const char* st = (arr[i]->status == Status::WAITING) ? "WAITING" :
                             (arr[i]->status == Status::REPAIR) ? "REPAIR" : "DONE";

            char row[128];
            sprintf(row, "  №%-5d %7d.%02d грн  %s",
                    arr[i]->id, arr[i]->price.hrn, arr[i]->price.kop, st);
            cout << row << '\n';
        }

        Money diff = arr[0]->price - arr[journal.size - 1]->price;
        cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн\n";

        delete[] arr;
    }

    Money totalRev = revenue(journal.head);
    cout << "Виручка за завершеними ремонтами: " << totalRev << " грн\n";

    cout << "Майстри, починаючи з наступного в черзі:\n";
    Master* cur = currentMaster;
    do{
        char row[128];
        sprintf(row, "  %-13s виконано: %d, виручка: %d.%02d грн",
                cur->name, cur->doneRepairs, cur->income.hrn, cur->income.kop);
        cout << row << '\n';
        cur = cur->next;
    }while(cur != currentMaster);
}

// Розвернути журнал на місці
void reverseJournal(OrderList& journal){
    if(journal.size == 0){
        cout << "Журнал порожній.\n";
        return;
    }

    OrderNode* cur = journal.head;
    while(cur != nullptr){
        OrderNode* nextNode = cur->next;
        cur->next = cur->prev;
        cur->prev = nextNode;
        cur = nextNode;
    }

    OrderNode* tmp = journal.head;
    journal.head = journal.tail;
    journal.tail = tmp;

    cout << "Журнал розвернуто: тепер першим іде замовлення №" << journal.head->data.id
         << ", останнім №" << journal.tail->data.id << ".\n";
}

// Очищення пам'яті журналу, черги та стеку дій при завершенні програми
void freeAll(OrderList& list, QNode*& qHead, Action*& undoTop){
    while(list.head){
        OrderNode* tmp = list.head;
        list.head = list.head->next;
        delete tmp;
    }
    list.tail = nullptr;
    list.size = 0;

    while(qHead){
        QNode* tmp = qHead;
        qHead = qHead->next;
        delete tmp;
    }
    while(undoTop){
        Action* tmp = undoTop;
        undoTop = undoTop->next;
        delete tmp;
    }
}

// Зчитування і валідація майстрів
Master* inputMasters(){
    char line[256];

    cout << "Кількість майстрів (від 1 до 5): ";
    if(!cin.getline(line, sizeof(line)) || strlen(line) != 1 || line[0] < '1' || line[0] > '5'){
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5.\n";
        return nullptr;
    }

    int n = line[0] - '0'; // Переводимо символ цифри в число

    cout << "Імена майстрів через пробіл: ";
    if(!cin.getline(line, sizeof(line))){
        cout << "Помилка вводу імен майстрів.\n";
        return nullptr;
    }

    Master* head = nullptr;
    Master* tail = nullptr;
    int count = 0;

    // Розбиваємо рядок на слова
    char* word = strtok(line, " ");

    while(word != nullptr){
        if(count >= n || !isValidName(word)){
            cout << "Помилка: кількість імен має дорівнювати " << n 
            << ", кожне ім'я з латинських літер, до 23 символів.\n";
            freeMasters(head);
            return nullptr;
        }

        // Перевіряємо чи не дублюється ім'я майстра
        if(findMaster(head, word) != nullptr){
            cout << "Помилка: імена майстрів не повинні повторюватися.\n";
            freeMasters(head);
            return nullptr;
        }

        // Новий майстер
        Master* m = new Master;
        strcpy(m->name, word);
        m->doneRepairs = 0;
        m->income = {0, 0};
        if(!head){
            head = tail = m;
            m->next = head;
        }else{
            tail->next = m;
            tail = m;
            tail->next = head;
        }

        count++;
        word = strtok(nullptr, " ");

    }
    if(count != n){
        cout << "Помилка: кількість імен має дорівнювати " << n
        << ", кожне ім'я з латинських літер, до 23 символів.\n";
        freeMasters(head);
        return nullptr;
    }
    return head;
}

void addOrder(OrderList& journal, QNode*& qHead, int& qSize, Action*& undoTop, int& nextId){
    char line[256];
    Order ord;
    ord.id = nextId;
    ord.status = Status::WAITING;
    ord.masterName[0] = '\0';

    cout << "Ім'я клієнта: ";
    if(!cin.getline(line, sizeof(line)) || !isValidName(line, 15)){
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return;
    }
    strcpy(ord.client.name, line);

    cout << "Телефон (10 цифр): ";
    if(!cin.getline(line, sizeof(line)) || strlen(line) != 10 || line[0] != '0'){
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return;
    }

    for(int i = 0; i < 10; i++){
        if(!isdigit(line[i])){
            cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
            return;
        }
    }
    strcpy(ord.client.phone, line);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if(!cin.getline(line, sizeof(line)) || !isValidDate(line, ord.date)){
        cout << "Помилка: некоректна дата.\n";
        return;
    }

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    if(!cin.getline(line, sizeof(line)) || strlen(line) != 1 || line[0] < '1' || line[0] > '3'){
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";
        return;
    }
    ord.type = (DeviceType)(line[0] - '0');

    // Дані пристрою
    if(ord.type == DeviceType::PHONE){
        cout << "Останні 6 цифр ІМЕІ: ";
        if(!cin.getline(line, sizeof(line)) || strlen(line) != 6){
            cout << "Помилка: потрібно рівно 6 цифр.\n";
            return;
        }
        int imeiVal = 0;
        for(int i = 0; i < 6; i++){
            if(!isdigit((unsigned char)line[i])){
                cout << "Помилка: потрібно рівно 6 цифр.\n";
                return;
            }
            imeiVal = imeiVal * 10 + (line[i] - '0');
        }
        ord.info.imei = imeiVal;
    }else if(ord.type == DeviceType::LAPTOP){
        cout << "Серійний номер: ";
        int len = 0;
        if(!cin.getline(line, sizeof(line)) || (len = strlen(line)) < 1 || len > 11){
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер або цифр.\n";
            return;
        }
        for(int i = 0; i < len; i++){
            char c = line[i];
            if(!((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))){
                cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер або цифр.\n";
                return;
            }
        }
        strcpy(ord.info.serial, line);
    }else{
        cout << "Діагональ (19-100): ";
        int len = 0;
        if(!cin.getline(line, sizeof(line)) || (len = strlen(line)) < 2 || len > 3){
            cout << "Помилка: діагональ має бути від 19 до 100 дюймів.\n";
            return;
        }
        int inches = 0;
        for(int i = 0; i < len; i++){
            if(!isdigit((unsigned char)line[i])){
                cout << "Помилка: діагональ має бути від 19 до 100 дюймів.\n";
                return;
            }
            inches = inches * 10 + (line[i] - '0');
        }
        if(inches < 19 || inches > 100){
            cout << "Помилка: діагональ має бути від 19 до 100 дюймів.\n";
            return;
        }
        ord.info.inches = inches;
    }
    // Опис несправності
    cout << "Опис несправності: ";
    if(!cin.getline(line, sizeof(line)) || strlen(line) < 1 || strlen(line) > 80){
        cout << "Помилка: опис несправності має містити від 1 до 80 байтів.\n";
        return;
    }
    strcpy(ord.problem, line);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if(!cin.getline(line, sizeof(line)) || strlen(line) != 1 || line[0] < '1' || line[0] > '3'){
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return;
    }
    ord.priority = line[0] - '0';

    cout << "Вартість (обернений польський запис): ";
    if(!cin.getline(line, sizeof(line)) || !evalRPN(line, ord.price)){
        return;
    }

    nextId++;
    appendOrder(journal, ord);
    pushQueue(qHead, qSize, &journal.tail->data); 
    pushAction(undoTop, ActionType::ADD, ord);

    cout << "Замовлення №" << ord.id << " додано: вартість " << ord.price
         << " грн, у черзі на ремонт: " << qSize << ".\n";
}

void printJournal(const OrderList& journal, int qSize){
    if(journal.size == 0){
        cout << "Журнал порожній\n";
        return;
    }
    const char* border = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << border << '\n';
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n";
    cout << border << '\n';

    for(OrderNode* cur = journal.head; cur != nullptr; cur = cur->next){
        cout << cur->data << '\n';
    }

    cout << border << '\n';
    cout << "Усього замовлень: " << journal.size
         << ", у черзі на ремонт: " << qSize << '\n';
}

int main(){
    Master* head = inputMasters();
    if(!head) return 0;

    Master* currentMaster = head;

    OrderList journal = {nullptr, nullptr, 0};
    QNode* qHead = nullptr;
    int qSize = 0;
    Action* undoTop = nullptr;
    int nextId = 101;

    int num = -1;
    char line[256];

    do{
        cout << "Пункт\tОперація\n";
        cout << "1\tДодати замовлення\n";
        cout << "2\tЖурнал замовлень\n";
        cout << "3\tВидати замовлення майстру\n";
        cout << "4\tЗавершити ремонт\n";
        cout << "5\tВидалити замовлення\n";
        cout << "6\tСкасувати останню дію\n";
        cout << "7\tЗвіт\n";
        cout << "8\tРозвернути журнал\n";
        cout << "0\tВийти\n";

        cout << "Ваш вибір: ";
        if(!cin.getline(line, sizeof(line))) break;

        int len = strlen(line);
        bool isDigits = (len >= 1 && len <= 9);
        for(int i = 0; i < len; i++){
            if(!isdigit((unsigned char)line[i])) isDigits = false;
        }
        if(!isDigits){
            cout << "Помилка: введіть номер пункту меню.\n";
            num = -1;
            continue;
        }

        num = 0;
        for(int i = 0; i < len; i++){
            num = num * 10 + (line[i] - '0');
        }

        if(num > 8 || num < 0){
            cout << "Помилка: пункту " << num << " немає в меню.\n";
            continue;
        }

        switch(num){
            case 1:
                addOrder(journal, qHead, qSize, undoTop, nextId);
                break;
            case 2:
                printJournal(journal, qSize);
                break;
            case 3:
                assignOrder(qHead, qSize, currentMaster);
                break;
            case 4:
                completeOrder(journal, head);
                break;
            case 5:
                deleteOrder(journal, qHead, qSize, undoTop);
                break;
            case 6:
                undoAction(journal, qHead, qSize, undoTop);
                break;
            case 7:
                showReport(journal, currentMaster);
                break;
            case 8:
                reverseJournal(journal);
                break;
            case 0:
                break;
        }
    }while(num != 0);

    freeAll(journal, qHead, undoTop);
    freeMasters(head);

    return 0;
}