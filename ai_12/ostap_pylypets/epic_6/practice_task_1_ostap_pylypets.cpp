/*Practice Task
Остап Пилииець ШІ-12*/

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionType { ADD, REMOVE };
enum class LineResult { OK, TOO_LONG, END };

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
    char masterName[24];
};

struct OrderNode {
    Order order;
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
    int completed;
    Money revenue;
    Master *next;
};

struct Action {
    ActionType type;
    Order order;
    Action *next;
};

struct MoneyNode {
    Money value;
    MoneyNode *next;
};
Money operator+(const Money &a, const Money &b) {
    long long total = (100LL * a.hrn + a.kop) + (100LL * b.hrn + b.kop);
    return Money{static_cast<int>(total / 100), static_cast<int>(total % 100)};
}

Money operator-(const Money &a, const Money &b) {
    long long total = (100LL * a.hrn + a.kop) - (100LL * b.hrn + b.kop);
    return Money{static_cast<int>(total / 100), static_cast<int>(total % 100)};
}

Money operator*(const Money &a, int mult) {
    long long total = (100LL * a.hrn + a.kop) * mult;
    return Money{static_cast<int>(total / 100), static_cast<int>(total % 100)};
}

bool operator<(const Money &a, const Money &b) {
    return (100LL * a.hrn + a.kop) < (100LL * b.hrn + b.kop);
}

ostream &operator<<(ostream &os, const Money &m) { 
    char prevFill = os.fill();
    os << m.hrn << '.' << setw(2) << setfill('0') << m.kop;
    os.fill(prevFill);
    return os;
}
void printMenu() {
    cout << "\n1. Додати замовлення\n"
         << "2. Журнал замовлень\n"
         << "3. Видати замовлення майстру\n"
         << "4. Завершити ремонт\n"
         << "5. Видалити замовлення\n"
         << "6. Скасувати останню дію\n"
         << "7. Звіт\n"
         << "8. Розвернути журнал\n"
         << "0. Вийти\n"
         << "Ваш вибір: ";
}
ostream &operator<<(ostream &os, const Order &o) {
    const char *type = "";
    char details[32] = {};

    switch (o.type) {
        case DeviceType::PHONE:
            type = "PHONE";
            snprintf(details, sizeof details, "IMEI %06d", o.info.imei);
            break;
        case DeviceType::LAPTOP:
            type = "LAPTOP";
            snprintf(details, sizeof details, "SN %s", o.info.serial);
            break;
        case DeviceType::TV:
            type = "TV";
            snprintf(details, sizeof details, "%d inch", o.info.inches);
            break;
    }

    const char *status = "";
    switch (o.status) {
        case Status::WAITING: status = "WAITING"; break;
        case Status::REPAIR:  status = "REPAIR";  break;
        case Status::DONE:    status = "DONE";    break;
    }

    char date[32];
    snprintf(date, sizeof date, "%02d.%02d.%04d",
             o.date.day, o.date.month, o.date.year);

    char price[32];
    snprintf(price, sizeof price, "%d.%02d", o.price.hrn, o.price.kop);

    ios::fmtflags oldFlags = os.flags();
    char oldFill = os.fill(' ');

    os << "| " << right << setw(10) << o.id
       << " | " << left << setw(15) << o.client.name
       << " | " << setw(10) << o.client.phone
       << " | " << setw(10) << date
       << " | " << setw(6) << type
       << " | " << setw(14) << details
       << " | " << right << setw(2) << o.priority
       << " | " << left << setw(7) << status
       << " | " << right << setw(9) << price << " |";

    os.flags(oldFlags);
    os.fill(oldFill);
    return os;
}


