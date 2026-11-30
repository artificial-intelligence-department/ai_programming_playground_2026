/*
Сервісний центр: черга ремонтів
Кузовніков В'ячеслав Євгенійович
ШІ-13
*/

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;

bool isValidDate(const char *date) {
    if (strlen(date) != 10 || date[2] != '.' || date[5] != '.') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit((unsigned char)date[i])) return false;
    }
    int d = (date[0] - '0') * 10 + (date[1] - '0');
    int m = (date[3] - '0') * 10 + (date[4] - '0');
    int y = (date[6] - '0') * 1000 + (date[7] - '0') * 100 + (date[8] - '0') * 10 + (date[9] - '0');

    if (y < 2000 || y > 2099 || m < 1 || m > 12) return false;
    int daysInMonth[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0)) daysInMonth[2] = 29;
    return d >= 1 && d <= daysInMonth[m];
}

enum class DeviceType { PHONE = 1, LAPTOP, TV };

enum class Status { WAITING, REPAIR, DONE };

enum class ActionType { ADD, DELETE }; 

struct Money { 
    int hrn; 
    int kop; 
};

Money operator+(const Money &a, const Money &b) {
    long long total = (long long)a.hrn * 100 + a.kop + (long long)b.hrn * 100 + b.kop;
    Money res;
    res.hrn = (int)(total / 100);
    res.kop = (int)(total % 100);
    return res;
}

Money operator-(const Money &a, const Money &b) {
    long long total = ((long long)a.hrn * 100 + a.kop) - ((long long)b.hrn * 100 + b.kop);
    if (total < 0) total = 0;
    Money res;
    res.hrn = (int)(total / 100);
    res.kop = (int)(total % 100);
    return res;
}

Money operator*(const Money &a, int count) {
    long long total = ((long long)a.hrn * 100 + a.kop) * count;
    Money res;
    res.hrn = (int)(total / 100);
    res.kop = (int)(total % 100);
    return res;
}

bool operator<(const Money &a, const Money &b) {
    return ((long long)a.hrn * 100 + a.kop) < ((long long)b.hrn * 100 + b.kop);
}

ostream &operator<<(ostream &os, const Money &m) {
    os << right << setw(6) << m.hrn << "." << setfill('0') << setw(2) << m.kop << setfill(' ');
    return os;
}



struct Date {
    char date[12];
}; 

bool s_date(Date &d) {
    cout << "Дата прийому (ДД.ММ.РРРР): ";
    cin.getline(d.date, 12);
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: некоректна дата." << endl;
        return false;
    }
    if (!isValidDate(d.date)) {
        cout << "Помилка: некоректна дата." << endl;
        return false;
    }
    return true;
}

struct Client {
    char name[16];  
    char phone[11]; 
};

bool inform(Client &c_info) {
    cout << "Ім'я клієнта: ";
    cin.getline(c_info.name, 16);

    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
        return false;
    }

    size_t nameLen = strlen(c_info.name);
    if (nameLen < 1) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
        return false;
    }

    for (size_t i = 0; i < nameLen; i++) {
        char c = c_info.name[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))) {
            cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
            return false;
        }
    }

    cout << "Телефон (10 цифр): ";
    cin.getline(c_info.phone, 11);

    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
        return false;
    }

    if (strlen(c_info.phone) != 10 || c_info.phone[0] != '0') {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
        return false;
    }

    for (int i = 0; i < 10; i++) {
        if (!isdigit((unsigned char)c_info.phone[i])) {
            cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
            return false;
        }
    }

    return true;
}

union DeviceInfo { 
    int imei; 
    char serial[12]; 
    int inches; 
};

struct Order {
    int num_order;
    Client c_info;
    Date day;
    DeviceType current_dev;
    DeviceInfo serial_num;
    char problems [81];
    Money price;
    Status status;
    char name_master [24];
    int priority;
};

