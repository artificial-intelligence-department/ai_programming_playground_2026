/*
Task: Practice_task: Сервісний центр: черга ремонтів 
Name: Vasyl Yakubovskyi
Group: ШІ-14(II)
*/

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionType { ADD, DELETE };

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

// Об'єднання: пам'ять виділяється під найбільше поле, вибір залежить від DeviceType
union DeviceInfo {
    int imei;
    char serial[12];
    int inches;
};

// Вузол кільцевого списку майстрів
struct Master {
    char name[24];
    int completedCount;
    Money earnedMoney;
    Master *next;
};

struct Order {
    int id;
    Client client;
    Date date;
    DeviceType type;
    DeviceInfo deviceInfo;
    char problem[81];
    int priority;
    Money price;
    Status status;
    char masterName[24];
};

// Вузол двозв'язного списку (журналу)
struct OrderNode {
    Order order;
    OrderNode *prev;
    OrderNode *next;
};

struct OrderList {
    int size = 0;
    OrderNode *head = nullptr;
    OrderNode *tail = nullptr;
};

// Вузол пріоритетної черги (зберігає вказівник на замовлення в журналі)
struct QNode {
    Order *order;
    QNode *next;
};

// Вузол стеку історії дій для скасування (Undo)
struct Action {
    ActionType type;
    Order orderCopy;
    Action *next;
};

// Вузол стеку чисел для обчислення вартості в ОПЗ
struct NumNode {
    long long kop;
    NumNode *next;
};

// --- ПЕРЕВАНТАЖЕННЯ ОПЕРАТОРІВ ---

// Додавання двох сум грошей (переводимо в копійки, щоб уникнути переповнення копійок)
Money operator+(const Money &a, const Money &b) {
    long long total = (long long)a.hrn * 100 + a.kop + (long long)b.hrn * 100 + b.kop;
    return { (int)(total / 100), (int)(total % 100) };
}

// Віднімання двох сум грошей
Money operator-(const Money &a, const Money &b) {
    long long diff = ((long long)a.hrn * 100 + a.kop) - ((long long)b.hrn * 100 + b.kop);
    if (diff < 0) diff = 0;
    return { (int)(diff / 100), (int)(diff % 100) };
}

// Множення суми грошей на ціле число
Money operator*(const Money &a, int count) {
    long long total = ((long long)a.hrn * 100 + a.kop) * count;
    return { (int)(total / 100), (int)(total % 100) };
}

// Порівняння двох сум грошей (потрібне для сортування у звіті)
bool operator<(const Money &a, const Money &b) {
    if (a.hrn != b.hrn) return a.hrn < b.hrn;
    return a.kop < b.kop;
}

// Форматований вивід грошей у вигляді "грн.коп"
ostream &operator<<(ostream &os, const Money &m) {
    os << m.hrn << "." << setw(2) << setfill('0') << m.kop << setfill(' ');
    return os;
}

// Вивід одного замовлення у вигляді рядка таблиці журналу
ostream &operator<<(ostream &os, const Order &o) {
    const char *statusStr = "";
    if (o.status == Status::WAITING) statusStr = "WAITING";
    else if (o.status == Status::REPAIR) statusStr = "REPAIR";
    else statusStr = "DONE";

    os << "| " << right << setw(4) << o.id << " | "
       << left << setw(15) << o.client.name << " | "
       << left << setw(10) << o.client.phone << " | "
       << right << setfill('0') << setw(2) << o.date.day << "."
       << setw(2) << o.date.month << "."
       << setw(4) << o.date.year << setfill(' ') << " | ";

    if (o.type == DeviceType::PHONE) {
        os << left << setw(6) << "PHONE" << " | "
           << "IMEI " << right << setfill('0') << setw(7) << o.deviceInfo.imei << setfill(' ') << "   | ";
    } else if (o.type == DeviceType::LAPTOP) {
        os << left << setw(6) << "LAPTOP" << " | "
           << "SN " << left << setw(11) << o.deviceInfo.serial << " | ";
    } else {
        os << left << setw(6) << "TV" << " | "
           << left << o.deviceInfo.inches << " inch";
        int used = (o.deviceInfo.inches >= 100) ? 8 : 7;
        for (int i = used; i < 14; i++) os << ' ';
        os << " | ";
    }

    os << right << setw(2) << o.priority << " | "
       << left << setw(7) << statusStr << " | "
       << right << setw(6) << o.price.hrn << "."
       << setfill('0') << setw(2) << o.price.kop << setfill(' ') << " |";

    return os;
}


