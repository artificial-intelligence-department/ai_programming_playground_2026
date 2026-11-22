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
union DeviceInfo { int imei; char serial[12]; int inches; };

struct Order {
    int id;
    Client client;
    Date date;
    DeviceInfo info;
    DeviceType type;
    Money money;
    Status status;
    char masterName[31];
    char problem[81];
    int priorety;
};

struct OrderNode {
    Order data;
    OrderNode *prev;
    OrderNode *next;
};
struct OrderList {
    OrderNode *tail;
    OrderNode *head;
    int size;
};
struct QNode {
    Order *order;
    QNode *next;
};
struct Master {
    char name[31];
    int work;
    Money income;
    Master *next;
};
struct Action {
    ActionType type;
    Order orderCopy;
    Action *next;
};
struct RpnNode {
    long long kopiyky;
    RpnNode *next;
};

void PushRpn(RpnNode *&top, long long val) {
    RpnNode *p = new RpnNode{val, top};
    top = p;
}

bool popRpn(RpnNode *&top, long long &val) {
    if (!top) {
        return false;
    }
    RpnNode *tmp = top;
    val = tmp->kopiyky;
    top = top->next;
    delete tmp;
    return true;
}

void clearRpn(RpnNode *&top) {
    while (top != nullptr) {
        RpnNode *tmp = top;
        top = top->next;
        delete tmp;
    }
}

int parsePrice(const char *s, long long &kop) {
    if (!s || s[0] == '\0') return 0;
    long long hrn = 0;
    int digits = 0;
    int i = 0;
    while (isdigit((unsigned char)s[i])) {
        hrn = hrn * 10 + (s[i] - '0');
        i++;
        digits++;
    }
    if (digits == 0 || digits > 6) return 0;

    int frac = 0;
    if (s[i] == '.') {
        i++;
        int FracDigits = 0;
        while (isdigit((unsigned char)s[i])) {
            frac = frac * 10 + (s[i] - '0');
            i++;
            FracDigits++;
        }
        if (s[i] != '\0' || FracDigits < 1 || FracDigits > 2) return 0;
        if (FracDigits == 1) frac *= 10;
    } else if (s[i] != '\0') {
        return 0;
    }

    kop = hrn * 100 + frac;
    if (kop > 10000000LL) return -1;
    return 1;
}

bool evalRPN(const char *expr, Money &res) {
    RpnNode *top = nullptr;
    char copy[256];
    strncpy(copy, expr, 255);
    copy[255] = '\0';

    char *token = strtok(copy, " ");
    if (token == nullptr) {
        cout << "Помилка у виразі: порожній вираз." << endl;
        return false;
    }

    while (token != nullptr) {
        if (strcmp(token, "+") == 0 || strcmp(token, "-") == 0 || strcmp(token, "*") == 0) {
            long long a = 0, b = 0;
            if (!popRpn(top, b) || !popRpn(top, a)) {
                cout << "Помилка у виразі: для операції «" << token << "» бракує чисел.\n";
                clearRpn(top);
                return false;
            }
            long long val = 0;
            if (token[0] == '+') {
                val = a + b;
                if (val > 10000000LL) {
                    cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                    clearRpn(top);
                    return false;
                }
            } else if (token[0] == '-') {
                val = a - b;
                if (val < 0) {
                    cout << "Помилка у виразі: проміжний результат від'ємний." << endl;
                    clearRpn(top);
                    return false;
                }
            } else if (token[0] == '*') {
                if (b % 100 != 0 || b / 100 < 1 || b / 100 > 100) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100." << endl;
                    clearRpn(top);
                    return false;
                }
                long long mult = b / 100;
                val = a * mult;
                if (val > 10000000LL) {
                    cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                    clearRpn(top);
                    return false;
                }
            }
            PushRpn(top, val);
        } else {
            long long val = 0;
            int status = parsePrice(token, val);
            if (status == 0) {
                cout << "Помилка у виразі: «" << token << "» не є числом або операцією." << endl;
                clearRpn(top);
                return false;
            }
            if (status == -1) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                clearRpn(top);
                return false;
            }
            PushRpn(top, val);
        }
        token = strtok(nullptr, " ");
    }

    long long finalVal = 0;
    popRpn(top, finalVal);

    if (top != nullptr) {
        int extra = 1;
        while (top != nullptr) {
            long long extra_to_delete;
            popRpn(top, extra_to_delete);
            extra++;
        }
        cout << "Помилка у виразі: у стеку залишилось чисел: " << extra << ", а має бути одне.\n";
        return false;
    }

    if (finalVal == 0) {
        cout << "Помилка у виразі: вартість має бути більшою за 0.00 грн.\n";
        return false;
    }

    res.hrn = (int)(finalVal / 100);
    res.kop = (int)(finalVal % 100);
    return true;
}