ostream &operator<<(ostream &os, const Order &o) {
    os << "| " << left << setw(4) << o.num_order << " | "
       << setw(15) << o.c_info.name << " | "
       << setw(10) << o.c_info.phone << " | "
       << setw(10) << o.day.date << " | ";

    switch (o.current_dev) {
        case DeviceType::PHONE:
            os << setw(9) << "PHONE" << " | "
               << right << setfill('0') << setw(6) << o.serial_num.imei
               << setfill(' ') << left << "      | ";
            break;
        case DeviceType::LAPTOP:
            os << setw(9) << "LAPTOP" << " | "
               << left << setw(11) << o.serial_num.serial << " | ";
            break;
        case DeviceType::TV:
            os << setw(9) << "TV" << " | "
               << left << setw(2) << o.serial_num.inches << " дюймів   | ";
            break;
    }

    os << setw(2) << o.priority << " | ";

    switch (o.status) {
        case Status::WAITING:
            os << setw(9) << "WAITING" << " | ";
            break;
        case Status::REPAIR:
            os << setw(9) << "REPAIR" << " | ";
            break;
        case Status::DONE:
            os << setw(9) << "DONE" << " | ";
            break;
    }

    os << o.price << " грн |";
    return os;
}

struct OrderNode {
    Order ord;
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
    char name_master [24];
    int repairs_num;
    Money money;
    Master *next;
};

struct Action {
    ActionType type;
    Action *next;
    Order order_copy;
};

void pushAction(Action *&top, ActionType type, const Order &ord) {
    Action *act = new Action;
    act->type = type;
    act->order_copy = ord;
    act->next = top;
    top = act;
}

struct RpnNode {
    long long kop;
    RpnNode *next;
};

void pushRpn(RpnNode *&top, long long kop) {
    RpnNode *node = new RpnNode;
    node->kop = kop;
    node->next = top;
    top = node;
}

bool popRpn(RpnNode *&top, long long &kop) {
    if (!top) return false;
    RpnNode *tmp = top;
    kop = tmp->kop;
    top = top->next;
    delete tmp;
    return true;
}

void clearRpn(RpnNode *&top) {
    long long dummy;
    while (popRpn(top, dummy)) {}
}

bool parseRpnNumber(const char *tok, long long &kop) {
    size_t len = strlen(tok);
    if (len == 0) return false;

    int dot = -1;
    for (size_t i = 0; i < len; i++) {
        if (tok[i] == '.') {
            if (dot != -1) return false;
            dot = (int)i;
        } else if (!isdigit((unsigned char)tok[i])) {
            return false;
        }
    }

    if (dot == 0 || dot == (int)len - 1) return false;

    size_t intLen = (dot == -1) ? len : (size_t)dot;
    size_t fracLen = (dot == -1) ? 0 : (len - (size_t)dot - 1);
    if (intLen > 6 || fracLen > 2) return false;

    long long hrn = 0;
    for (size_t i = 0; i < intLen; i++) {
        hrn = hrn * 10 + (tok[i] - '0');
    }

    long long k = 0;
    if (fracLen == 1) k = (tok[dot + 1] - '0') * 10;
    else if (fracLen == 2) k = (tok[dot + 1] - '0') * 10 + (tok[dot + 2] - '0');

    kop = hrn * 100 + k;
    return true;
}

bool evalRPN(const char *expr, Money &res) {
    const long long MAX_KOP = 10000000LL;

    char *buf = new char[strlen(expr) + 1];
    strcpy(buf, expr);

    RpnNode *top = nullptr;
    char *tok = strtok(buf, " ");

    if (!tok) {
        cout << "Помилка у виразі: порожній вираз." << endl;
        delete[] buf;
        return false;
    }

    while (tok != NULL) {
        if (strlen(tok) == 1 && (tok[0] == '+' || tok[0] == '-' || tok[0] == '*')) {
            char op = tok[0];
            long long b = 0, a = 0;

            if (!popRpn(top, b) || !popRpn(top, a)) {
                cout << "Помилка у виразі: для операції «" << op << "» бракує чисел." << endl;
                clearRpn(top);
                delete[] buf;
                return false;
            }

            long long step = 0;
            if (op == '+') {
                step = a + b;
            } else if (op == '-') {
                step = a - b;
                if (step < 0) {
                    cout << "Помилка у виразі: проміжний результат від'ємний." << endl;
                    clearRpn(top);
                    delete[] buf;
                    return false;
                }
            } else if (op == '*') {
                if (b % 100 != 0 || b < 100 || b > 10000) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100." << endl;
                    clearRpn(top);
                    delete[] buf;
                    return false;
                }
                step = a * (b / 100);
            }

            if (step > MAX_KOP) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                clearRpn(top);
                delete[] buf;
                return false;
            }

            pushRpn(top, step);
        } else {
            long long num = 0;
            if (!parseRpnNumber(tok, num)) {
                cout << "Помилка у виразі: «" << tok << "» не є числом або операцією." << endl;
                clearRpn(top);
                delete[] buf;
                return false;
            }
            if (num > MAX_KOP) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                clearRpn(top);
                delete[] buf;
                return false;
            }
            pushRpn(top, num);
        }

        tok = strtok(NULL, " ");
    }

    delete[] buf;

    int count = 0;
    for (RpnNode *p = top; p != nullptr; p = p->next) count++;

    if (count != 1) {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << count << ", а має бути одне." << endl;
        clearRpn(top);
        return false;
    }

    long long total = 0;
    popRpn(top, total);

    if (total == 0) {
        cout << "Помилка у виразі: вартість не може дорівнювати 0.00 грн." << endl;
        return false;
    }

    res.hrn = (int)(total / 100);
    res.kop = (int)(total % 100);
    return true;
}