LineResult readLine(char *line, int capacity){
    cin.getline(line, capacity);
    if ((cin.eof() && cin.gcount() == 0) || cin.bad()) {
        return LineResult::END;
    }
    if(cin.fail()){
        cin.clear();
        int ch;
        while((ch = cin.get()) != '\n' && ch != EOF){

        } 
        return LineResult::TOO_LONG;
    } 
    return LineResult::OK;
    
}
bool parseInt(const char* line, int &value){
    long long temp = 0;
    if (line == nullptr || line[0] == '\0') {
        return false;
    }
    for(int i = 0; line[i] != '\0'; i++){
        if(!isdigit(static_cast<unsigned char>(line[i]))) return false;
        int digit = line[i] - '0';
        temp = temp * 10 +digit;
        if (temp > 2147483647LL) return false;
    }
    value = static_cast<int>(temp);
    return true;
}
bool readMasters(Master *&nextMaster){ 
    int n;
    char line[256];
    cout << "Введіть кількість майстрів (від 1 до 5) ";
    if (readLine(line, sizeof(line)) != LineResult::OK || !parseInt(line, n) || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5.\n";
        return false;}
    cout<< "Імена майстрів через пробіл: ";
    if (readLine(line, sizeof(line)) != LineResult::OK) {
        cout << "Помилка: некоректний рядок з іменами майстрів.\n";
        return false;}
    char names[5][24]{};
    int count = 0;
    int i = 0;
    while(line[i] != '\0'){
        while(line[i] == ' '){
            i++;
        }
        if (line[i] == '\0') break;
        if (count >= 5) {
            cout << "Помилка: кількість імен має дорівнювати " << n
                 << ", кожне ім'я з латинських літер, до 23 символів.\n";
            return false;
        }
        int len = 0;
        while (line[i] != '\0' && line[i] != ' ') {
            unsigned char ch = static_cast<unsigned char>(line[i]);
            if (!isalpha(ch) || len >= 23) {
                cout << "Помилка: кількість імен має дорівнювати " << n
                     << ", кожне ім'я з латинських літер, до 23 символів.\n";
                return false;
            }
            names[count][len++] = line[i++];
        }
        names[count][len] = '\0';
        count++;
        }
        if (count != n) {
            cout << "Помилка: кількість імен має дорівнювати " << n
            << ", кожне ім'я з латинських літер, до 23 символів.\n";
            return false;
        }
        for (int a = 0; a < n; a++) {
            for (int b = a + 1; b < n; b++) {
                if (strcmp(names[a], names[b]) == 0) {
                    cout << "Помилка: імена майстрів не повинні повторюватися.\n";
                    return false;
                }
            }
        }
        Master *first = nullptr;
        Master *last = nullptr;
        for (int k = 0; k < n; k++) {
            Master *node = new Master{};
            strcpy(node->name, names[k]);
            node->completed = 0;
            node->revenue = Money{0, 0};
            node->next = nullptr;

            if (first == nullptr) {
                first = node;
            } else {
                last->next = node;
            }
            last = node;
        }

        last->next = first; 
        nextMaster = first;
        return true;
}
bool readClient(Client &client){
    char buf[64];
    cout << "Ім'я клієнта: ";
    if (readLine(buf, sizeof(buf)) != LineResult::OK) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return false;
    }
    int len = static_cast<int>(strlen(buf));
    if (len < 1 || len > 15) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return false;
    }
    for (int i = 0; i < len; i++) {
        if (!isalpha(static_cast<unsigned char>(buf[i]))) {
            cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
            return false;
        }
    }
    strcpy(client.name, buf);
    cout << "Телефон (10 цифр): ";
    if (readLine(buf, sizeof(buf)) != LineResult::OK || strlen(buf) != 10 || buf[0] != '0') {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return false;}
    for (int i = 0; i < 10; i++) {
        if (!isdigit(static_cast<unsigned char>(buf[i]))) {
            cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
            return false;
        }
    }
    strcpy(client.phone, buf);
    return true;
}
bool parseDate(const char *line, Date &date){
    if(strlen(line) != 10 || line[2] != '.' || line[5] != '.') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit(static_cast<unsigned char>(line[i])))return false;

    }
    int d = (line[0] - '0') * 10 + (line[1] - '0');
    int m = (line[3] - '0') * 10 + (line[4] - '0');
    int y = (line[6] - '0') * 1000 + (line[7] - '0') * 100 +
            (line[8] - '0') * 10 + (line[9] - '0');
    if (y < 2000 || y > 2099 || m < 1 || m > 12)return false;
    int daysInMonth[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool isLeap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    if (isLeap) daysInMonth[2] = 29;
    if (d < 1 || d > daysInMonth[m]) return false;
    date.day = d;
    date.month = m;
    date.year = y;
    return true;
}
bool readDevice(DeviceType &type, DeviceInfo &info){
    char buf[64];
    int typeInt = 0;
    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    if (readLine(buf, sizeof(buf)) != LineResult::OK || !parseInt(buf, typeInt) || typeInt < 1 || typeInt > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";
        return false;
    }
    type = static_cast<DeviceType>(typeInt);
    switch (type) {
        case DeviceType::PHONE: {
            cout << "Останні 6 цифр IMEI: ";
            if (readLine(buf, sizeof(buf)) != LineResult::OK || strlen(buf) != 6) {
                cout << "Помилка: потрібно рівно 6 цифр.\n";
                return false;
            }
            for (int i = 0; i < 6; i++) {
                if (!isdigit(static_cast<unsigned char>(buf[i]))) {
                    cout << "Помилка: потрібно рівно 6 цифр.\n";
                    return false;
                }
            }
            int imei = 0;
            parseInt(buf, imei);
            info.imei = imei;
            break;
        }
        case DeviceType::LAPTOP: {
            cout << "Серійний номер (до 11 великих літер і цифр): ";
            if (readLine(buf, sizeof(buf)) != LineResult::OK) {
                cout << "Помилка: серійний номер має містити від 1 до 11 великих літер або цифр.\n";
                return false;
            }
            int len = static_cast<int>(strlen(buf));
            if (len < 1 || len > 11) {
                cout << "Помилка: серійний номер має містити від 1 до 11 великих літер або цифр.\n";
                return false;
            }
            for (int i = 0; i < len; i++) {
                unsigned char ch = static_cast<unsigned char>(buf[i]);
                if (!isupper(ch) && !isdigit(ch)) {
                    cout << "Помилка: серійний номер має містити від 1 до 11 великих літер або цифр.\n";
                    return false;
                }
            }
            info.serial[0] = '\0';
            strcpy(info.serial, buf);
            break;
        }
        case DeviceType::TV: {
            cout << "Діагональ екрана (19..100 дюймів): ";
            int inches = 0;
            if (readLine(buf, sizeof(buf)) != LineResult::OK || !parseInt(buf, inches) || inches < 19 || inches > 100) {
                cout << "Помилка: діагональ має бути цілим числом від 19 до 100.\n";
                return false;
            }
            info.inches = inches;
            break;
        }
        default: 
            return false;
    }
    return true;
}



