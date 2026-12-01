#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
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
long long cents(const Money& m) {
    return (long long)m.hrn*100+m.kop;
}
Money makeMoney(long long n) {
    Money m;
    m.hrn = n/100;
    m.kop = n%100;
    return m;
}
Money operator+(const Money& a, const Money& b) {
    return makeMoney(cents(a)+cents(b));
}
Money operator-(const Money& a, const Money& b) {
    return makeMoney(cents(a)-cents(b));
}
Money operator*(const Money& a, int n) {
    return makeMoney(cents(a)*n);
}
bool operator<(const Money& a, const Money& b) {
    return cents(a)<cents(b);
}
ostream& operator<<(ostream& out, const Money& m) {
    out << m.hrn << '.';
    if (m.kop<10) {
        out << '0';
    }
    out << m.kop;
    return out;
}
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
    OrderNode* prev;
    OrderNode* next;
};
struct OrderList {
    OrderNode* head;
    OrderNode* tail;
    int size;
};
struct QNode {
    Order* order;
    QNode* next;
};
struct Master {
    char name[24];
    int count;
    Money money;
    Master* next;
};
struct Action {
    ActionType type;
    Order order;
    Action* next;
};
struct NumNode {
    Money data;
    NumNode* next;
};
bool read(char* text, int size) {
    cin.getline(text, size);
    if (!cin.fail()) {
        return true;
    }
    if (!cin.eof() && !cin.bad()) {
        cin.clear();
        char c;
        while (cin.get(c) && c != '\n') {
        }
    }
    return false;
}
char* readLong() {
    int size = 256;
    int len = 0;
    char* text = new char[size];
    text[0] = '\0';
    while (true) {
        cin.getline(text+len, size-len);
        if (!cin.fail() || cin.eof() || cin.bad()) {
            return text;
        }
        cin.clear();
        len = strlen(text);
        size *= 2;
        char* next = new char[size];
        strcpy(next, text);
        delete[] text;
        text = next;
    }
}
bool digit(char c) {
    return c >= '0' && c <= '9';
}
bool digits(const char* s, int n) {
    if ((int)strlen(s) != n) {
        return false;
    }
    for (int i = 0; i<n; i++) {
        if (!digit(s[i])) {
            return false;
        }
    }
    return true;
}
bool nameOK(const char* s, int max) {
    int n = strlen(s);
    if (n<1 || n>max) {
        return false;
    }
    for (int i = 0; i<n; i++) {
        if (!(s[i] >= 'A' && s[i] <= 'Z') && !(s[i] >= 'a' && s[i] <= 'z')) {
            return false;
        }
    }
    return true;
}
bool toInt(const char* s, int& value) {
    int i = 0;
    int sign = 1;
    if (s[i] == '-' || s[i] == '+') {
        if (s[i] == '-') {
            sign = -1;
        }
        i++;
    }
    if (!digit(s[i])) {
        return false;
    }
    long long n = 0;
    long long limit = 2147483647;
    if (sign == -1) {
        limit++;
    }
    while (s[i]) {
        if (!digit(s[i])) {
            return false;
        }
        n = n*10+s[i]-'0';
        if (n>limit) {
            return false;
        }
        i++;
    }
    value = n*sign;
    return true;
}
bool readInt(int& n) {
    char text[256];
    return read(text, 256) && toInt(text, n);
}
bool dateOK(const char* s, Date& d) {
    if (strlen(s) != 10 || s[2] != '.' || s[5] != '.') {
        return false;
    }
    for (int i = 0; i<10; i++) {
        if (i != 2 && i != 5 && !digit(s[i])) {
            return false;
        }
    }
    d.day = (s[0]-'0')*10+s[1]-'0';
    d.month = (s[3]-'0')*10+s[4]-'0';
    d.year = (s[6]-'0')*1000+(s[7]-'0')*100+(s[8]-'0')*10+s[9]-'0';
    if (d.year<2000 || d.year>2099 || d.month<1 || d.month>12) {
        return false;
    }
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (d.year%4 == 0) {
        days[1] = 29;
    }
    return d.day >= 1 && d.day <= days[d.month-1];
}
bool serialOK(const char* s) {
    int n = strlen(s);
    if (n<1 || n>11) {
        return false;
    }
    for (int i = 0; i<n; i++) {
        if (!digit(s[i]) && !(s[i] >= 'A' && s[i] <= 'Z')) {
            return false;
        }
    }
    return true;
}
bool parseMoney(const char* s, Money& m) {
    int i = 0;
    int hrn = 0;
    int kop = 0;
    while (digit(s[i])) {
        if (i == 6) {
            return false;
        }
        hrn = hrn*10+s[i]-'0';
        i++;
    }
    if (i == 0) {
        return false;
    }
    if (s[i] == '.') {
        i++;
        int n = 0;
        while (digit(s[i])) {
            if (n == 2) {
                return false;
            }
            kop = kop*10+s[i]-'0';
            n++;
            i++;
        }
        if (n == 0) {
            return false;
        }
        if (n == 1) {
            kop *= 10;
        }
    }
    if (s[i] != '\0') {
        return false;
    }
    m.hrn = hrn;
    m.kop = kop;
    return true;
}
void pushNum(NumNode*& top, const Money& m) {
    NumNode* node = new NumNode;
    node->data = m;
    node->next = top;
    top = node;
}
Money popNum(NumNode*& top) {
    NumNode* node = top;
    Money m = node->data;
    top = node->next;
    delete node;
    return m;
}
void clearNums(NumNode*& top) {
    while (top) {
        popNum(top);
    }
}
bool evalRPN(const char* expr, Money& res) {
    NumNode* top = nullptr;
    int count = 0;
    char* copy = new char[strlen(expr)+1];
    strcpy(copy, expr);
    char* token = strtok(copy, " \t");
    const char* error = nullptr;
    Money limit = {100000, 0};
    Money zero = {0, 0};
    if (!token) {
        error = "empty expression.";
    }
    while (token && !error) {
        Money m;
        if (parseMoney(token, m)) {
            if (limit<m) {
                error = "amount exceeds 100000.00 UAH.";
            }
            else {
                pushNum(top, m);
                count++;
            }
        }
        else if (strlen(token) == 1 && (token[0] == '+' || token[0] == '-' || token[0] == '*')) {
            if (count<2) {
                cout << "Expression error: operator '" << token << "' needs more numbers.\n";
                clearNums(top);
                delete[] copy;
                return false;
            }
            Money b = popNum(top);
            Money a = popNum(top);
            count -= 2;
            if (token[0] == '+') {
                m = a+b;
            }
            else if (token[0] == '-') {
                if (a<b) {
                    error = "intermediate result is negative.";
                }
                else {
                    m = a-b;
                }
            }
            else {
                if (b.kop != 0 || b.hrn<1 || b.hrn>100) {
                    error = "multiplier must be an integer from 1 to 100.";
                }
                else {
                    m = a*b.hrn;
                }
            }
            if (!error) {
                if (limit<m) {
                    error = "amount exceeds 100000.00 UAH.";
                }
                else {
                    pushNum(top, m);
                    count++;
                }
            }
        }
        else {
            cout << "Expression error: '" << token << "' is not a number or operator.\n";
            clearNums(top);
            delete[] copy;
            return false;
        }
        token = strtok(nullptr, " \t");
    }
    delete[] copy;
    if (!error && count != 1) {
        cout << "Expression error: numbers left on the stack: " << count << ", expected one.\n";
        clearNums(top);
        return false;
    }
    if (!error) {
        res = popNum(top);
        if (!(zero<res)) {
            error = "final price must be greater than 0.00 UAH.";
        }
    }
    clearNums(top);
    if (error) {
        cout << "Expression error: " << error << endl;
        return false;
    }
    return true;
}
const char* typeName(DeviceType type) {
    if (type == DeviceType::PHONE) {
        return "PHONE";
    }
    if (type == DeviceType::LAPTOP) {
        return "LAPTOP";
    }
    return "TV";
}
const char* statusName(Status status) {
    if (status == Status::WAITING) {
        return "WAITING";
    }
    if (status == Status::REPAIR) {
        return "REPAIR";
    }
    return "DONE";
}
ostream& operator<<(ostream& out, const Order& o) {
    char date[11];
    char details[24];
    char price[32];
    sprintf(date, "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);
    if (o.type == DeviceType::PHONE) {
        sprintf(details, "IMEI %06d", o.info.imei);
    }
    else if (o.type == DeviceType::LAPTOP) {
        sprintf(details, "SN %s", o.info.serial);
    }
    else {
        sprintf(details, "%d inch", o.info.inches);
    }
    sprintf(price, "%d.%02d", o.price.hrn, o.price.kop);
    out << "| " << right << setw(3) << o.id << " | " << left << setw(15) << o.client.name
        << " | " << setw(10) << o.client.phone << " | " << setw(10) << date
        << " | " << setw(6) << typeName(o.type) << " | " << setw(14) << details
        << " | " << right << setw(2) << o.priority << " | " << left << setw(7)
        << statusName(o.status) << " | " << right << setw(9) << price << " |";
    return out;
}
OrderNode* addBack(OrderList& list, const Order& o) {
    OrderNode* node = new OrderNode;
    node->data = o;
    node->prev = list.tail;
    node->next = nullptr;
    if (list.tail) {
        list.tail->next = node;
    }
    else {
        list.head = node;
    }
    list.tail = node;
    list.size++;
    return node;
}
OrderNode* findById(const OrderList& list, int id) {
    OrderNode* current = list.head;
    while (current) {
        if (current->data.id == id) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}
void removeNode(OrderList& list, OrderNode* node) {
    if (node->prev) {
        node->prev->next = node->next;
    }
    else {
        list.head = node->next;
    }
    if (node->next) {
        node->next->prev = node->prev;
    }
    else {
        list.tail = node->prev;
    }
    delete node;
    list.size--;
}
void enqueue(QNode*& queue, Order* order) {
    QNode* node = new QNode;
    node->order = order;
    node->next = nullptr;
    if (!queue || queue->order->priority<order->priority) {
        node->next = queue;
        queue = node;
    }
    else {
        QNode* current = queue;
        while (current->next && current->next->order->priority >= order->priority) {
            current = current->next;
        }
        node->next = current->next;
        current->next = node;
    }
}
Order* dequeue(QNode*& queue) {
    QNode* node = queue;
    Order* order = node->order;
    queue = node->next;
    delete node;
    return order;
}
void removeQueue(QNode*& queue, Order* order) {
    QNode* current = queue;
    QNode* prev = nullptr;
    while (current && current->order != order) {
        prev = current;
        current = current->next;
    }
    if (!current) {
        return;
    }
    if (prev) {
        prev->next = current->next;
    }
    else {
        queue = current->next;
    }
    delete current;
}
int queueSize(const QNode* queue) {
    int n = 0;
    while (queue) {
        n++;
        queue = queue->next;
    }
    return n;
}
void pushAction(Action*& top, ActionType type, const Order& o) {
    Action* node = new Action;
    node->type = type;
    node->order = o;
    node->next = top;
    top = node;
}
void addMaster(Master*& first, Master*& last, const char* name) {
    Master* node = new Master;
    strcpy(node->name, name);
    node->count = 0;
    node->money = {0, 0};
    if (!first) {
        first = node;
    }
    else {
        last->next = node;
    }
    last = node;
    last->next = first;
}
Master* findMaster(Master* first, const char* name) {
    if (!first) {
        return nullptr;
    }
    Master* current = first;
    do {
        if (strcmp(current->name, name) == 0) {
            return current;
        }
        current = current->next;
    } while (current != first);
    return nullptr;
}
bool createMasters(Master*& first) {
    int n;
    cout << "Number of technicians (1 to 5): ";
    if (!readInt(n) || n<1 || n>5) {
        cout << "Error: number of technicians must be from 1 to 5.\n";
        return false;
    }
    cout << "Technician names separated by spaces: ";
    char* line = readLong();
    char names[5][24];
    char* token = strtok(line, " \t");
    int count = 0;
    bool ok = true;
    while (token) {
        if (count == n || !nameOK(token, 23)) {
            ok = false;
            break;
        }
        strcpy(names[count++], token);
        token = strtok(nullptr, " \t");
    }
    delete[] line;
    if (!ok || count != n) {
        cout << "Error: number of names must equal " << n << ", each name must contain up to 23 Latin letters.\n";
        return false;
    }
    for (int i = 0; i<n; i++) {
        for (int j = 0; j<i; j++) {
            if (strcmp(names[i], names[j]) == 0) {
                cout << "Error: technician names must be unique.\n";
                return false;
            }
        }
    }
    Master* last = nullptr;
    for (int i = 0; i<n; i++) {
        addMaster(first, last, names[i]);
    }
    return true;
}
bool error(const char* text) {
    cout << "Error: " << text << endl;
    return false;
}
bool readOrder(Order& o) {
    char text[256];
    int type;
    cout << "Client name: ";
    if (!read(text, 256) || !nameOK(text, 15)) {
        return error("name must contain 1 to 15 Latin letters.");
    }
    strcpy(o.client.name, text);
    cout << "Phone (10 digits): ";
    if (!read(text, 256) || !digits(text, 10) || text[0] != '0') {
        return error("phone must contain 10 digits and start with 0.");
    }
    strcpy(o.client.phone, text);
    cout << "Date (DD.MM.YYYY): ";
    if (!read(text, 256) || !dateOK(text, o.date)) {
        return error("invalid date.");
    }
    cout << "Device type (1 phone, 2 laptop, 3 TV): ";
    if (!readInt(type) || type<1 || type>3) {
        return error("type must be 1, 2 or 3.");
    }
    o.type = (DeviceType)type;
    if (o.type == DeviceType::PHONE) {
        cout << "Last 6 IMEI digits: ";
        if (!read(text, 256) || !digits(text, 6)) {
            return error("exactly 6 digits required.");
        }
        int imei;
        toInt(text, imei);
        o.info.imei = imei;
    }
    else if (o.type == DeviceType::LAPTOP) {
        cout << "Serial number: ";
        if (!read(text, 256) || !serialOK(text)) {
            return error("serial number must contain 1 to 11 uppercase Latin letters or digits.");
        }
        o.info.serial[0] = '\0';
        strcpy(o.info.serial, text);
    }
    else {
        cout << "Screen size (inches): ";
        int inches;
        if (!readInt(inches) || inches<19 || inches>100) {
            return error("screen size must be from 19 to 100.");
        }
        o.info.inches = inches;
    }
    cout << "Problem description: ";
    if (!read(text, 256) || strlen(text)<1 || strlen(text)>80) {
        return error("description must contain 1 to 80 bytes.");
    }
    strcpy(o.problem, text);
    cout << "Priority (1 normal, 2 high, 3 urgent): ";
    if (!readInt(o.priority) || o.priority<1 || o.priority>3) {
        return error("priority must be 1, 2 or 3.");
    }
    cout << "Price (reverse Polish notation): ";
    char* expr = readLong();
    bool ok = evalRPN(expr, o.price);
    delete[] expr;
    return ok;
}
void addOrder(OrderList& list, QNode*& queue, Action*& top, int& id) {
    Order o = {};
    if (!readOrder(o)) {
        return;
    }
    o.id = id++;
    o.status = Status::WAITING;
    OrderNode* node = addBack(list, o);
    enqueue(queue, &node->data);
    pushAction(top, ActionType::ADD, o);
    cout << "Order #" << o.id << " added: price " << o.price << " UAH, orders in queue: " << queueSize(queue) << ".\n";
}
void journal(const OrderList& list, const QNode* queue) {
    if (!list.head) {
        cout << "Order list is empty.\n";
        return;
    }
    const char* line = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << line << endl;
    cout << "|  ID | Client          | Phone      | Date       | Type   | Details        | Pr | Status  |     Price |\n" << line << endl;
    OrderNode* current = list.head;
    while (current) {
        cout << current->data << endl;
        current = current->next;
    }
    cout << line << endl << "Total orders: " << list.size << ", in repair queue: " << queueSize(queue) << endl;
}
void giveOrder(QNode*& queue, Master*& master) {
    if (!queue) {
        cout << "Repair queue is empty.\n";
        return;
    }
    Order* o = dequeue(queue);
    o->status = Status::REPAIR;
    strcpy(o->master, master->name);
    cout << "Order #" << o->id << " (priority " << o->priority << ") assigned to technician " << master->name << ".\n";
    cout << "Problem: " << o->problem << "\nOrders left in queue: " << queueSize(queue) << endl;
    master = master->next;
}
OrderNode* readId(const OrderList& list) {
    int id;
    cout << "Order ID: ";
    if (!readInt(id)) {
        error("order ID must be an integer.");
        return nullptr;
    }
    OrderNode* node = findById(list, id);
    if (!node) {
        cout << "Order #" << id << " not found.\n";
    }
    return node;
}
void finishOrder(OrderList& list, Master* master) {
    OrderNode* node = readId(list);
    if (!node) {
        return;
    }
    Order& o = node->data;
    if (o.status == Status::WAITING) {
        cout << "Order #" << o.id << " has not been assigned to a technician yet.\n";
        return;
    }
    if (o.status == Status::DONE) {
        cout << "Order #" << o.id << " is already completed.\n";
        return;
    }
    Master* m = findMaster(master, o.master);
    o.status = Status::DONE;
    m->count++;
    m->money = m->money+o.price;
    cout << "Repair of order #" << o.id << " completed. Technician " << m->name << ": completed " << m->count << ", revenue " << m->money << " UAH.\n";
}
void deleteOrder(OrderList& list, QNode*& queue, Action*& top) {
    OrderNode* node = readId(list);
    if (!node) {
        return;
    }
    if (node->data.status != Status::WAITING) {
        cout << "Only waiting orders can be deleted.\n";
        return;
    }
    int id = node->data.id;
    pushAction(top, ActionType::REMOVE, node->data);
    removeQueue(queue, &node->data);
    removeNode(list, node);
    cout << "Order #" << id << " deleted. Orders in list: " << list.size << ", in queue: " << queueSize(queue) << ".\n";
}
void undo(OrderList& list, QNode*& queue, Action*& top) {
    if (!top) {
        cout << "No actions to undo.\n";
        return;
    }
    Action* action = top;
    top = top->next;
    int id = action->order.id;
    if (action->type == ActionType::ADD) {
        OrderNode* node = findById(list, id);
        if (node && node->data.status == Status::WAITING) {
            removeQueue(queue, &node->data);
            removeNode(list, node);
            cout << "Undid addition of order #" << id << ".\n";
        }
        else {
            cout << "Addition of order #" << id << " cannot be undone: it has already been assigned.\n";
        }
    }
    else {
        OrderNode* node = addBack(list, action->order);
        enqueue(queue, &node->data);
        cout << "Undid deletion of order #" << id << ": restored at the end of the order list and in the queue.\n";
    }
    delete action;
}
Money revenue(const OrderNode* p) {
    if (!p) {
        return Money{0, 0};
    }
    Money sum = revenue(p->next);
    if (p->data.status == Status::DONE) {
        sum = sum+p->data.price;
    }
    return sum;
}
void sortOrders(Order** a, int n) {
    for (int i = 0; i<n-1; i++) {
        int best = i;
        for (int j = i+1; j<n; j++) {
            if (a[best]->price<a[j]->price || (!(a[j]->price<a[best]->price) && a[j]->id<a[best]->id)) {
                best = j;
            }
        }
        Order* temp = a[i];
        a[i] = a[best];
        a[best] = temp;
    }
}
void report(const OrderList& list, Master* master) {
    cout << "Orders by price:\n";
    if (list.size == 0) {
        cout << "Order list is empty.\n";
    }
    else {
        Order** a = new Order*[list.size];
        OrderNode* current = list.head;
        for (int i = 0; i<list.size; i++) {
            a[i] = &current->data;
            current = current->next;
        }
        sortOrders(a, list.size);
        for (int i = 0; i<list.size; i++) {
            char price[32];
            sprintf(price, "%d.%02d", a[i]->price.hrn, a[i]->price.kop);
            cout << "  #" << a[i]->id << " " << right << setw(10) << price << " UAH  " << statusName(a[i]->status) << endl;
        }
        cout << "Difference between highest and lowest price: " << a[0]->price-a[list.size-1]->price << " UAH\n";
        delete[] a;
    }
    if (list.size == 0) {
        cout << "Difference between highest and lowest price: " << Money{0, 0} << " UAH\n";
    }
    cout << "Revenue from completed repairs: " << revenue(list.head) << " UAH\n";
    cout << "Technicians, starting with the next in line:\n";
    Master* current = master;
    if (current) {
        do {
            cout << "  " << left << setw(24) << current->name << "completed: " << current->count << ", revenue: " << current->money << " UAH\n";
            current = current->next;
        } while (current != master);
    }
}
void reverseList(OrderList& list) {
    if (!list.head) {
        cout << "Order list is empty.\n";
        return;
    }
    OrderNode* current = list.head;
    while (current) {
        OrderNode* next = current->next;
        current->next = current->prev;
        current->prev = next;
        current = next;
    }
    OrderNode* temp = list.head;
    list.head = list.tail;
    list.tail = temp;
    cout << "Order list reversed: first order #" << list.head->data.id << ", last order #" << list.tail->data.id << ".\n";
}
void clearAll(OrderList& list, QNode*& queue, Action*& top, Master*& master) {
    while (queue) {
        dequeue(queue);
    }
    while (list.head) {
        removeNode(list, list.head);
    }
    while (top) {
        Action* next = top->next;
        delete top;
        top = next;
    }
    if (master) {
        Master* current = master->next;
        while (current != master) {
            Master* next = current->next;
            delete current;
            current = next;
        }
        delete master;
        master = nullptr;
    }
}
void menu() {
    cout << "\n1. Add order\n2. Order list\n3. Assign order to technician\n4. Complete repair\n5. Delete order\n6. Undo last action\n7. Report\n8. Reverse order list\n0. Exit\nYour choice: ";
}
int main() {
    OrderList list = {nullptr, nullptr, 0};
    QNode* queue = nullptr;
    Action* top = nullptr;
    Master* master = nullptr;
    int id = 101;
    int choice;
    if (!createMasters(master)) {
        return 0;
    }
    while (true) {
        menu();
        if (!readInt(choice)) {
            if (cin.eof() || cin.bad()) {
                break;
            }
            error("enter a menu option number.");
            continue;
        }
        switch (choice) {
            case 0:
                clearAll(list, queue, top, master);
                return 0;
            case 1:
                addOrder(list, queue, top, id);
                break;
            case 2:
                journal(list, queue);
                break;
            case 3:
                giveOrder(queue, master);
                break;
            case 4:
                finishOrder(list, master);
                break;
            case 5:
                deleteOrder(list, queue, top);
                break;
            case 6:
                undo(list, queue, top);
                break;
            case 7:
                report(list, master);
                break;
            case 8:
                reverseList(list);
                break;
            default:
                cout << "Error: option " << choice << " is not in the menu.\n";
        }
        if (cin.eof() || cin.bad()) {
            break;
        }
    }
    clearAll(list, queue, top, master);
    return 0;
}