char **splitWords(const char *text, int &count) {
    count = 0;
    char **words = new char*[23];
    char *buf = new char[strlen(text) + 1];
    strcpy(buf, text);

    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    }

    char *t = strtok(buf, " ");
    while (t != NULL && count < 23) {
        words[count] = new char[strlen(t) + 1];
        strcpy(words[count], t);
        count++;
        t = strtok(NULL, " ");
    }

    delete[] buf;
    return words;
}

void freeWords(char **&words, int &count) {
    if (!words) return;
    for (int i = 0; i < count; i++) {
        delete[] words[i];
    }
    delete[] words;
    words = nullptr;
    count = 0;
}

bool correctName(char **words, int count, int n) {
    if (count != n) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів." << endl;
        return false;
    }

    for (int i = 0; i < count; i++) {
        size_t len = strlen(words[i]);
        if (len < 1 || len > 23) {
            cout << "Помилка: кількість імен має дорівнювати " << n
                 << ", кожне ім'я з латинських літер, до 23 символів." << endl;
            return false;
        }
        for (size_t j = 0; j < len; j++) {
            char c = words[i][j];
            if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))) {
                cout << "Помилка: кількість імен має дорівнювати " << n
                     << ", кожне ім'я з латинських літер, до 23 символів." << endl;
                return false;
            }
        }
    }

    if (count >= 2) {
        for (int i = 0; i < count; i++) {
            for (int j = i + 1; j < count; j++) { 
                if (strcmp(words[i], words[j]) == 0) { 
                    cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
                    return false;
                }
            }
        }
    }

    return true;
}

void enqueue(QNode *&qHead, Order *ord) {
    QNode *qNode = new QNode;
    qNode->order = ord;
    qNode->next = nullptr;

    if (qHead == nullptr || ord->priority > qHead->order->priority) {
        qNode->next = qHead;
        qHead = qNode;
    } else {
        QNode *curr = qHead;
        while (curr->next != nullptr && curr->next->order->priority >= ord->priority) {
            curr = curr->next;
        }
        qNode->next = curr->next;
        curr->next = qNode;
    }
}

int countQueue(const QNode *qHead) {
    int count = 0;
    while (qHead != nullptr) {
        count++;
        qHead = qHead->next;
    }
    return count;
}