// Безпечно перетворює рядок із цифр у невід'ємне ціле число (заміна atoi)
bool parseUInt(const char *str, int &out) {
    if (!str || str[0] == '\0') return false;
    int res = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (!isdigit(static_cast<unsigned char>(str[i]))) return false;
        int digit = str[i] - '0';
        res = res * 10 + digit;
    }
    out = res;
    return true;
}

// Перевіряє, чи рядок складається лише з латинських літер у заданих межах довжини
bool isLatinWord(const char *str, int minLen, int maxLen) {
    int len = (int)strlen(str);
    if (len < minLen || len > maxLen) return false;
    for (int i = 0; i < len; i++) {
        if (!isalpha(static_cast<unsigned char>(str[i]))) return false;
    }
    return true;
}

// Перевіряє формат ДД.ММ.РРРР, межі року 2000-2099 та реальність дня (з високосними роками)
bool parseDate(const char *str, Date &out) {
    if (!str || strlen(str) != 10) return false;
    if (str[2] != '.' || str[5] != '.') return false;

    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit(static_cast<unsigned char>(str[i]))) return false;
    }

    int d = (str[0] - '0') * 10 + (str[1] - '0');
    int m = (str[3] - '0') * 10 + (str[4] - '0');
    int y = (str[6] - '0') * 1000 + (str[7] - '0') * 100 +
            (str[8] - '0') * 10 + (str[9] - '0');

    if (y < 2000 || y > 2099 || m < 1 || m > 12) return false;

    int daysInMonth[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0)) {
        daysInMonth[2] = 29;
    }

    if (d < 1 || d > daysInMonth[m]) return false;

    out = {d, m, y};
    return true;
}


// Кладе число (у копійках) на вершину стеку
void pushNum(NumNode *&top, long long val) {
    NumNode *node = new NumNode{val, top};
    top = node;
}

// Знімає число з вершини стеку; повертає false, якщо стек порожній
bool popNum(NumNode *&top, long long &val) {
    if (!top) return false;
    NumNode *tmp = top;
    val = tmp->kop;
    top = top->next;
    delete tmp;
    return true;
}

// Повністю очищає стек чисел при помилці
void freeNumStack(NumNode *&top) {
    while (top) {
        NumNode *tmp = top;
        top = top->next;
        delete tmp;
    }
}

// Парсить один числовий токен (до 6 цифр цілої частини і до 2 дробової) у копійки
bool parseMoneyToken(const char *tok, long long &kopOut) {
    int len = (int)strlen(tok);
    if (len == 0) return false;

    int dotPos = -1;
    for (int i = 0; i < len; i++) {
        if (tok[i] == '.') {
            if (dotPos != -1) return false; // більше однієї крапки
            dotPos = i;
        } else if (!isdigit(static_cast<unsigned char>(tok[i]))) {
            return false;
        }
    }

    int intLen = (dotPos == -1) ? len : dotPos;
    int fracLen = (dotPos == -1) ? 0 : (len - dotPos - 1);

    if (intLen == 0 || intLen > 6) return false;
    if (dotPos != -1 && (fracLen == 0 || fracLen > 2)) return false;

    long long hrn = 0;
    for (int i = 0; i < intLen; i++) {
        hrn = hrn * 10 + (tok[i] - '0');
    }

    long long kop = 0;
    if (fracLen == 1) {
        kop = (tok[dotPos + 1] - '0') * 10;
    } else if (fracLen == 2) {
        kop = (tok[dotPos + 1] - '0') * 10 + (tok[dotPos + 2] - '0');
    }

    kopOut = hrn * 100 + kop;
    return true;
}