Money operator+(const Money &a, const Money &b) {
    long long total = (long long)a.hrn * 100 + a.kop + (long long)b.hrn * 100 + b.kop;
    return {(int)(total / 100), (int)(total % 100)};
}
Money operator-(const Money &a, const Money &b) {
    long long total = ((long long)a.hrn * 100 + a.kop) - ((long long)b.hrn * 100 + b.kop);
    return {(int)(total / 100), (int)(total % 100)};
}
Money operator*(const Money &a, int mult) {
    long long total = ((long long)a.hrn * 100 + a.kop) * mult;
    return {(int)(total / 100), (int)(total % 100)};
}
bool operator<(const Money &a, const Money &b) {
    if (a.hrn != b.hrn) return a.hrn < b.hrn;
    return a.kop < b.kop;
}
ostream &operator<<(ostream &os, const Money &a) {
    char s[21];
    sprintf(s, "%d.%02d", a.hrn, a.kop);
    return os << s;
}
ostream &operator<<(ostream &os, const Order &order) {
    const char *type = "";
    char DetailsS[20];
    if (order.type == DeviceType::PHONE) {
        type = "PHONE";
        sprintf(DetailsS, "IMEI %06d", order.info.imei);
    } else if (order.type == DeviceType::LAPTOP) {
        type = "LAPTOP";
        sprintf(DetailsS, "SN %s", order.info.serial);
    } else {
        type = "TV";
        sprintf(DetailsS, "%d inch", order.info.inches);
    }

    const char *status = "";
    if (order.status == Status::WAITING) {
        status = "WAITING";
    } else if (order.status == Status::REPAIR) {
        status = "REPAIR";
    } else {
        status = "DONE";
    }

    char MoneyS[21];
    sprintf(MoneyS, "%d.%02d", order.money.hrn, order.money.kop);
    char row[128];
    sprintf(row, "| %3d | %-15s | %-10s | %02d.%02d.%04d | %-6s | %-14s | %2d | %-7s | %9s |",
            order.id,
            order.client.name,
            order.client.phone,
            order.date.day, order.date.month, order.date.year,
            type,
            DetailsS,
            order.priorety,
            status,
            MoneyS);
    return os << row;
}

bool isLatinWord(const char *s, int minLen, int maxLen) {
    int len = (int)strlen(s);
    if (len < minLen || len > maxLen) return false;
    for (int i = 0; i < len; i++) {
        if (!((s[i] >= 'A' && s[i] <= 'Z') || (s[i] >= 'a' && s[i] <= 'z'))) {
            return false;
        }
    }
    return true;
}

void clearMasters(Master *&head, bool isCircular) {
    if (!head) return;
    if (!isCircular) {
        while (head != nullptr) {
            Master *tmp = head;
            head = head->next;
            delete tmp;
        }
        return;
    }
    Master *curr = head;
    do {
        Master *tmp = curr;
        curr = curr->next;
        delete tmp;
    } while (curr != head);
    head = nullptr;
}

bool initMasters(Master *&currentMaster) {
    char buf[256];
    cout << "Кількість майстрів (від 1 до 5): ";
    if (!cin.getline(buf, sizeof(buf))) return false;

    if (buf[0] == '\0') {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5." << endl;
        return false;
    }
    for (int i = 0; buf[i] != '\0'; i++) {
        if (!isdigit((unsigned char)buf[i])) {
            cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5." << endl;
            return false;
        }
    }
    int n = atoi(buf);
    if (n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5." << endl;
        return false;
    }

    cout << "Імена майстрів через пробіл: ";
    if (!cin.getline(buf, sizeof(buf))) return false;

    Master *tail = nullptr;
    int count = 0;
    char *token = strtok(buf, " ");

    while (token != nullptr) {
        if (!isLatinWord(token, 1, 23)) {
            cout << "Помилка: кількість імен має дорівнювати " << n
                 << ", кожне ім'я з латинських літер, до 23 символів." << endl;
            clearMasters(currentMaster, false);
            return false;
        }
        for (Master *p = currentMaster; p != nullptr; p = p->next) {
            if (strcmp(p->name, token) == 0) {
                cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
                clearMasters(currentMaster, false);
                return false;
            }
        }

        Master *node = new Master;
        strcpy(node->name, token);
        node->work = 0;
        node->income = {0, 0};
        node->next = nullptr;

        if (!currentMaster) {
            currentMaster = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
        count++;
        token = strtok(nullptr, " ");
    }

    if (count != n) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів." << endl;
        clearMasters(currentMaster, false);
        return false;
    }
    tail->next = currentMaster;
    return true;
}