void addOrder(OrderList &journal, QNode *&qHead, Action *&undoTop) {
    Client c_info;
    if (!inform(c_info)) return;

    Date day;
    if (!s_date(day)) return;
    
    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    int type = 0;
    cin >> type;
    
    if (cin.fail() || type < 1 || type > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3." << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }
    cin.ignore(10000, '\n'); 

    DeviceType current_dev = static_cast<DeviceType>(type);

    DeviceInfo serial_num;
    if (current_dev == DeviceType::PHONE) {
        cout << "Останні 6 цифр IMEI: ";
        char imeiStr[8];
        cin.getline(imeiStr, 8);
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка: потрібно рівно 6 цифр." << endl;
            return;
        }
        if (strlen(imeiStr) != 6) {
            cout << "Помилка: потрібно рівно 6 цифр." << endl;
            return;
        }
        int imeiVal = 0;
        for (int i = 0; i < 6; i++) {
            if (!isdigit((unsigned char)imeiStr[i])) {
                cout << "Помилка: потрібно рівно 6 цифр." << endl;
                return;
            }
            imeiVal = imeiVal * 10 + (imeiStr[i] - '0');
        }
        serial_num.imei = imeiVal;

    } 

    else if (current_dev == DeviceType::LAPTOP) {
        cout << "Серійний номер довжиною від 1 до 11 з великих латинських літер і цифр: ";
        cin.getline(serial_num.serial, 12);
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр." << endl;
            return;
        }
        size_t infoLen = strlen(serial_num.serial);
        if (infoLen < 1 || infoLen > 11) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр." << endl;
            return;
        }
        for (size_t i = 0; i < infoLen; i++) {
            char c = serial_num.serial[i];
            if (!((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))) {
                cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр." << endl;
                return;
            }
        }
    } 
    
    else if (current_dev == DeviceType::TV) {
        cout << "Діагональ від 19 до 100 дюймів: ";
        cin >> serial_num.inches;
        if (cin.fail() || serial_num.inches < 19 || serial_num.inches > 100) {
            cout << "Помилка: діагональ має бути від 19 до 100 дюймів." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            return;
        }
        cin.ignore(10000, '\n'); 
    }

    cout << "Опис несправності: ";
    char problem[81];
    cin.getline(problem, 81); 
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: опис несправності має містити від 1 до 80 байтів." << endl;
        return;
    }
    if (strlen(problem) < 1 || strlen(problem) > 80) {
        cout << "Помилка: опис несправності має містити від 1 до 80 байтів." << endl;
        return;
    }

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    int priority = 0;
    cin >> priority;
    if (cin.fail() || priority < 1 || priority > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }
    cin.ignore(10000, '\n');

    cout << "Вартість (обернений польський запис): ";
    char expr[256];
    cin.getline(expr, 256);
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка у виразі: порожній вираз." << endl;
        return;
    }

    Money price;
    if (!evalRPN(expr, price)) {
        return;
    }

    static int order = 101;

    OrderNode *node = new OrderNode;
    node->prev = nullptr;
    node->next = nullptr;
    node->ord.c_info = c_info;
    node->ord.num_order = order;
    node->ord.day = day;
    node->ord.current_dev = current_dev;
    node->ord.serial_num = serial_num;
    strcpy(node->ord.problems, problem);
    node->ord.price = price;
    node->ord.status = Status::WAITING;
    strcpy(node->ord.name_master, "");
    node->ord.priority = priority;

    if (journal.head == nullptr) {
    journal.head = node;
    journal.tail = node;
    } else {
        journal.tail->next = node;
        node->prev = journal.tail;
        journal.tail = node;
    }
    journal.size++;

    enqueue(qHead, &node->ord);

    cout << "Замовлення №" << order << " додано: вартість " << price.hrn << "."
         << setfill('0') << setw(2) << price.kop << setfill(' ')
         << " грн, у черзі на ремонт: " << countQueue(qHead) << endl;
    
    order++;

    pushAction(undoTop, ActionType::ADD, node->ord);
    
    cout << endl;

}

void journalList(const OrderList &journal, const QNode *qHead) {
    if (journal.head == nullptr){
        cout << "Журнал замовлень порожній." << endl;
        return;
    }
    else {
        cout << "| №    | Клієнт          | Телефон    | Дата       | Тип       | Деталі      | Пр | Статус    | Вартість      |" << endl;
        OrderNode *curr = journal.head;
        while(curr != nullptr){
            cout << curr->ord << endl;
            curr = curr->next;
        }
        cout << "Замовлень у журналі: " << journal.size << ", у черзі на ремонт: " << countQueue(qHead) << endl;
        cout << endl;
    }
   
}

Order* dequeue (QNode *&qHead){
    if (qHead == nullptr){
        return nullptr;
    }
    else {
        QNode *tmp = qHead;
        Order *ord = tmp->order;
        qHead = qHead->next;
        delete tmp;
        return ord;
    }
}

void assignOrder(QNode *&qHead, Master *&currMaster){
    Order *ord = dequeue(qHead);
    if (ord == nullptr){
        cout << "Черга порожня." << endl;
        return;
    }
    else {
        ord->status = Status::REPAIR;
        strcpy(ord->name_master, currMaster->name_master);
        cout << "Замовлення № " << ord->num_order << " передано майстру " << currMaster->name_master << endl;
        cout << "Несправність: " << ord->problems << endl;
        cout << "У черзі лишилоcь: " << countQueue(qHead) << endl;
        cout << endl;
        currMaster = currMaster->next;
    }
}