// Обчислює вартість ремонту за виразом в оберненому польському записі (ОПЗ)
bool evalRPN(const char *expr, Money &res) {
    char copy[256];
    strncpy(copy, expr, 255);
    copy[255] = '\0';

    NumNode *stack = nullptr;
    const long long MAX_KOP = 10000000LL;
    char *tok = strtok(copy, " ");

    if (!tok) {
        cout << "Помилка у виразі: порожній вираз." << endl;
        return false;
    }

    while (tok) {
        // Якщо токен є операцією +, - або *
        if (strlen(tok) == 1 && (tok[0] == '+' || tok[0] == '-' || tok[0] == '*')) {
            char op = tok[0];
            long long b, a;
            if (!popNum(stack, b) || !popNum(stack, a)) {
                cout << "Помилка у виразі: для операції «" << op << "» бракує чисел." << endl;
                freeNumStack(stack);
                return false;
            }

            long long stepRes = 0;
            if (op == '+') {
                stepRes = a + b;
            } else if (op == '-') {
                stepRes = a - b;
                if (stepRes < 0) {
                    cout << "Помилка у виразі: проміжний результат від'ємний." << endl;
                    freeNumStack(stack);
                    return false;
                }
            } else {
                // Правий операнд множення — ціла кількість деталей від 1 до 100 (у копійках 100..10000)
                if (b % 100 != 0 || b < 100 || b > 10000) {
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100." << endl;
                    freeNumStack(stack);
                    return false;
                }
                stepRes = a * (b / 100);
            }

            // Перевірка ліміту на кожному кроці для захисту від переповнення
            if (stepRes > MAX_KOP) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                freeNumStack(stack);
                return false;
            }
            pushNum(stack, stepRes);
        } else {
            // Токен має бути числом
            long long valKop = 0;
            if (!parseMoneyToken(tok, valKop)) {
                cout << "Помилка у виразі: «" << tok << "» не є числом або операцією." << endl;
                freeNumStack(stack);
                return false;
            }
            if (valKop > MAX_KOP) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                freeNumStack(stack);
                return false;
            }
            pushNum(stack, valKop);
        }
        tok = strtok(NULL, " ");
    }

    long long finalKop = 0;
    popNum(stack, finalKop);

    // Якщо після обчислень у стеку лишилися зайві числа — вираз некоректний
    if (stack != nullptr) {
        int extra = 1;
        while (stack) {
            extra++;
            NumNode *tmp = stack;
            stack = stack->next;
            delete tmp;
        }
        cout << "Помилка у виразі: у стеку залишилось чисел: " << extra << ", а має бути одне." << endl;
        return false;
    }

    if (finalKop <= 0) {
        cout << "Помилка у виразі: кінцева вартість має бути більшою за 0.00 грн." << endl;
        return false;
    }

    res.hrn = (int)(finalKop / 100);
    res.kop = (int)(finalKop % 100);
    return true;
}


// Звільняє пам'ять кільцевого списку майстрів
void freeMasters(Master *&head) {
    if (!head) return;
    Master *curr = head->next;
    while (curr != head) {
        Master *tmp = curr;
        curr = curr->next;
        delete tmp;
    }
    delete head;
    head = nullptr;
}

// Шукає майстра за іменем у кільцевому списку (обхід через do-while)
Master *findMasterByName(Master *current, const char *name) {
    if (!current) return nullptr;
    Master *p = current;
    do {
        if (strcmp(p->name, name) == 0) return p;
        p = p->next;
    } while (p != current);
    return nullptr;
}

// Додає нове замовлення в кінець двозв'язного списку (журналу)
OrderNode *appendOrder(OrderList &list, const Order &ord) {
    OrderNode *node = new OrderNode{ord, list.tail, nullptr};
    if (!list.head) {
        list.head = list.tail = node;
    } else {
        list.tail->next = node;
        list.tail = node;
    }
    list.size++;
    return node;
}

// Шукає вузол замовлення в журналі за його номером id
OrderNode *findById(const OrderList &list, int id) {
    OrderNode *curr = list.head;
    while (curr) {
        if (curr->order.id == id) return curr;
        curr = curr->next;
    }
    return nullptr;
}

// Вилучає вузол із будь-якого місця двозв'язного списку (голова, середина, хвіст)
void removeOrderNode(OrderList &list, OrderNode *node) {
    if (!node) return;
    if (node->prev) node->prev->next = node->next;
    else list.head = node->next;

    if (node->next) node->next->prev = node->prev;
    else list.tail = node->prev;

    delete node;
    list.size--;
}

// Повністю очищає двозв'язний список замовлень
void freeOrderList(OrderList &list) {
    while (list.head) {
        OrderNode *tmp = list.head;
        list.head = list.head->next;
        delete tmp;
    }
    list.tail = nullptr;
    list.size = 0;
}