Order *AppendOrder(OrderList &list, const Order &order) {
    OrderNode *node = new OrderNode{order, list.tail, nullptr};
    if (list.tail) {
        list.tail->next = node;
    } else {
        list.head = node;
    }
    list.tail = node;
    list.size++;
    return &node->data;
}

OrderNode *FindOrder(const OrderList &list, int id) {
    for (OrderNode *current = list.head; current != nullptr; current = current->next) {
        if (current->data.id == id) {
            return current;
        }
    }
    return nullptr;
}

void RemoveOrder(OrderList &list, OrderNode *node) {
    if (!node) return;
    if (node->prev) {
        node->prev->next = node->next;
    } else {
        list.head = node->next;
    }

    if (node->next) {
        node->next->prev = node->prev;
    } else {
        list.tail = node->prev;
    }
    delete node;
    list.size--;
}

void ReverseOrderList(OrderList &list) {
    OrderNode *current = list.head;
    while (current != nullptr) {
        OrderNode *tmp = current->prev;
        current->prev = current->next;
        current->next = tmp;
        current = current->prev;
    }
    OrderNode *tmphead = list.head;
    list.head = list.tail;
    list.tail = tmphead;
}

void clearOrderList(OrderList &list) {
    while (list.head != nullptr) {
        OrderNode *tmp = list.head;
        list.head = list.head->next;
        delete tmp;
    }
    list.tail = nullptr;
    list.size = 0;
}

void enqueueOrder(QNode *&qHead, Order *ord) {
    QNode *newNode = new QNode{ord, nullptr};
    if (qHead == nullptr || ord->priorety > qHead->order->priorety) {
        newNode->next = qHead;
        qHead = newNode;
    } else {
        QNode *curr = qHead;
        while (curr->next != nullptr && curr->next->order->priorety >= ord->priorety) {
            curr = curr->next;
        }
        newNode->next = curr->next;
        curr->next = newNode;
    }
}

Order *dequeueOrder(QNode *&qHead) {
    if (!qHead) {
        return nullptr;
    }
    QNode *tmp = qHead;
    Order *res = tmp->order;
    qHead = qHead->next;
    delete tmp;
    return res;
}

bool removeFromQueue(QNode *&qHead, int id) {
    QNode *current = qHead;
    QNode *prev = nullptr;
    while (current != nullptr) {
        if (current->order->id == id) {
            if (prev == nullptr) {
                qHead = current->next;
            } else {
                prev->next = current->next;
            }
            delete current;
            return true;
        } else {
            prev = current;
            current = current->next;
        }
    }
    return false;
}

int queueSize(const QNode *qHead) {
    const QNode *current = qHead;
    int counter = 0;
    while (current != nullptr) {
        counter++;
        current = current->next;
    }
    return counter;
}

void clearQueue(QNode *&qHead) {
    QNode *current = qHead;
    while (current != nullptr) {
        QNode *tmp = current;
        current = current->next;
        delete tmp;
    }
    qHead = nullptr;
}

void pushAction(Action *&actTop, ActionType type, const Order &ord) {
    Action *current = new Action{type, ord, actTop};
    actTop = current;
}

bool popAction(Action *&actTop, ActionType &type, Order &ord) {
    if (!actTop) return false;
    Action *tmp = actTop;
    type = tmp->type;
    ord = tmp->orderCopy;
    actTop = actTop->next;
    delete tmp;
    return true;
}

void clearActions(Action *&actTop) {
    while (actTop != nullptr) {
        Action *tmp = actTop;
        actTop = actTop->next;
        delete tmp;
    }
}

bool isValidPhone(const char *s) {
    if (strlen(s) != 10) return false;
    if (s[0] != '0') return false;
    for (int i = 1; i < 10; i++) {
        if (!isdigit((unsigned char)s[i])) {
            return false;
        }
    }
    return true;
}