void completeOrder(OrderList &journal, Master *mHead){
    int num = 0;
    if (journal.head == nullptr){
        cout << "Журнал порожній." << endl;
        return;
    }
    cout << "Номер замовлення: ";
    cin >> num;
    if (cin.fail() || num < 101){
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: некоректний номер замовлення." << endl;
        return;
    }
    cin.ignore(10000, '\n');

    OrderNode *curr = journal.head;

    while (curr != nullptr && curr->ord.num_order != num) {
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "Помилка: замовлення №" << num << " не знайдено." << endl;
        return;
    }

    if (curr->ord.status != Status::REPAIR) {
        cout << "Помилка: замовлення №" << num << " зараз не в роботі." << endl;
        return;
    }

    curr->ord.status = Status::DONE;
    Master *m = mHead;
    do {
        if (strcmp(m->name_master, curr->ord.name_master) == 0) {
            m->repairs_num++;
            m->money = m->money + curr->ord.price;
            break;
        }
        m = m->next;
    } while (m != mHead);

   cout << "Ремонт замовлення №" << num << " завершено. Майстер " << m->name_master
     << ": виконано " << m->repairs_num << ", виручка "
     << m->money.hrn << "." << setfill('0') << setw(2) << m->money.kop << setfill(' ')
     << " грн." << endl;
}

void deleteOrder(OrderList &journal, QNode *&qHead, Action *&undoTop){
    int num = 0;
    if (journal.head == nullptr){
        cout << "Журнал порожній." << endl;
        return;
    }
    cout << "Номер замовлення: ";
    cin >> num;
    if (cin.fail() || num < 101){
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: некоректний номер замовлення." << endl;
        return;
    }
    cin.ignore(10000, '\n');

    OrderNode *curr = journal.head;
    while (curr != nullptr && curr->ord.num_order != num) {
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "Помилка: замовлення №" << num << " не знайдено." << endl;
        return;
    }

    if (curr->ord.status == Status::REPAIR) {
        cout << "Помилка: не можна видалити замовлення, яке зараз в роботі." << endl;
        return;
    }

    if (curr->ord.status == Status::WAITING){
        if (qHead != nullptr && qHead->order == &curr->ord){
            QNode *tmp = qHead;
            qHead = qHead->next;
            delete tmp;
        }
        else{
            QNode *qPrev = qHead;
            while (qPrev != nullptr && qPrev->next != nullptr && qPrev->next->order != &curr->ord) {
                qPrev = qPrev->next;
            }
            if (qPrev != nullptr && qPrev->next != nullptr) {
                QNode *tmp = qPrev->next;
                qPrev->next = tmp->next;
                delete tmp;
            }
        }
    }

    if (curr->prev != nullptr){
        curr->prev->next = curr->next;
    }
    else{
        journal.head = curr->next;
    }

    if (curr->next != nullptr){
        curr->next->prev = curr->prev;
    }
    else {
        journal.tail = curr->prev;
    }

    journal.size--;

    cout << "Замовлення №" << num << " видалено. У журналі: " << journal.size << ", у черзі: " << countQueue(qHead) << endl;
    
    pushAction(undoTop, ActionType::DELETE, curr->ord);

    delete curr;
}