// Додає вказівник на замовлення у пріоритетну чергу (за спаданням пріоритету, FIFO для рівних)
void enqueueOrder(QNode *&qHead, Order *ord) {
    QNode *node = new QNode{ord, nullptr};
    if (!qHead || ord->priority > qHead->order->priority) {
        node->next = qHead;
        qHead = node;
        return;
    }
    QNode *curr = qHead;
    while (curr->next && curr->next->order->priority >= ord->priority) {
        curr = curr->next;
    }
    node->next = curr->next;
    curr->next = node;
}

// Витягує замовлення з найвищим пріоритетом із голови черги
Order *dequeueOrder(QNode *&qHead) {
    if (!qHead) return nullptr;
    QNode *tmp = qHead;
    Order *ord = tmp->order;
    qHead = qHead->next;
    delete tmp;
    return ord;
}

// Видаляє конкретне замовлення із черги (використовується при видаленні або Undo)
void removeFromQueue(QNode *&qHead, Order *target) {
    if (!qHead) return;
    if (qHead->order == target) {
        QNode *tmp = qHead;
        qHead = qHead->next;
        delete tmp;
        return;
    }
    QNode *curr = qHead;
    while (curr->next && curr->next->order != target) {
        curr = curr->next;
    }
    if (curr->next) {
        QNode *tmp = curr->next;
        curr->next = tmp->next;
        delete tmp;
    }
}

// Рахує кількість замовлень, що зараз очікують у черзі
int queueSize(const QNode *qHead) {
    int cnt = 0;
    while (qHead) {
        cnt++;
        qHead = qHead->next;
    }
    return cnt;
}

// Звільняє пам'ять пріоритетної черги
void freeQueue(QNode *&qHead) {
    while (qHead) {
        QNode *tmp = qHead;
        qHead = qHead->next;
        delete tmp;
    }
}

// Записує дію (додавання або видалення) у стек історії
void pushAction(Action *&top, ActionType type, const Order &ord) {
    Action *node = new Action{type, ord, top};
    top = node;
}

// Знімає останню дію з вершини стеку історії
bool popAction(Action *&top, Action &out) {
    if (!top) return false;
    Action *tmp = top;
    out = *tmp;
    top = top->next;
    delete tmp;
    return true;
}

// Звільняє пам'ять стеку історії дій
void freeActions(Action *&top) {
    while (top) {
        Action *tmp = top;
        top = top->next;
        delete tmp;
    }
}

// ІНІЦІАЛІЗАЦІЯ МАЙСТРІВ 

// Зчитує кількість та імена майстрів, перевіряє їх і будує кільцевий список
bool initMasters(Master *&currentMaster) {
    char buf[256];
    cout << "Кількість майстрів (від 1 до 5): ";
    int n = 0;
    if (!cin.getline(buf, 256) || !parseUInt(buf, n) || n < 1 || n > 5) {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5." << endl;
        return false;
    }

    cout << "Імена майстрів через пробіл: ";
    if (!cin.getline(buf, 256)) {
        cout << "Помилка вводу." << endl;
        return false;
    }

    Master *head = nullptr;
    Master *tail = nullptr;
    int count = 0;
    char *t = strtok(buf, " ");

    while (t) {
        if (!isLatinWord(t, 1, 23)) {
            cout << "Помилка: кількість імен має дорівнювати " << n
                 << ", кожне ім'я з латинських літер, до 23 символів." << endl;
            freeMasters(head);
            return false;
        }
        if (findMasterByName(head, t) != nullptr) {
            cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
            freeMasters(head);
            return false;
        }
        count++;
        if (count > n) {
            cout << "Помилка: кількість імен має дорівнювати " << n
                 << ", кожне ім'я з латинських літер, до 23 символів." << endl;
            freeMasters(head);
            return false;
        }

        // Створюємо вузол і замикаємо кільце на першого майстра (head)
        Master *node = new Master;
        strcpy(node->name, t);
        node->completedCount = 0;
        node->earnedMoney = {0, 0};

        if (!head) {
            head = tail = node;
            node->next = head;
        } else {
            tail->next = node;
            node->next = head;
            tail = node;
        }
        t = strtok(NULL, " ");
    }

    if (count != n) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів." << endl;
        freeMasters(head);
        return false;
    }

    currentMaster = head;
    return true;
}

// ПУНКТИ МЕНЮ 