void clearQueue(QNode *&qHead) {
    while (qHead != nullptr) {
        QNode *node = qHead;
        qHead = node->next;
        delete node;
    }
}

void clearActions(Action *&actionTop) {
    while (actionTop != nullptr) {
        Action *node = actionTop;
        actionTop = node->next;
        delete node;
    }
}

void clearList(OrderList &list) {
    while (list.head != nullptr) {
        OrderNode *node = list.head;
        list.head = node->next;
        delete node;
    }

    list.tail = nullptr;
    list.size = 0;
}

void clearMasters(Master *&nextMaster) {
    if (nextMaster == nullptr) {
        return;
    }

    // Знаходимо вузол перед nextMaster і розриваємо кільце.
    Master *last = nextMaster;
    while (last->next != nextMaster) {
        last = last->next;
    }
    last->next = nullptr;

    while (nextMaster != nullptr) {
        Master *node = nextMaster;
        nextMaster = node->next;
        delete node;
    }
}

void exitProgram(OrderList &list, QNode *&qHead,Action *&actionTop, Master *&nextMaster) {
    clearQueue(qHead);
    clearActions(actionTop);
    clearList(list);
    clearMasters(nextMaster);
}
void pushMoney(MoneyNode *&top, const Money &value) {
    top = new MoneyNode{value, top};
}