void undoAction(Action *&undoTop, OrderList &journal, QNode *&qHead){
    if (undoTop == nullptr){
        cout << "Немає дій для скасування." << endl;
        return;
    }

    if (undoTop->type == ActionType::ADD) {
        int num = undoTop->order_copy.num_order;

        OrderNode *curr = journal.head;
        while (curr != nullptr && curr->ord.num_order != num) {
            curr = curr->next;
        }

        if (curr == nullptr) {
            cout << "Помилка: замовлення №" << num << " не знайдено." << endl;
            return;
        }

        if (curr->ord.status != Status::WAITING) {
            cout << "Помилка: замовлення №" << num << " вже передано майстру. Скасування неможливе." << endl;
            return;
        }

        if (qHead != nullptr && qHead->order == &curr->ord) {
            QNode *tmp = qHead;
            qHead = qHead->next;
            delete tmp;
        } 
        else {
            QNode *qPrev = qHead;
            while (qPrev != nullptr && qPrev->next != nullptr && qPrev->next->order != &curr->ord) {
                qPrev = qPrev->next;
            }
            if (qPrev != nullptr && qPrev->next != nullptr) {
                QNode *tmp = qPrev->next;
                qPrev->next = tmp->next;
                delete tmp;
            }
        }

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

        journal.size--;
        cout << "Скасовано додавання замовлення №" << num << "." << endl;
        delete curr;

    }

    else if (undoTop->type == ActionType::DELETE) {
        OrderNode *node = new OrderNode;
        node->ord = undoTop->order_copy;
        node->prev = nullptr;
        node->next = nullptr;

        if (journal.head == nullptr) {
            journal.head = node;
            journal.tail = node;
        } else {
            journal.tail->next = node;
            node->prev = journal.tail;
            journal.tail = node;
        }
        journal.size++;

        if (node->ord.status == Status::WAITING) {
            enqueue(qHead, &node->ord);
        }

        cout << "Скасовано видалення замовлення №" << node->ord.num_order << "." << endl;
    }

    Action *tmp = undoTop;
    undoTop = undoTop->next;
    delete tmp;
    cout << endl;
}