// Пункт 1: Зчитує та валідує нове замовлення, додає його в журнал, чергу та стек дій
void menuAddOrder(OrderList &list, QNode *&qHead, Action *&history, int &nextId) {
    char buf[256];
    Order ord;
    ord.id = nextId;
    ord.status = Status::WAITING;
    ord.masterName[0] = '\0';

    cout << "Ім'я клієнта: ";
    if (!cin.getline(buf, 256) || !isLatinWord(buf, 1, 15)) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
        return;
    }
    strcpy(ord.client.name, buf);

    cout << "Телефон (10 цифр): ";
    if (!cin.getline(buf, 256) || strlen(buf) != 10 || buf[0] != '0') {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
        return;
    }
    for (int i = 0; i < 10; i++) {
        if (!isdigit(static_cast<unsigned char>(buf[i]))) {
            cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
            return;
        }
    }
    strcpy(ord.client.phone, buf);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if (!cin.getline(buf, 256) || !parseDate(buf, ord.date)) {
        cout << "Помилка: некоректна дата." << endl;
        return;
    }

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    int typeVal = 0;
    if (!cin.getline(buf, 256) || !parseUInt(buf, typeVal) || typeVal < 1 || typeVal > 3) {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3." << endl;
        return;
    }
    ord.type = static_cast<DeviceType>(typeVal);

    // Заповнюємо відповідне поле union DeviceInfo залежно від типу пристрою
    if (ord.type == DeviceType::PHONE) {
        cout << "Останні 6 цифр IMEI: ";
        int imeiVal = 0;
        if (!cin.getline(buf, 256) || strlen(buf) != 6 || !parseUInt(buf, imeiVal)) {
            cout << "Помилка: потрібно рівно 6 цифр." << endl;
            return;
        }
        ord.deviceInfo.imei = imeiVal;
    } else if (ord.type == DeviceType::LAPTOP) {
        cout << "Серійний номер ноутбука: ";
        if (!cin.getline(buf, 256) || strlen(buf) < 1 || strlen(buf) > 11) {
            cout << "Помилка: серійний номер має містити від 1 до 11 символів (A-Z, 0-9)." << endl;
            return;
        }
        for (int i = 0; buf[i] != '\0'; i++) {
            unsigned char ch = static_cast<unsigned char>(buf[i]);
            if (!((ch >= 'A' && ch <= 'Z') || isdigit(ch))) {
                cout << "Помилка: серійний номер має містити від 1 до 11 символів (A-Z, 0-9)." << endl;
                return;
            }
        }
        strcpy(ord.deviceInfo.serial, buf);
    } else {
        cout << "Діагональ телевізора (19-100 дюймів): ";
        int diag = 0;
        if (!cin.getline(buf, 256) || !parseUInt(buf, diag) || diag < 19 || diag > 100) {
            cout << "Помилка: діагональ має бути від 19 до 100 дюймів." << endl;
            return;
        }
        ord.deviceInfo.inches = diag;
    }

    cout << "Опис несправності: ";
    if (!cin.getline(buf, 256) || strlen(buf) < 1 || strlen(buf) > 80) {
        cout << "Помилка: опис несправності має містити від 1 до 80 байтів." << endl;
        return;
    }
    strcpy(ord.problem, buf);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    int prio = 0;
    if (!cin.getline(buf, 256) || !parseUInt(buf, prio) || prio < 1 || prio > 3) {
        cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl;
        return;
    }
    ord.priority = prio;

    cout << "Вартість (обернений польський запис): ";
    if (!cin.getline(buf, 256) || !evalRPN(buf, ord.price)) {
        return;
    }

    OrderNode *node = appendOrder(list, ord);
    enqueueOrder(qHead, &node->order);
    pushAction(history, ActionType::ADD, ord);
    nextId++;

    cout << "Замовлення №" << ord.id << " додано: вартість " << ord.price
         << " грн, у черзі на ремонт: " << queueSize(qHead) << "." << endl;
}

// Пункт 2: Виводить таблицю всіх замовлень журналу від head до tail
void menuPrintJournal(const OrderList &list, const QNode *qHead) {
    if (!list.head) {
        cout << "Журнал порожній." << endl;
        return;
    }

    const char *sep = "+------+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << sep << endl;
    cout << "|    № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  | Вартість  |" << endl;
    cout << sep << endl;

    OrderNode *curr = list.head;
    while (curr) {
        cout << curr->order << endl;
        curr = curr->next;
    }
    cout << sep << endl;
    cout << "Усього замовлень: " << list.size << ", у черзі на ремонт: " << queueSize(qHead) << endl;
}