bool popMoney(MoneyNode *&top, Money &value) {
    if (top == nullptr) {
        return false;
    }
    MoneyNode *node = top;
    value = node->value;
    top = node->next;
    delete node;
    return true;
}

void clearMoneyStack(MoneyNode *&top) {
    Money value{};
    while (popMoney(top, value)) {
    }
}


bool parseMoney(const char *token, size_t length, Money &value) {
    Money result{};
    size_t i = 0;
    while (i < length && token[i] >= '0' && token[i] <= '9') {
        if (i == 6) {
            return false;
        }
        result.hrn = result.hrn * 10 + (token[i] - '0');
        ++i;
    }

    if (i == 0) {
        return false;
    }
    if (i < length) {
        size_t digitsAfterDot = length - i - 1;
        if (token[i] != '.' || digitsAfterDot < 1 || digitsAfterDot > 2) {
            return false;
        }
        for (++i; i < length; ++i) {
            if (token[i] < '0' || token[i] > '9') {
                return false;
            }
            result.kop = result.kop * 10 + (token[i] - '0');
        }
        if (digitsAfterDot == 1) {
            result.kop *= 10;
        }
    }

    value = result;
    return true;
}

bool evalRPN(const char *expr, Money &res) {
    MoneyNode *top = nullptr;
    const Money zero{0, 0};
    const Money limit{100000, 0};
    size_t count = 0;

    auto fail = [&top](const char *message) { //переглянути
        cout << "Помилка у виразі: " << message << '\n';
        clearMoneyStack(top);
        return false;
    };

    while (*expr != '\0') {
        if (isspace(static_cast<unsigned char>(*expr))) {
            ++expr;
            continue;
        }

        const char *token = expr;
        while (*expr != '\0' && !isspace(static_cast<unsigned char>(*expr))) {
            ++expr;
        }

        size_t length = expr - token;
        char op = token[0];
        Money value{};

        if (length == 1 && (op == '+' || op == '-' || op == '*')) {
            Money right{}, left{};
            if (!popMoney(top, right) || !popMoney(top, left)) {
                cout << "Помилка у виразі: для операції «" << op
                     << "» бракує чисел.\n";
                clearMoneyStack(top);
                return false;
            }
            count -= 2;

            if (op == '+') {
                value = left + right;
            } else if (op == '-') {
                value = left - right;
            } else {
                if (right.kop != 0 || right.hrn < 1 || right.hrn > 100) {
                    return fail("множник має бути цілим числом від 1 до 100.");
                }
                value = left * right.hrn;
            }
        } else if (!parseMoney(token, length, value)) {
            cout << "Помилка у виразі: «";
            cout.write(token, length);
            cout << "» не є числом або операцією.\n";
            clearMoneyStack(top);
            return false;
        }

        if (value < zero) {
            return fail("проміжний результат від'ємний.");
        }
        if (limit < value) {
            return fail("сума перевищує 100000.00 грн.");
        }
        pushMoney(top, value);
        ++count;
    }

    if (count == 0) {
        return fail("порожній вираз.");
    }
    if (count != 1) {
        cout << "Помилка у виразі: у стеку залишилось чисел: "
             << count << ", а має бути одне.\n";
        clearMoneyStack(top);
        return false;
    }

    Money value{};
    popMoney(top, value);
    if (!(zero < value)) {
        return fail("кінцевий результат має бути більшим за 0.00 грн.");
    }
    res = value;
    return true;
}

bool readPrice(Money &price) {
    cout << "Вартість (обернений польський запис): ";

    size_t capacity = 128;
    size_t length = 0;
    char *expr = new char[capacity];

    while (true) {
        cin.getline(expr + length, capacity - length);
        if (cin.bad() || (cin.eof() && cin.fail())) {
            delete[] expr;
            return false;
        }
        if (!cin.fail()) {
            break;
        }

        length += cin.gcount();
        cin.clear();
        capacity *= 2;

        char *larger = new char[capacity];
        memcpy(larger, expr, length);
        delete[] expr;
        expr = larger;
    }

    bool ok = evalRPN(expr, price);
    delete[] expr;
    return ok;
}
OrderNode *appendOrder(OrderList &list, const Order &o) {
    OrderNode *node = new OrderNode{o, list.tail, nullptr};
    if (list.tail == nullptr) {
        list.head = node;
    } else {
        list.tail->next = node;
    }
    list.tail = node;
    ++list.size;
    return node;
}