bool isValidDate(const char *s, Date &d) {
    if (strlen(s) != 10) return false;
    if (s[2] != '.' || s[5] != '.') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit((unsigned char)s[i])) {
            return false;
        }
    }
    sscanf(s, "%2d.%2d.%4d", &d.day, &d.month, &d.year);
    if (d.year < 2000 || d.year > 2099) return false;
    if (d.month < 1 || d.month > 12) return false;

    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((d.year % 4 == 0 && d.year % 100 != 0) || (d.year % 400 == 0)) {
        daysInMonth[2] = 29;
    }

    if (d.day < 1 || d.day > daysInMonth[d.month]) return false;
    return true;
}

bool isValidSerial(const char *s) {
    int len = (int)strlen(s);
    if (len < 1 || len > 11) return false;
    for (int i = 0; i < len; i++) {
        if (!((s[i] >= 'A' && s[i] <= 'Z') || (s[i] >= '0' && s[i] <= '9'))) return false;
    }
    return true;
}

bool isValidImei(const char *s, int &imei) {
    if (strlen(s) != 6) return false;
    for (int i = 0; i < 6; i++) {
        if (!isdigit((unsigned char)s[i])) {
            return false;
        }
    }
    imei = atoi(s);
    return true;
}

bool parseIntInRange(const char *s, int minVal, int maxVal, int &out) {
    int len = (int)strlen(s);
    if (len < 1 || len > 9) return false;
    for (int i = 0; i < len; i++) {
        if (!isdigit((unsigned char)s[i])) {
            return false;
        }
    }
    int val = atoi(s);
    if (val < minVal || val > maxVal) return false;
    out = val;
    return true;
}

void handleAddOrder(OrderList &journal, QNode *&qHead, Action *&actTop, int &nextId) {
    char buf[256];
    Order ord;

    cout << "Ім'я клієнта: ";
    if (!cin.getline(buf, sizeof(buf))) return;
    if (!isLatinWord(buf, 1, 15)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return;
    }
    strcpy(ord.client.name, buf);

    cout << "Телефон (10 цифр): ";
    if (!cin.getline(buf, sizeof(buf))) return;
    if (!isValidPhone(buf)) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0.\n";
        return;
    }
    strcpy(ord.client.phone, buf);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if (!cin.getline(buf, sizeof(buf))) return;
    if (!isValidDate(buf, ord.date)) {
        cout << "Помилка: некоректна дата.\n";
        return;
    }

    int typeChoice = 0;
    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    if (!cin.getline(buf, sizeof(buf))) return;
    if (!parseIntInRange(buf, 1, 3, typeChoice)) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3.\n";
        return;
    }
    ord.type = (DeviceType)typeChoice;

    if (ord.type == DeviceType::PHONE) {
        cout << "Останні 6 цифр IMEI: ";
        if (!cin.getline(buf, sizeof(buf))) return;
        if (!isValidImei(buf, ord.info.imei)) {
            cout << "Помилка: потрібно рівно 6 цифр.\n";
            return;
        }
    } else if (ord.type == DeviceType::LAPTOP) {
        cout << "Серійний номер: ";
        if (!cin.getline(buf, sizeof(buf))) return;
        if (!isValidSerial(buf)) {
            cout << "Помилка: некоректний серійний номер.\n";
            return;
        }
        strcpy(ord.info.serial, buf);
    } else {
        cout << "Діагональ телевізора (19-100): ";
        if (!cin.getline(buf, sizeof(buf))) return;
        if (!parseIntInRange(buf, 19, 100, ord.info.inches)) {
            cout << "Помилка: діагональ має бути від 19 до 100.\n";
            return;
        }
    }

    cout << "Опис несправності: ";
    if (!cin.getline(buf, sizeof(buf))) return;
    int len = (int)strlen(buf);
    if (len < 1 || len > 80) {
        cout << "Помилка: опис має містити від 1 до 80 байтів.\n";
        return;
    }
    strcpy(ord.problem, buf);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if (!cin.getline(buf, sizeof(buf))) return;
    if (!parseIntInRange(buf, 1, 3, ord.priorety)) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return;
    }

    cout << "Вартість (обернений польський запис): ";
    if (!cin.getline(buf, sizeof(buf))) return;
    if (!evalRPN(buf, ord.money)) {
        return;
    }

    ord.id = nextId++;
    ord.status = Status::WAITING;
    ord.masterName[0] = '\0';

    Order *added = AppendOrder(journal, ord);
    enqueueOrder(qHead, added);
    pushAction(actTop, ActionType::ADD, ord);

    cout << "Замовлення №" << ord.id << " додано: вартість " << ord.money
         << " грн, у черзі на ремонт: " << queueSize(qHead) << ".\n";
}

