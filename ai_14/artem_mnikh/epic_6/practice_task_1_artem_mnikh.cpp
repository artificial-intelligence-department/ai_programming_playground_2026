#include <cctype>
#include <cstdio>
#include <cstring>
#include <iomanip>
#include <iostream>

using namespace std;

enum class DeviceType
{
    PHONE = 1,
    LAPTOP = 2,
    TV = 3
};
enum class Status
{
    WAITING,
    REPAIR,
    DONE
};
enum class ActionType
{
    ADD,
    DELETE
};

struct Money
{
    int hrn;
    int kop;
};

struct Date
{
    int day;
    int month;
    int year;
};

struct Client
{
    char name[16];
    char phone[11];
};

union DeviceInfo
{
    int imei;
    char serial[12];
    int inches;
};

struct Order
{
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

struct OrderNode
{
    Order data;
    OrderNode* prev;
    OrderNode* next;
};

struct OrderList
{
    OrderNode* head = nullptr;
    OrderNode* tail = nullptr;
    int size = 0;
};

struct QNode
{
    Order* order;
    QNode* next;
};

struct PriorityQueue
{
    QNode* head = nullptr;
    int size = 0;
};

struct Master
{
    char name[24];
    int counter;
    Money salary;
    Master* next;
};

struct Action
{
    ActionType type;
    Order orderCopy;
    Action* next;
};

struct ActionStack
{
    Action* top = nullptr;
};

struct NumNode
{
    long long kop;
    bool isInt;
    NumNode* next;
};

Money operator+(const Money& a, const Money& b)
{
    long long total = (long long)a.hrn * 100 + a.kop + (long long)b.hrn * 100 + b.kop;
    return {(int)(total / 100), (int)(total % 100)};
}

Money operator-(const Money& a, const Money& b)
{
    long long total = ((long long)a.hrn * 100 + a.kop) - ((long long)b.hrn * 100 + b.kop);
    return {(int)(total / 100), (int)(total % 100)};
}

Money operator*(const Money& a, int count)
{
    long long total = ((long long)a.hrn * 100 + a.kop) * count;
    return {(int)(total / 100), (int)(total % 100)};
}

bool operator<(const Money& a, const Money& b)
{
    if (a.hrn != b.hrn) return a.hrn < b.hrn;
    return a.kop < b.kop;
}

ostream& operator<<(ostream& os, const Money& m)
{
    char buf[32];
    sprintf(buf, "%d.%02d", m.hrn, m.kop);
    os << buf;
    return os;
}

ostream& operator<<(ostream& os, const Order& o)
{
    const char* typeStr = "";
    char details[32];

    if (o.type == DeviceType::PHONE)
    {
        typeStr = "PHONE";
        sprintf(details, "IMEI %06d", o.info.imei);
    }
    else if (o.type == DeviceType::LAPTOP)
    {
        typeStr = "LAPTOP";
        sprintf(details, "SN %s", o.info.serial);
    }
    else
    {
        typeStr = "TV";
        sprintf(details, "%d inch", o.info.inches);
    }

    const char* statusStr = "";
    if (o.status == Status::WAITING)
    {
        statusStr = "WAITING";
    }
    else if (o.status == Status::REPAIR)
    {
        statusStr = "REPAIR";
    }
    else
    {
        statusStr = "DONE";
    }

    char dateStr[16];
    sprintf(dateStr, "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);

    char priceStr[16];
    sprintf(priceStr, "%d.%02d", o.price.hrn, o.price.kop);

    os << "| " << right << setw(3) << o.id << " " << "| " << left << setw(15) << o.client.name << " " << "| " << left
       << setw(10) << o.client.phone << " "
       << "| " << left << setw(10) << dateStr << " " << "| " << left << setw(6) << typeStr << " " << "| " << left
       << setw(14) << details << " "
       << "| " << right << setw(2) << o.priority << " " << "| " << left << setw(7) << statusStr << " " << "| " << right
       << setw(9) << priceStr << " |";
    return os;
}

Master* createMasterList(char names[5][24], int n)
{
    Master* head = nullptr;
    Master* tail = nullptr;

    for (int i = 0; i < n; ++i)
    {
        Master* node = new Master;
        strcpy(node->name, names[i]);
        node->counter = 0;
        node->salary = {0, 0};
        node->next = nullptr;

        if (!head)
        {
            head = node;
            tail = node;
        }
        else
        {
            tail->next = node;
            tail = node;
        }
    }
    tail->next = head;
    return head;
}

Master* findMaster(Master* start, const char* name)
{
    if (!start) return nullptr;
    Master* curr = start;
    do
    {
        if (strcmp(curr->name, name) == 0)
        {
            return curr;
        }
        curr = curr->next;
    } while (curr != start);
    return nullptr;
}

void clearMasters(Master*& head)
{
    if (!head) return;
    Master* curr = head->next;
    while (curr != head)
    {
        Master* tmp = curr->next;
        delete curr;
        curr = tmp;
    }
    delete head;
    head = nullptr;
}

void pushNum(NumNode*& top, long long kop, bool isInt)
{
    NumNode* node = new NumNode{kop, isInt, top};
    top = node;
}

bool popNum(NumNode*& top, long long& kop, bool& isInt)
{
    if (!top) return false;
    NumNode* tmp = top;
    kop = tmp->kop;
    isInt = tmp->isInt;
    top = tmp->next;
    delete tmp;
    return true;
}

void clearNumStack(NumNode*& top)
{
    long long k;
    bool b;
    while (popNum(top, k, b))
    {
    }
}

bool evalRPN(const char* expr, Money& res)
{
    char copy[256];
    strcpy(copy, expr);

    NumNode* top = nullptr;
    const long long LIMIT = 10000000LL;
    int tokens = 0;

    char* tok = strtok(copy, " ");
    while (tok != nullptr)
    {
        tokens++;

        if (strlen(tok) == 1 && (tok[0] == '+' || tok[0] == '-' || tok[0] == '*'))
        {
            char op = tok[0];
            long long b, a;
            bool bInt, aInt;

            if (!popNum(top, b, bInt) || !popNum(top, a, aInt))
            {
                cout << "Помилка у виразі: для операції «" << op << "» бракує чисел." << endl;
                clearNumStack(top);
                return false;
            }

            long long calc = 0;
            if (op == '+')
            {
                calc = a + b;
            }
            else if (op == '-')
            {
                calc = a - b;
                if (calc < 0)
                {
                    cout << "Помилка у виразі: проміжний результат від'ємний." << endl;
                    clearNumStack(top);
                    return false;
                }
            }
            else if (op == '*')
            {
                if (!bInt || b < 100 || b > 10000)
                {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100." << endl;
                    clearNumStack(top);
                    return false;
                }
                calc = a * (b / 100);
            }

            if (calc > LIMIT)
            {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                clearNumStack(top);
                return false;
            }
            pushNum(top, calc, false);
        }
        else
        {
            int len = (int)strlen(tok);
            int dot = -1;
            bool valid = true;

            for (int i = 0; i < len; ++i)
            {
                if (tok[i] == '.')
                {
                    if (dot != -1) valid = false;
                    dot = i;
                }
                else if (!isdigit((unsigned char)tok[i]))
                {
                    valid = false;
                }
            }

            if (!valid || dot == 0 || dot == len - 1)
            {
                cout << "Помилка у виразі: «" << tok << "» не є числом або операцією." << endl;
                clearNumStack(top);
                return false;
            }

            int intPartLen = (dot == -1) ? len : dot;
            int fracPartLen = (dot == -1) ? 0 : (len - dot - 1);

            if (intPartLen > 6 || fracPartLen > 2)
            {
                if (fracPartLen <= 2 && intPartLen > 6)
                {
                    cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                }
                else
                {
                    cout << "Помилка у виразі: «" << tok << "» не є числом або операцією." << endl;
                }
                clearNumStack(top);
                return false;
            }

            long long hrn = 0;
            for (int i = 0; i < intPartLen; ++i)
            {
                hrn = hrn * 10 + (tok[i] - '0');
            }
            int kop = 0;
            if (fracPartLen >= 1) kop += (tok[dot + 1] - '0') * 10;
            if (fracPartLen == 2) kop += (tok[dot + 2] - '0');

            long long totalKop = hrn * 100 + kop;
            if (totalKop > LIMIT)
            {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                clearNumStack(top);
                return false;
            }

            pushNum(top, totalKop, dot == -1);
        }

        tok = strtok(nullptr, " ");
    }

    if (tokens == 0)
    {
        cout << "Помилка у виразі: порожній вираз." << endl;
        return false;
    }

    int countLeft = 0;
    for (NumNode* p = top; p != nullptr; p = p->next) countLeft++;
    if (countLeft != 1)
    {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << countLeft << ", а має бути одне." << endl;
        clearNumStack(top);
        return false;
    }

    long long finalKop = 0;
    bool dummy;
    popNum(top, finalKop, dummy);

    if (finalKop <= 0)
    {
        cout << "Помилка у виразі: кінцевий результат не може дорівнювати 0.00 грн." << endl;
        return false;
    }

    res.hrn = (int)(finalKop / 100);
    res.kop = (int)(finalKop % 100);
    return true;
}

OrderNode* appendOrder(OrderList& list, const Order& ord)
{
    OrderNode* newNode = new OrderNode{ord, list.tail, nullptr};
    if (list.tail != nullptr)
    {
        list.tail->next = newNode;
    }
    else
    {
        list.head = newNode;
    }
    list.tail = newNode;
    list.size++;
    return newNode;
}

OrderNode* findById(const OrderList& list, int id)
{
    OrderNode* curr = list.head;
    while (curr != nullptr)
    {
        if (curr->data.id == id)
        {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

void removeOrderNode(OrderList& list, OrderNode* node)
{
    if (!node) return;
    if (node->prev != nullptr)
    {
        node->prev->next = node->next;
    }
    else
    {
        list.head = node->next;
    }
    if (node->next != nullptr)
    {
        node->next->prev = node->prev;
    }
    else
    {
        list.tail = node->prev;
    }
    delete node;
    list.size--;
}

void reverseOrderList(OrderList& list)
{
    OrderNode* curr = list.head;
    while (curr != nullptr)
    {
        OrderNode* tmp = curr->prev;
        curr->prev = curr->next;
        curr->next = tmp;
        curr = curr->prev;
    }
    OrderNode* tmpHead = list.head;
    list.head = list.tail;
    list.tail = tmpHead;
}

void clearOrderList(OrderList& list)
{
    while (list.head != nullptr)
    {
        OrderNode* tmp = list.head;
        list.head = list.head->next;
        delete tmp;
    }
    list.tail = nullptr;
    list.size = 0;
}

void enqueuePriority(PriorityQueue& pq, Order* ord)
{
    QNode* qNode = new QNode{ord, nullptr};
    if (pq.head == nullptr || pq.head->order->priority < ord->priority)
    {
        qNode->next = pq.head;
        pq.head = qNode;
    }
    else
    {
        QNode* curr = pq.head;
        while (curr->next != nullptr && curr->next->order->priority >= ord->priority)
        {
            curr = curr->next;
        }
        qNode->next = curr->next;
        curr->next = qNode;
    }
    pq.size++;
}

Order* dequeuePriority(PriorityQueue& pq)
{
    if (pq.head == nullptr) return nullptr;
    QNode* tmp = pq.head;
    Order* ord = tmp->order;
    pq.head = pq.head->next;
    delete tmp;
    pq.size--;
    return ord;
}

void removeFromQueue(PriorityQueue& pq, int orderId)
{
    QNode* curr = pq.head;
    QNode* prev = nullptr;
    while (curr != nullptr)
    {
        if (curr->order->id == orderId)
        {
            if (prev != nullptr)
            {
                prev->next = curr->next;
            }
            else
            {
                pq.head = curr->next;
            }
            delete curr;
            pq.size--;
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

void clearQueue(PriorityQueue& pq)
{
    while (dequeuePriority(pq) != nullptr)
    {
    }
}

void pushAction(ActionStack& st, ActionType type, const Order& ord)
{
    Action* act = new Action{type, ord, st.top};
    st.top = act;
}

bool popAction(ActionStack& st, Action& out)
{
    if (st.top == nullptr) return false;
    Action* tmp = st.top;
    out = *tmp;
    st.top = tmp->next;
    delete tmp;
    return true;
}

void clearActionStack(ActionStack& st)
{
    Action dummy;
    while (popAction(st, dummy))
    {
    }
}

Money revenue(const OrderNode* p)
{
    if (p == nullptr) return {0, 0};
    Money rest = revenue(p->next);
    if (p->data.status == Status::DONE)
    {
        return p->data.price + rest;
    }
    return rest;
}

void sortOrders(Order** arr, int n)
{
    for (int i = 1; i < n; ++i)
    {
        Order* key = arr[i];
        int j = i - 1;
        while (j >= 0)
        {
            bool swapNeeded = false;
            if (arr[j]->price < key->price)
            {
                swapNeeded = true;
            }
            else if (!(key->price < arr[j]->price) && arr[j]->id > key->id)
            {
                swapNeeded = true;
            }
            if (!swapNeeded) break;
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

bool parseIntLine(const char* s, int& val)
{
    int len = (int)strlen(s);
    if (len == 0) return false;
    int start = (s[0] == '-' || s[0] == '+') ? 1 : 0;
    if (start == len) return false;
    long long res = 0;
    for (int i = start; i < len; ++i)
    {
        if (!isdigit((unsigned char)s[i])) return false;
        res = res * 10 + (s[i] - '0');
        if (res > 2000000000LL) return false;
    }
    val = (s[0] == '-') ? (int)(-res) : (int)res;
    return true;
}

void addOrderMenu(OrderList& journal, PriorityQueue& pq, ActionStack& history, int& nextId)
{
    char buf[256];
    Order ord;
    ord.masterName[0] = '\0';

    cout << "Ім'я клієнта: ";
    cin.getline(buf, 256);
    int nameLen = (int)strlen(buf);
    if (nameLen < 1 || nameLen > 15)
    {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
        return;
    }
    for (int i = 0; i < nameLen; ++i)
    {
        if (!isalpha((unsigned char)buf[i]))
        {
            cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
            return;
        }
    }
    strcpy(ord.client.name, buf);

    cout << "Телефон (10 цифр): ";
    cin.getline(buf, 256);
    if (strlen(buf) != 10 || buf[0] != '0')
    {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
        return;
    }
    for (int i = 0; i < 10; ++i)
    {
        if (!isdigit((unsigned char)buf[i]))
        {
            cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
            return;
        }
    }
    strcpy(ord.client.phone, buf);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    cin.getline(buf, 256);
    if (strlen(buf) != 10 || buf[2] != '.' || buf[5] != '.')
    {
        cout << "Помилка: некоректна дата." << endl;
        return;
    }
    for (int i = 0; i < 10; ++i)
    {
        if (i != 2 && i != 5 && !isdigit((unsigned char)buf[i]))
        {
            cout << "Помилка: некоректна дата." << endl;
            return;
        }
    }
    int d = (buf[0] - '0') * 10 + (buf[1] - '0');
    int m = (buf[3] - '0') * 10 + (buf[4] - '0');
    int y = (buf[6] - '0') * 1000 + (buf[7] - '0') * 100 + (buf[8] - '0') * 10 + (buf[9] - '0');

    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0)) daysInMonth[2] = 29;

    if (y < 2000 || y > 2099 || m < 1 || m > 12 || d < 1 || d > daysInMonth[m])
    {
        cout << "Помилка: некоректна дата." << endl;
        return;
    }
    ord.date = {d, m, y};

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    cin.getline(buf, 256);
    if (strlen(buf) != 1 || buf[0] < '1' || buf[0] > '3')
    {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3." << endl;
        return;
    }
    ord.type = static_cast<DeviceType>(buf[0] - '0');

    if (ord.type == DeviceType::PHONE)
    {
        cout << "Останні 6 цифр IMEI: ";
        cin.getline(buf, 256);
        if (strlen(buf) != 6)
        {
            cout << "Помилка: потрібно рівно 6 цифр." << endl;
            return;
        }
        int imeiVal = 0;
        for (int i = 0; i < 6; ++i)
        {
            if (!isdigit((unsigned char)buf[i]))
            {
                cout << "Помилка: потрібно рівно 6 цифр." << endl;
                return;
            }
            imeiVal = imeiVal * 10 + (buf[i] - '0');
        }
        ord.info.imei = imeiVal;
    }
    else if (ord.type == DeviceType::LAPTOP)
    {
        cout << "Серійний номер: ";
        cin.getline(buf, 256);
        int snLen = (int)strlen(buf);
        if (snLen < 1 || snLen > 11)
        {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр." << endl;
            return;
        }
        for (int i = 0; i < snLen; ++i)
        {
            unsigned char c = (unsigned char)buf[i];
            if (!(isupper(c) || isdigit(c)))
            {
                cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр." << endl;
                return;
            }
        }
        strcpy(ord.info.serial, buf);
    }
    else
    {
        cout << "Діагональ екрана (дюйми): ";
        cin.getline(buf, 256);
        int diag = 0;
        if (!parseIntLine(buf, diag) || diag < 19 || diag > 100)
        {
            cout << "Помилка: діагональ має бути від 19 до 100 дюймів." << endl;
            return;
        }
        ord.info.inches = diag;
    }

    cout << "Опис несправності: ";
    cin.getline(buf, 256);
    int probLen = (int)strlen(buf);
    if (probLen < 1 || probLen > 80)
    {
        cout << "Помилка: опис несправності має містити від 1 до 80 байтів." << endl;
        return;
    }
    strcpy(ord.problem, buf);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    cin.getline(buf, 256);
    if (strlen(buf) != 1 || buf[0] < '1' || buf[0] > '3')
    {
        cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl;
        return;
    }
    ord.priority = buf[0] - '0';

    cout << "Вартість (обернений польський запис): ";
    cin.getline(buf, 256);
    if (!evalRPN(buf, ord.price))
    {
        return;
    }

    ord.id = nextId++;
    ord.status = Status::WAITING;

    OrderNode* newNode = appendOrder(journal, ord);
    enqueuePriority(pq, &(newNode->data));
    pushAction(history, ActionType::ADD, ord);

    cout << "Замовлення №" << ord.id << " додано: вартість " << ord.price << " грн, у черзі на ремонт: " << pq.size
         << "." << endl;
}

void printJournalMenu(const OrderList& journal, const PriorityQueue& pq)
{
    if (journal.head == nullptr)
    {
        cout << "Журнал порожній." << endl;
        return;
    }

    const char* line =
        "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << line << endl;
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |"
         << endl;
    cout << line << endl;

    OrderNode* curr = journal.head;
    while (curr != nullptr)
    {
        cout << curr->data << endl;
        curr = curr->next;
    }

    cout << line << endl;
    cout << "Усього замовлень: " << journal.size << ", у черзі на ремонт: " << pq.size << endl;
}

void assignOrderMenu(PriorityQueue& pq, Master*& masters)
{
    if (pq.size == 0)
    {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }

    Order* ord = dequeuePriority(pq);
    ord->status = Status::REPAIR;
    strcpy(ord->masterName, masters->name);

    cout << "Замовлення №" << ord->id << " (пріоритет " << ord->priority << ") передано майстру " << masters->name
         << "." << endl;
    cout << "Несправність: " << ord->problem << endl;
    cout << "У черзі залишилось: " << pq.size << endl;

    masters = masters->next;
}

void completeRepairMenu(OrderList& journal, Master* masters)
{
    char buf[64];
    cout << "Номер замовлення: ";
    cin.getline(buf, 64);

    int id = 0;
    if (!parseIntLine(buf, id))
    {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }

    OrderNode* node = findById(journal, id);
    if (node == nullptr)
    {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (node->data.status == Status::WAITING)
    {
        cout << "Замовлення №" << id << " ще не передано майстру." << endl;
        return;
    }
    if (node->data.status == Status::DONE)
    {
        cout << "Замовлення №" << id << " уже завершено." << endl;
        return;
    }

    node->data.status = Status::DONE;
    Master* m = findMaster(masters, node->data.masterName);
    if (m != nullptr)
    {
        m->counter++;
        m->salary = m->salary + node->data.price;
        cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name << ": виконано " << m->counter
             << ", виручка " << m->salary << " грн." << endl;
    }
}

void deleteOrderMenu(OrderList& journal, PriorityQueue& pq, ActionStack& history)
{
    char buf[64];
    cout << "Номер замовлення: ";
    cin.getline(buf, 64);

    int id = 0;
    if (!parseIntLine(buf, id))
    {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }

    OrderNode* node = findById(journal, id);
    if (node == nullptr)
    {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if (node->data.status != Status::WAITING)
    {
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }

    Order copy = node->data;
    removeFromQueue(pq, id);
    removeOrderNode(journal, node);
    pushAction(history, ActionType::DELETE, copy);

    cout << "Замовлення №" << id << " видалено. У журналі: " << journal.size << ", у черзі: " << pq.size << "." << endl;
}

void undoMenu(OrderList& journal, PriorityQueue& pq, ActionStack& history)
{
    Action act;
    if (!popAction(history, act))
    {
        cout << "Немає дій для скасування." << endl;
        return;
    }

    if (act.type == ActionType::ADD)
    {
        OrderNode* node = findById(journal, act.orderCopy.id);
        if (node == nullptr || node->data.status != Status::WAITING)
        {
            cout << "Додавання замовлення №" << act.orderCopy.id << " скасувати неможливо: його вже передано майстру."
                 << endl;
            return;
        }
        removeFromQueue(pq, act.orderCopy.id);
        removeOrderNode(journal, node);
        cout << "Скасовано додавання замовлення №" << act.orderCopy.id << "." << endl;
    }
    else
    {
        act.orderCopy.status = Status::WAITING;
        act.orderCopy.masterName[0] = '\0';
        OrderNode* node = appendOrder(journal, act.orderCopy);
        enqueuePriority(pq, &(node->data));
        cout << "Скасовано видалення замовлення №" << act.orderCopy.id << ": його повернуто в кінець журналу і в чергу."
             << endl;
    }
}

void reportMenu(const OrderList& journal, Master* masters)
{
    if (journal.size == 0)
    {
        cout << "Журнал порожній." << endl;
        return;
    }

    int n = journal.size;
    Order** arr = new Order*[n];
    int idx = 0;
    OrderNode* curr = journal.head;
    while (curr != nullptr)
    {
        arr[idx++] = &(curr->data);
        curr = curr->next;
    }

    sortOrders(arr, n);

    cout << "Замовлення за вартістю:" << endl;
    for (int i = 0; i < n; ++i)
    {
        const char* stStr = "";
        if (arr[i]->status == Status::WAITING)
            stStr = "WAITING";
        else if (arr[i]->status == Status::REPAIR)
            stStr = "REPAIR";
        else
            stStr = "DONE";

        char priceBuf[16];
        sprintf(priceBuf, "%d.%02d", arr[i]->price.hrn, arr[i]->price.kop);
        cout << "  №" << arr[i]->id << "  " << right << setw(9) << priceBuf << " грн  " << stStr << endl;
    }

    Money diff = arr[0]->price - arr[n - 1]->price;
    delete[] arr;

    Money totalRev = revenue(journal.head);
    cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн" << endl;
    cout << "Виручка за завершеними ремонтами: " << totalRev << " грн" << endl;

    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    Master* m = masters;
    do
    {
        cout << "  " << left << setw(12) << m->name << " виконано: " << m->counter << ", виручка: " << m->salary
             << " грн" << endl;
        m = m->next;
    } while (m != masters);
}

void reverseJournalMenu(OrderList& journal)
{
    if (journal.size == 0)
    {
        cout << "Журнал порожній." << endl;
        return;
    }
    reverseOrderList(journal);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << journal.head->data.id << ", останнім №"
         << journal.tail->data.id << "." << endl;
}

int main()
{
    int n;
    cout << "Кількість майстрів (від 1 до 5): ";
    if (!(cin >> n) || n < 1 || n > 5)
    {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5." << endl;
        return 1;
    }
    cin.ignore(1000, '\n');

    char line[256];
    cout << "Імена майстрів через пробіл: ";
    cin.getline(line, 256);

    char names[5][24];
    int count = 0;
    char* word = strtok(line, " ");

    while (word != nullptr)
    {
        int len = (int)strlen(word);
        if (count >= n || len < 1 || len > 23)
        {
            cout << "Помилка: кількість імен має дорівнювати " << n
                 << ", кожне ім'я з латинських літер, до 23 символів." << endl;
            return 1;
        }
        for (int i = 0; i < len; ++i)
        {
            if (!isalpha((unsigned char)word[i]))
            {
                cout << "Помилка: кількість імен має дорівнювати " << n
                     << ", кожне ім'я з латинських літер, до 23 символів." << endl;
                return 1;
            }
        }
        for (int i = 0; i < count; ++i)
        {
            if (strcmp(names[i], word) == 0)
            {
                cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
                return 1;
            }
        }

        strcpy(names[count], word);
        count++;
        word = strtok(nullptr, " ");
    }

    if (count != n)
    {
        cout << "Помилка: кількість імен має дорівнювати " << n << ", кожне ім'я з латинських літер, до 23 символів."
             << endl;
        return 1;
    }

    Master* masters = createMasterList(names, count);
    OrderList journal;
    PriorityQueue pq;
    ActionStack history;
    int nextId = 101;

    int choice;

    do
    {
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
        cout << "Ваш вибір: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Помилка: введіть номер пункту меню." << endl;
            continue;
        }
        cin.ignore(1000, '\n');

        switch (choice)
        {
            case 1:
                addOrderMenu(journal, pq, history, nextId);
                break;
            case 2:
                printJournalMenu(journal, pq);
                break;
            case 3:
                assignOrderMenu(pq, masters);
                break;
            case 4:
                completeRepairMenu(journal, masters);
                break;
            case 5:
                deleteOrderMenu(journal, pq, history);
                break;
            case 6:
                undoMenu(journal, pq, history);
                break;
            case 7:
                reportMenu(journal, masters);
                break;
            case 8:
                reverseJournalMenu(journal);
                break;
            case 0:
                break;
            default:
                cout << "Помилка: пункту " << choice << " немає в меню." << endl;
                continue;
        }

    } while (choice != 0);

    clearQueue(pq);
    clearOrderList(journal);
    clearActionStack(history);
    clearMasters(masters);

    return 0;
}