void enqueue(QNode *&qHead, Order *order) {
    QNode *prev = nullptr;
    QNode *current = qHead;

    while (current != nullptr && current->order->priority >= order->priority) {
        prev = current;
        current = current->next;
    }

    QNode *node = new QNode{order, current};
    if (prev == nullptr) {
        qHead = node;
    } else {
        prev->next = node;
    }
}

void pushAction(Action *&actionTop, ActionType type, const Order &o) {
    actionTop = new Action{type, o, actionTop};
}

int queueSize(const QNode *qHead) {
    int count = 0;
    for (const QNode *node = qHead; node != nullptr; node = node->next) {
        ++count;
    }
    return count;
}
void showJournal(const OrderList &list, const QNode *qHead) {
    if (list.head == nullptr) {
        cout << "Журнал замовлень порожній.\n";
        return;
    }

    const char *border =
        "+------------+-----------------+------------+------------+"
        "--------+----------------+----+---------+-----------+";

    cout << border << '\n'
         << "| №          | Клієнт          | Телефон    | Дата       | "
            "Тип    | Деталі         | Пр | Статус  | Вартість  |\n"
         << border << '\n';

    for (const OrderNode *node = list.head; node != nullptr; node = node->next) {
        cout << node->order << '\n';
    }

    cout << border << '\n'
         << "Усього замовлень: " << list.size
         << ", у черзі на ремонт: " << queueSize(qHead) << '\n';
}
void addOrder(OrderList &list, QNode *&qHead, Action *&actionTop, int &nextId) {
    Order o{};
    char line[64];

    if (!readClient(o.client)) {
        return;
    }

    cout << "Дата прийому (дд.мм.рррр): ";
    if (readLine(line, sizeof line) != LineResult::OK || !parseDate(line, o.date)) {
        cout << "Помилка: введіть коректну дату у форматі дд.мм.рррр.\n";
        return;
    }

    if (!readDevice(o.type, o.info)) {
        return;
    }

    cout << "Опис несправності: ";
    if (readLine(o.problem, sizeof o.problem) != LineResult::OK ||
        o.problem[0] == '\0') {
        cout << "Помилка: опис має містити від 1 до 80 байтів.\n";
        return;
    }

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if (readLine(line, sizeof line) != LineResult::OK ||
        !parseInt(line, o.priority) || o.priority < 1 || o.priority > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return;
    }

    if (!readPrice(o.price)) {
        return;
    }

    o.id = nextId;
    o.status = Status::WAITING;
    OrderNode *node = appendOrder(list, o);
    enqueue(qHead, &node->order);
    pushAction(actionTop, ActionType::ADD, o);
    ++nextId;

    cout << "Замовлення №" << o.id << " додано: вартість " << o.price
         << " грн, у черзі на ремонт: " << queueSize(qHead) << ".\n";
}

Order *dequeue(QNode *&qHead) {
    if (qHead == nullptr) {
        return nullptr;
    }

    QNode *node = qHead;
    Order *order = node->order;
    qHead = node->next;
    delete node;
    return order;
}

void assignOrder(QNode *&qHead, Master *&nextMaster) {
    Order *order = dequeue(qHead);
    if (order == nullptr) {
        cout << "Черга на ремонт порожня.\n";
        return;
    }

    order->status = Status::REPAIR;
    strcpy(order->masterName, nextMaster->name);
    nextMaster = nextMaster->next;

    cout << "Замовлення №" << order->id
         << " (пріоритет " << order->priority << ") передано майстру "
         << order->masterName << ".\n"
         << "Несправність: " << order->problem << '\n'
         << "У черзі залишилось: " << queueSize(qHead) << '\n';
}
bool readId(int &id) {
    char line[64];
    cout << "Номер замовлення: ";

    if (readLine(line, sizeof line) != LineResult::OK || !parseInt(line, id)) {
        cout << "Помилка: введіть цілий номер замовлення.\n";
        return false;
    }
    return true;
}