void printJournal(const OrderList &journal, const QNode *qHead) {
    if (journal.head == nullptr) {
        cout << "Журнал порожній.\n";
        return;
    }

    const char *line = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << line << "\n";
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n";
    cout << line << "\n";

    for (OrderNode *curr = journal.head; curr != nullptr; curr = curr->next) {
        cout << curr->data << "\n";
    }

    cout << line << "\n";
    cout << "Усього замовлень: " << journal.size << ", у черзі на ремонт: " << queueSize(qHead) << "\n";
}

void handleAssignOrder(QNode *&qHead, Master *&currentMaster) {
    Order *ord = dequeueOrder(qHead);
    if (ord == nullptr) {
        cout << "Черга на ремонт порожня.\n";
        return;
    }
    ord->status = Status::REPAIR;
    strcpy(ord->masterName, currentMaster->name);
    currentMaster = currentMaster->next;

    cout << "Замовлення №" << ord->id << " (пріоритет " << ord->priorety
         << ") передано майстру " << ord->masterName << ".\n";
    cout << "Несправність: " << ord->problem << "\n";
    cout << "У черзі залишилось: " << queueSize(qHead) << "\n";
}

void handleCompleteOrder(OrderList &journal, Master *currentMaster) {
    char buf[256];
    int id = 0;
    cout << "Номер замовлення: ";
    if (!cin.getline(buf, sizeof(buf))) return;
    if (!parseIntInRange(buf, 1, 1000000, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return;
    }

    OrderNode *node = FindOrder(journal, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    if (node->data.status == Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру.\n";
        return;
    }
    if (node->data.status == Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено.\n";
        return;
    }

    node->data.status = Status::DONE;

    Master *m = currentMaster;
    do {
        if (strcmp(m->name, node->data.masterName) == 0) {
            m->work++;
            m->income = m->income + node->data.money;
            cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name
                 << ": виконано " << m->work << ", виручка " << m->income << " грн.\n";
            break;
        }
        m = m->next;
    } while (m != currentMaster);
}

void handleRemoveOrder(OrderList &journal, QNode *&qHead, Action *&actTop) {
    char buf[256];
    int id = 0;
    cout << "Номер замовлення: ";
    if (!cin.getline(buf, sizeof(buf))) return;
    if (!parseIntInRange(buf, 1, 1000000, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return;
    }

    OrderNode *node = FindOrder(journal, id);
    if (node == nullptr) {
        cout << "Замовлення №" << id << " не знайдено.\n";
        return;
    }
    if (node->data.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return;
    }

    pushAction(actTop, ActionType::REMOVE, node->data);
    removeFromQueue(qHead, id);
    RemoveOrder(journal, node);
    cout << "Замовлення №" << id << " видалено. У журналі: " << journal.size
         << ", у черзі: " << queueSize(qHead) << ".\n";
}

void handleUndo(OrderList &journal, QNode *&qHead, Action *&actTop) {
    ActionType type;
    Order ord;
    if (!popAction(actTop, type, ord)) {
        cout << "Немає дій для скасування.\n";
        return;
    }
    if (type == ActionType::ADD) {
        OrderNode *node = FindOrder(journal, ord.id);
        if (node == nullptr || node->data.status != Status::WAITING) {
            cout << "Додавання замовлення №" << ord.id << " скасувати неможливо: його вже передано майстру.\n";
            return;
        }
        removeFromQueue(qHead, ord.id);
        RemoveOrder(journal, node);
        cout << "Скасовано додавання замовлення №" << ord.id << ".\n";
    } else if (type == ActionType::REMOVE) {
        Order *restored = AppendOrder(journal, ord);
        enqueueOrder(qHead, restored);
        cout << "Скасовано видалення замовлення №" << ord.id << ": його повернуто в кінець журналу і в чергу.\n";
    }
}

Money calcTotalRevenue(const OrderNode *node) {
    if (node == nullptr) {
        return {0, 0};
    }
    Money rest = calcTotalRevenue(node->next);
    if (node->data.status == Status::DONE) {
        return node->data.money + rest;
    }
    return rest;
}

void handleReport(const OrderList &journal, const Master *currentMaster) {
    if (journal.size > 0) {
        Order **arr = new Order*[journal.size];
        OrderNode *current = journal.head;
        for (int i = 0; i < journal.size; i++) {
            arr[i] = &current->data;
            current = current->next;
        }

        for (int i = 0; i < journal.size - 1; i++) {
            for (int j = 0; j < journal.size - 1 - i; j++) {
                bool needSwap = (arr[j]->money < arr[j + 1]->money) ||
                                (!(arr[j + 1]->money < arr[j]->money) && arr[j]->id > arr[j + 1]->id);
                if (needSwap) {
                    Order *temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                }
            }
        }

        cout << "Замовлення за вартістю:\n";
        for (int i = 0; i < journal.size; i++) {
            const char *st = (arr[i]->status == Status::WAITING) ? "WAITING" :
                             (arr[i]->status == Status::REPAIR)  ? "REPAIR"  : "DONE";
            char row[128];
            sprintf(row, "  №%-4d %9d.%02d грн  %s",
                    arr[i]->id, arr[i]->money.hrn, arr[i]->money.kop, st);
            cout << row << "\n";
        }

        Money diff = arr[0]->money - arr[journal.size - 1]->money;
        cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн\n";

        delete[] arr;
    } else {
        cout << "Журнал порожній.\n";
        cout << "Різниця між найдорожчим і найдешевшим: 0.00 грн\n";
    }

    Money total = calcTotalRevenue(journal.head);
    cout << "Виручка за завершеними ремонтами: " << total << " грн\n";

    if (currentMaster != nullptr) {
        cout << "Майстри, починаючи з наступного в черзі:\n";
        const Master *m = currentMaster;
        do {
            char line[128];
            sprintf(line, "  %-12s виконано: %d, виручка: %d.%02d грн",
                    m->name, m->work, m->income.hrn, m->income.kop);
            cout << line << "\n";
            m = m->next;
        } while (m != currentMaster);
    }
}

void printMenu() {
    cout << "1. Додати замовлення\n";
    cout << "2. Журнал замовлень\n";
    cout << "3. Видати замовлення майстру\n";
    cout << "4. Завершити ремонт\n";
    cout << "5. Видалити замовлення\n";
    cout << "6. Скасувати останню дію\n";
    cout << "7. Звіт\n";
    cout << "8. Розвернути журнал\n";
    cout << "0. Вийти\n";
}

int main() {
    OrderList journal = {nullptr, nullptr, 0};
    QNode *qHead = nullptr;
    Action *actTop = nullptr;
    Master *currentMaster = nullptr;
    if (!initMasters(currentMaster)) {
        return 0;
    }
    int nextId = 101;

    char buf[256];
    int choice = -1;

    while (true) {
        printMenu();
        cout << "Ваш вибір: ";
        if (!cin.getline(buf, sizeof(buf))) {
            break;
        }
        int len = (int)strlen(buf);
        bool allDigits = (len >= 1 && len <= 9);
        for (int i = 0; i < len; i++) {
            if (!isdigit((unsigned char)buf[i])) {
                allDigits = false;
                break;
            }
        }
        if (!allDigits) {
            cout << "Помилка: введіть номер пункту меню.\n";
            continue;
        }
        choice = atoi(buf);
        if (choice < 0 || choice > 8) {
            cout << "Помилка: пункту " << choice << " немає в меню.\n";
            continue;
        }

        if (choice == 0) {
            break;
        }

        switch (choice) {
            case 1:
                handleAddOrder(journal, qHead, actTop, nextId);
                break;
            case 2:
                printJournal(journal, qHead);
                break;
            case 3:
                handleAssignOrder(qHead, currentMaster);
                break;
            case 4:
                handleCompleteOrder(journal, currentMaster);
                break;
            case 5:
                handleRemoveOrder(journal, qHead, actTop);
                break;
            case 6:
                handleUndo(journal, qHead, actTop);
                break;
            case 7:
                handleReport(journal, currentMaster);
                break;
            case 8:
                if (journal.head == nullptr) {
                    cout << "Журнал порожній.\n";
                } else {
                    ReverseOrderList(journal);
                    cout << "Журнал розвернуто: тепер першим іде замовлення №"
                         << journal.head->data.id << ", останнім №" << journal.tail->data.id << endl;
                }
                break;
        }
    }

    clearQueue(qHead);
    clearActions(actTop);
    clearOrderList(journal);
    clearMasters(currentMaster, true);

    return 0;
}