void printReport(const OrderList &journal, const Master *currMaster) {
    if (journal.head == nullptr) {
        cout << "Журнал замовлень порожній." << endl;
        cout << "Виручка за завершеними ремонтами: 0.00 грн" << endl;
        cout << "Майстри, починаючи з наступного в черзі:" << endl;
        const Master *m = currMaster;
        do {
            cout << "  " << left << setw(11) << m->name_master
                 << "виконано: " << m->repairs_num
                 << ", виручка: " << m->money.hrn << "."
                 << setfill('0') << setw(2) << m->money.kop << setfill(' ')
                 << " грн" << endl;
            m = m->next;
        } while (m != currMaster);
        cout << endl;
        return;
    }

   
    const Order **arr = new const Order*[journal.size];
    Money totalEarned = {0, 0};
    int idx = 0;

    for (const OrderNode *curr = journal.head; curr != nullptr; curr = curr->next) {
        arr[idx++] = &curr->ord;
        if (curr->ord.status == Status::DONE) {
            totalEarned = totalEarned + curr->ord.price;
        }
    }


    for (int i = 0; i < journal.size - 1; i++) {
        for (int j = 0; j < journal.size - i - 1; j++) {
            if (arr[j]->price < arr[j + 1]->price) {
                const Order *tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
        }
    }


    cout << "Замовлення за вартістю:" << endl;
    for (int i = 0; i < journal.size; i++) {
        const char *st = (arr[i]->status == Status::WAITING) ? "WAITING"
                       : (arr[i]->status == Status::REPAIR)  ? "REPAIR"
                                                             : "DONE";
        cout << "  №" << arr[i]->num_order << " " << arr[i]->price << " грн  " << st << endl;
    }


    Money diff = arr[0]->price - arr[journal.size - 1]->price;
    cout << "Різниця між найдорожчим і найдешевшим: " << diff.hrn << "."
         << setfill('0') << setw(2) << diff.kop << setfill(' ') << " грн" << endl;
    cout << "Виручка за завершеними ремонтами: " << totalEarned.hrn << "."
         << setfill('0') << setw(2) << totalEarned.kop << setfill(' ') << " грн" << endl;

    delete[] arr;


    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    const Master *m = currMaster;
    do {
        cout << "  " << left << setw(11) << m->name_master
             << "виконано: " << m->repairs_num
             << ", виручка: " << m->money.hrn << "."
             << setfill('0') << setw(2) << m->money.kop << setfill(' ')
             << " грн" << endl;
        m = m->next;
    } while (m != currMaster);
    cout << endl;
}

void reverseJournal(OrderList &journal) {
    if (journal.head == nullptr) {
        cout << "Журнал замовлень порожній." << endl;
        return;
    }

    if (journal.head != journal.tail) {
        OrderNode *curr = journal.head;
        OrderNode *tmp = nullptr;

        while (curr != nullptr) {
            tmp = curr->prev;
            curr->prev = curr->next;
            curr->next = tmp;
            curr = curr->prev;
        }

        tmp = journal.head;
        journal.head = journal.tail;
        journal.tail = tmp;
    }

    cout << "Журнал розвернуто: тепер першим іде замовлення №"
         << journal.head->ord.num_order
         << ", останнім №" << journal.tail->ord.num_order << "." << endl;
    cout << endl;
}


int main() {
    int n = 0;
    char text[256];
    char **words = NULL;
    int wordCount = 0;

    cout << "Кількість майстрів (від 1 до 5): ";
    cin >> n;
    if (cin.fail() || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути від 1 до 5." << endl;
        return 1;
    }

    cin.ignore(10000, '\n');

    cout << "Імена майстрів через пробіл: ";
    cin.getline(text, 256);
    if (cin.fail()) {
        cout << "Помилка: занадто довгий рядок імен." << endl;
        return 1;
    }

    words = splitWords(text, wordCount);

    if (!correctName(words, wordCount, n)) {
        freeWords(words, wordCount); 
        return 1;
    }

    Master *mHead = nullptr;
    Master *mTail = nullptr;
    
    for ( int i = 0; i < n; i++){
        Master *node = new Master;
        strcpy(node->name_master, words[i]);
        node->repairs_num = 0;
        node->money = {0, 0};
        node->next = nullptr;
        

        if ( mHead == nullptr){
            mHead = node;
            mTail = node;
        }
        else {
            mTail->next = node;
            mTail = node;
        }        
    }

    if (mTail != nullptr) {
        mTail->next = mHead;
    }

    Master *currMaster = mHead;

    OrderList journal = {nullptr, nullptr, 0};
    QNode *qHead = nullptr;
    Action *undoTop = nullptr;
    
    cout << endl;
    int choice = -1;
    do {
        cout << "1 - Додати замовлення" << endl;
        cout << "2 - Журнал замовлень" << endl;
        cout << "3 - Видати замовлення майстру" << endl;
        cout << "4 - Завершити ремонт" << endl;
        cout << "5 - Видалити замовлення" << endl;
        cout << "6 - Скасувати останню дію" << endl;
        cout << "7 - Звіт" << endl;
        cout << "8 - Розвернути журнал" << endl;
        cout << "0 - Вийти" << endl;
        cout << "> ";
        cin >> choice;
        if (cin.fail()) {
            if (cin.eof()) break;
            cout << "Помилка: введіть номер пункту меню." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            choice = -1;
            continue;
        }
        if (choice < 0 || choice > 8) {
            cout << "Помилка: пункту " << choice << " немає в меню." << endl;
            cin.ignore(10000, '\n');
            choice = -1;
            continue;
        }
        cout << endl;
        cin.ignore(10000, '\n');

        cout << "Ваш вибір: " << choice << endl;

        switch (choice) {
            case 0:
                cout << endl;
                break;

            case 1:
                addOrder(journal, qHead, undoTop);
                break;
            
            case 2:
                
                journalList(journal, qHead);
                break;
            
            case 3:
                assignOrder(qHead, currMaster);
                break;    

            case 4: 
                completeOrder(journal, mHead); 
                break;
            
            case 5: 
                deleteOrder(journal, qHead, undoTop); 
                break;

            case 6: 
                undoAction(undoTop, journal, qHead); 
                break;
                
            case 7: 
                printReport(journal, currMaster); 
                break;

            case 8:
                reverseJournal(journal);
                break;

            default:
                break;
        }
    } while (choice != 0);

    freeWords(words, wordCount);

    // Звільнення вузлів
    while (journal.head != nullptr) {
    OrderNode *tmp = journal.head;      
    journal.head = journal.head->next;  
    delete tmp;                        
    }
    journal.tail = nullptr;
    journal.size = 0;

    // Очищення черги
    while (qHead != nullptr) {
        QNode *tmp = qHead;
        qHead = qHead->next;
        delete tmp;
    }

    // Очищення стека скасування дій
    while (undoTop != nullptr) {
        Action *tmp = undoTop;
        undoTop = undoTop->next;
        delete tmp;
    }

    // Очищення кільця майстрів
    if (mTail != nullptr) {
        mTail->next = nullptr; // розриваємо кільце, щоб цикл зупинився на nullptr
    }
    while (mHead != nullptr) {
        Master *tmp = mHead;
        mHead = mHead->next;
        delete tmp;
    }

    return 0;
}