OrderNode *findById(const OrderList &list, int id) {
    for (OrderNode *node = list.head; node != nullptr; node = node->next) {
        if (node->order.id == id) {
            return node;
        }
    }
    return nullptr;
}

Master *findMaster(Master *nextMaster, const char *name) {
    if (nextMaster == nullptr) {
        return nullptr;
    }

    Master *master = nextMaster;
    do {
        if (strcmp(master->name, name) == 0) {
            return master;
        }
        master = master->next;
    } while (master != nextMaster);

    return nullptr;
}

void finishRepair(const OrderList &list, Master *nextMaster) {
    int id;
    if (!readId(id)) {
        return;
    }

    OrderNode *node = findById(list, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }

    Order &order = node->order;
    if (order.status == Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру.\n";
        return;
    }
    if (order.status == Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено.\n";
        return;
    }

    Master *master = findMaster(nextMaster, order.masterName);
    if (master == nullptr) {
        cout << "Майстра " << order.masterName << " не знайдено.\n";
        return;
    }

    order.status = Status::DONE;
    ++master->completed;
    master->revenue = master->revenue + order.price;

    cout << "Ремонт замовлення №" << id << " завершено. Майстер "
         << master->name << ": виконано " << master->completed
         << ", виручка " << master->revenue << " грн.\n";
}
void removeFromQueue(QNode *&qHead, const Order *order) {
    QNode **link = &qHead;
    while (*link != nullptr && (*link)->order != order) {
        link = &(*link)->next;
    }
    if (*link != nullptr) {
        QNode *node = *link;
        *link = node->next;
        delete node;
    }
}

void eraseOrderNode(OrderList &list, OrderNode *node) {
    if (node->prev != nullptr) {
        node->prev->next = node->next;
    } else {
        list.head = node->next;
    }

    if (node->next != nullptr) {
        node->next->prev = node->prev;
    } else {
        list.tail = node->prev;
    }

    delete node;
    --list.size;
}

bool popAction(Action *&actionTop, ActionType &type, Order &o) {
    if (actionTop == nullptr) {
        return false;
    }

    Action *node = actionTop;
    type = node->type;
    o = node->order;
    actionTop = node->next;
    delete node;
    return true;
}