// Пункт 3: Бере найпріоритетніше замовлення з черги і передає поточному майстру в колі
void menuAssignOrder(QNode *&qHead, Master *&currentMaster) {
    Order *ord = dequeueOrder(qHead);
    if (!ord) {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }

    ord->status = Status::REPAIR;
    strcpy(ord->masterName, currentMaster->name);

    cout << "Замовлення №" << ord->id << " (пріоритет " << ord->priority
         << ") передано майстру " << currentMaster->name << "." << endl;
    cout << "Несправність: " << ord->problem << endl;
    cout << "У черзі залишилось: " << queueSize(qHead) << endl;

    currentMaster = currentMaster->next; // зсуваємо чергу майстрів по колу
}

// Пункт 4: Позначає замовлення зі статусом REPAIR як DONE і нараховує виручку майстру
void menuCompleteOrder(OrderList &list, Master *currentMaster) {
    char buf[256];
    cout << "Номер замовлення: ";
    int id = 0;
    if (!cin.getline(buf, 256) || !parseUInt(buf, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }

    OrderNode *node = findById(list, id);
    if (!node) {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }

    if (node->order.status == Status::WAITING) {
        cout << "Замовлення №" << id << " ще не передано майстру." << endl;
        return;
    }
    if (node->order.status == Status::DONE) {
        cout << "Замовлення №" << id << " уже завершено." << endl;
        return;
    }

    node->order.status = Status::DONE;
    Master *m = findMasterByName(currentMaster, node->order.masterName);
    if (m) {
        m->completedCount++;
        m->earnedMoney = m->earnedMoney + node->order.price;
        cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name
             << ": виконано " << m->completedCount << ", виручка " << m->earnedMoney << " грн." << endl;
    }
}

// Пункт 5: Видаляє замовлення зі статусом WAITING із черги та журналу, записує дію в стек
void menuDeleteOrder(OrderList &list, QNode *&qHead, Action *&history) {
    char buf[256];
    cout << "Номер замовлення: ";
    int id = 0;
    if (!cin.getline(buf, 256) || !parseUInt(buf, id)) {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }

    OrderNode *node = findById(list, id);
    if (!node) {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }

    if (node->order.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }

    pushAction(history, ActionType::DELETE, node->order);
    removeFromQueue(qHead, &node->order);
    removeOrderNode(list, node);

    cout << "Замовлення №" << id << " видалено. У журналі: " << list.size
         << ", у черзі: " << queueSize(qHead) << "." << endl;
}

// Пункт 6: Скасовує останню дію зі стеку (видаляє додане або повертає видалене замовлення)
void menuUndo(OrderList &list, QNode *&qHead, Action *&history) {
    Action act;
    if (!popAction(history, act)) {
        cout << "Немає дій для скасування." << endl;
        return;
    }

    if (act.type == ActionType::ADD) {
        OrderNode *node = findById(list, act.orderCopy.id);
        // Скасувати додавання можна, лише поки замовлення ще не пішло в роботу
        if (!node || node->order.status != Status::WAITING) {
            cout << "Додавання замовлення №" << act.orderCopy.id
                 << " скасувати неможливо: його вже передано майстру." << endl;
            return;
        }
        removeFromQueue(qHead, &node->order);
        removeOrderNode(list, node);
        cout << "Скасовано додавання замовлення №" << act.orderCopy.id << "." << endl;
    } else {
        OrderNode *node = appendOrder(list, act.orderCopy);
        enqueueOrder(qHead, &node->order);
        cout << "Скасовано видалення замовлення №" << act.orderCopy.id
             << ": його повернуто в кінець журналу і в чергу." << endl;
    }
}

// Рекурсивно підраховує сумарну виручку за всіма завершеними (DONE) замовленнями
Money revenue(const OrderNode *p) {
    if (!p) return {0, 0};
    Money rest = revenue(p->next);
    if (p->order.status == Status::DONE) {
        return p->order.price + rest;
    }
    return rest;
}

// Сортування вставками масиву вказівників за спаданням вартості (при рівній — за зростанням ID)
void sortOrdersByPrice(Order **arr, int n) {
    for (int i = 1; i < n; i++) {
        Order *key = arr[i];
        int j = i - 1;
        while (j >= 0 && (arr[j]->price < key->price ||
               (!(key->price < arr[j]->price) && arr[j]->id > key->id))) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Пункт 7: Формує звіт (сортування вказівників, різниця цін, рекурсивна виручка, статистика майстрів)
void menuReport(const OrderList &list, Master *currentMaster) {
    if (list.size == 0) {
        cout << "Журнал порожній." << endl;
    } else {
        // Створюємо тимчасовий масив вказівників, щоб не порушувати порядок у самому журналі
        Order **arr = new Order *[list.size];
        OrderNode *curr = list.head;
        for (int i = 0; i < list.size; i++) {
            arr[i] = &curr->order;
            curr = curr->next;
        }

        sortOrdersByPrice(arr, list.size);

        cout << "Замовлення за вартістю:" << endl;
        for (int i = 0; i < list.size; i++) {
            const char *st = (arr[i]->status == Status::WAITING) ? "WAITING" :
                             (arr[i]->status == Status::REPAIR)  ? "REPAIR" : "DONE";
            cout << "  №" << left << setw(6) << arr[i]->id
                 << right << setw(9) << arr[i]->price << " грн  " << st << endl;
        }

        Money diff = arr[0]->price - arr[list.size - 1]->price;
        cout << "Різниця між найдорожчим і найдешевшим: " << diff << " грн" << endl;

        delete[] arr;
    }

    Money totalDone = revenue(list.head);
    cout << "Виручка за завершеними ремонтами: " << totalDone << " грн" << endl;

    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    Master *m = currentMaster;
    do {
        cout << "  " << left << setw(16) << m->name
             << "виконано: " << m->completedCount
             << ", виручка: " << m->earnedMoney << " грн" << endl;
        m = m->next;
    } while (m != currentMaster);
}

// Пункт 8: Розворот двозв'язного списку на місці без виділення нової пам'яті
void menuReverseJournal(OrderList &list) {
    if (!list.head) {
        cout << "Журнал порожній." << endl;
        return;
    }

    OrderNode *curr = list.head;
    while (curr) {
        OrderNode *tmp = curr->prev;
        curr->prev = curr->next;
        curr->next = tmp;
        curr = curr->prev; // у prev тепер лежить колишній next
    }

    OrderNode *tmpHead = list.head;
    list.head = list.tail;
    list.tail = tmpHead;

    cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head->order.id
         << ", останнім №" << list.tail->order.id << "." << endl;
}


int main() {
    Master *currentMaster = nullptr;
    if (!initMasters(currentMaster)) {
        return 1;
    }

    OrderList journal;
    QNode *repairQueue = nullptr;
    Action *actionHistory = nullptr;
    int nextOrderId = 101;
    char buf[256];

    while (true) {
        cout << "\n======================МЕНЮ======================" << endl;
        cout << "1 - Додати замовлення" << endl;
        cout << "2 - Журнал замовлень" << endl;
        cout << "3 - Видати замовлення майстру" << endl;
        cout << "4 - Завершити ремонт" << endl;
        cout << "5 - Видалити замовлення" << endl;
        cout << "6 - Скасувати останню дію" << endl;
        cout << "7 - Звіт" << endl;
        cout << "8 - Розвернути журнал" << endl;
        cout << "0 - Вийти" << endl;

        if (!cin.getline(buf, 256)) {
            break;
        }

        int action = -1;
        if (!parseUInt(buf, action)) {
            cout << "Помилка: введіть номер пункту меню." << endl;
            continue;
        }

        if (action == 0) {
            break;
        }
        cout << "Ваш вибір: " << action << endl;

        switch (action) {
            case 1: menuAddOrder(journal, repairQueue, actionHistory, nextOrderId); break;
            case 2: menuPrintJournal(journal, repairQueue); break;
            case 3: menuAssignOrder(repairQueue, currentMaster); break;
            case 4: menuCompleteOrder(journal, currentMaster); break;
            case 5: menuDeleteOrder(journal, repairQueue, actionHistory); break;
            case 6: menuUndo(journal, repairQueue, actionHistory); break;
            case 7: menuReport(journal, currentMaster); break;
            case 8: menuReverseJournal(journal); break;
            default:
                cout << "Помилка: пункту " << action << " немає в меню." << endl;
                break;
        }
    }

    // Очищаємо всю виділену динамічну пам'ять перед виходом
    freeOrderList(journal);
    freeQueue(repairQueue);
    freeActions(actionHistory);
    freeMasters(currentMaster);

    return 0;
}