void deleteOrder(OrderList &list, QNode *&qHead, Action *&actionTop) {
    int id;
    if (!readId(id)) {
        return;
    }

    OrderNode *node = findById(list, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    if (node->order.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return;
    }

    pushAction(actionTop, ActionType::REMOVE, node->order);
    removeFromQueue(qHead, &node->order);
    eraseOrderNode(list, node);

    cout << "Замовлення №" << id << " видалено. У журналі: "
         << list.size << ", у черзі: " << queueSize(qHead) << ".\n";
}

void undoAction(OrderList &list, QNode *&qHead, Action *&actionTop) {
    ActionType type;
    Order o{};
    if (!popAction(actionTop, type, o)) {
        cout << "Немає дій для скасування.\n";
        return;
    }

    if (type == ActionType::REMOVE) {
        OrderNode *node = appendOrder(list, o);
        enqueue(qHead, &node->order);
        cout << "Скасовано видалення замовлення №" << o.id
             << ": його повернуто в кінець журналу і в чергу.\n";
        return;
    }

    OrderNode *node = findById(list, o.id);
    if (node == nullptr) {
        cout << "Замовлення №" << o.id << " не знайдено.\n";
        return;
    }
    if (node->order.status != Status::WAITING) {
        cout << "Додавання замовлення №" << o.id
             << " скасувати неможливо: його вже передано майстру.\n";
        return;
    }

    removeFromQueue(qHead, &node->order);
    eraseOrderNode(list, node);
    cout << "Скасовано додавання замовлення №" << o.id << ".\n";
}

Money revenue(const OrderNode *p) {
    if (p == nullptr) {
        return Money{0, 0};
    }

    Money total = revenue(p->next);
    if (p->order.status == Status::DONE) {
        total = total + p->order.price;
    }
    return total;
}

void sortByPrice(Order **orders, int size) {
    for (int i = 1; i < size; ++i) {
        Order *order = orders[i];
        int j = i;

        while (j > 0) {
            const Order *prev = orders[j - 1];
            if (order->price < prev->price ||
                (!(prev->price < order->price) && prev->id < order->id)) {
                break;
            }
            orders[j] = orders[j - 1];
            --j;
        }
        orders[j] = order;
    }
}

void showReport(const OrderList &list, const Master *nextMaster) {
    if (list.head == nullptr) {
        cout << "Журнал замовлень порожній.\n";
    } else {
        Order **orders = new Order*[list.size];
        int i = 0;
        for (OrderNode *node = list.head; node != nullptr; node = node->next) {
            orders[i++] = &node->order;
        }

        sortByPrice(orders, list.size);
        cout << "Замовлення за вартістю:\n";
        for (i = 0; i < list.size; ++i) {
            const Order &o = *orders[i];
            const char *status = "WAITING";
            if (o.status == Status::REPAIR) {
                status = "REPAIR";
            } else if (o.status == Status::DONE) {
                status = "DONE";
            }
            cout << "  №" << o.id << "    " << o.price << " грн  " << status << '\n';
        }

        cout << "Різниця між найдорожчим і найдешевшим: "
             << orders[0]->price - orders[list.size - 1]->price << " грн\n";
        delete[] orders;
    }

    cout << "Виручка за завершеними ремонтами: " << revenue(list.head) << " грн\n";

    if (nextMaster != nullptr) {
        cout << "Майстри, починаючи з наступного в черзі:\n";
        const Master *p = nextMaster;
        do {
            cout << "  " << p->name << "    виконано: " << p->completed
                 << ", виручка: " << p->revenue << " грн\n";
            p = p->next;
        } while (p != nextMaster);
    }
}
void reverseList(OrderList &list) {
    OrderNode *node = list.head;
    while (node != nullptr) {
        OrderNode *next = node->next;
        node->next = node->prev;
        node->prev = next;
        node = next;
    }

    OrderNode *oldHead = list.head;
    list.head = list.tail;
    list.tail = oldHead;
}

void reverseJournal(OrderList &list) {
    if (list.head == nullptr) {
        cout << "Журнал порожній.\n";
        return;
    }

    reverseList(list);
    cout << "Журнал розвернуто: тепер першим іде замовлення №"
         << list.head->order.id << ", останнім №" << list.tail->order.id << ".\n";
}
int main() {
    OrderList list{};
    QNode *qHead = nullptr;
    Master *nextMaster = nullptr;
    Action *actionTop = nullptr;
    int nextId = 101;

    if (!readMasters(nextMaster)) {
        exitProgram(list, qHead, actionTop, nextMaster);
        return 0;
    }

    int choice = -1;
    do {
        printMenu();

        char line[64];
        LineResult result = readLine(line, sizeof line);
        if (result == LineResult::END) {
            break;
        }
        if (result == LineResult::TOO_LONG || !parseInt(line, choice)) {
            cout << "Помилка: введіть номер пункту меню.\n";
            continue;
        }

        switch (choice) {
            case 1:
                addOrder(list, qHead, actionTop, nextId);
                break;
            case 2:
                showJournal(list, qHead);
                break;
            case 3:
                assignOrder(qHead, nextMaster);
                break;
            case 4:
                finishRepair(list, nextMaster);
                break;
            case 5:
                deleteOrder(list, qHead, actionTop);
                break;
            case 6:
                undoAction(list, qHead, actionTop);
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
    } while (choice != 0 && !cin.eof() && !cin.bad());

    exitProgram(list, qHead, actionTop, nextMaster);
    return 0;
}