/*Практична задача - "Сервісний центр: черга ремонтів"
Максімко Павло - СШІ-13*/

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

//Оголошую константи, щоб потім не передавати їх у функції як окремі параметри (розміри масивів char враховують '\0')
const int MAX_WORKERS = 5;
const int MIN_WORKERS = 1;
const int ID_START = 101;
const int MASTER_NAME = 24;
const int NAME = 16;
const int PHONE_NUMBER = 11;
const int SERIAL = 12;
const int PROBLEM_TEXT = 81;
const int LINE = 256;
const int YEAR_MAX = 2099;
const int YEAR_MIN = 2000;
const int MONTH_MAX = 12;
const int MONTH_MIN = 1;
const int DAY_MIN = 1;
const int INCHES_MIN = 19;
const int INCHES_MAX = 100;
const int MULT_MIN = 1;
const int MULT_MAX = 100;
//Межа вартості 100000.00 грн, записана в копійках
const int MONEY_LIMIT = 10000000;

//Значення переліку збігаються з номером, який вводить користувач, тому тип можна отримати простим приведенням
enum class DeviceType { PHONE = 1, LAPTOP, TV };

enum class Status { WAITING, REPAIR, DONE };

enum class ActionType { ADD, DELETE };

//Об'єднання: усі поля займають одну й ту саму пам'ять, а яке з них заповнене, визначає поле type замовлення
union DeviceInfo {
    int imei;
    char serial[SERIAL];
    int inches;
};

struct Money {
    int hrn;
    int kop;
};

struct Client {
    char name[NAME];
    char phone[PHONE_NUMBER];
};

struct Date {
    int day;
    int month;
    int year;
};

//Замовлення з вкладеними структурами Client, Date і Money
struct Order {
    int id;
    Client client;
    Date date;
    DeviceType type;
    DeviceInfo info;
    char problem[PROBLEM_TEXT];
    int priority;
    Money money;
    Status status;
    char master_name[MASTER_NAME];
};

//Вузол журналу: двозв'язний список, тому кожен вузол знає і попередній, і наступний
struct OrderNode {
    Order key;
    OrderNode *prev;
    OrderNode *next;
};

//Ініціалізуємо поля одразу, щоб новий журнал був порожнім, а не містив сміття
struct OrderList {
    OrderNode *head = nullptr;
    OrderNode *tail = nullptr;
    int size = 0;
};

//Вузол пріоритетної черги зберігає лише вказівник на замовлення з журналу, а не його копію
struct QNode {
    Order *order;
    QNode *next;
};

struct PrioQueue {
    QNode *head = nullptr;
};

//Майстри утворюють кільцевий список: next останнього майстра вказує на першого
struct Master {
    char master_name[MASTER_NAME];
    int repairs_done;
    Money money;
    Master *next;
};

//Запис стеку дій: вид дії та копія замовлення, щоб дію можна було скасувати
struct ANode {
    ActionType action_type;
    Order order_copy;
    ANode *next;
};

struct Action {
    ANode *top = nullptr;
};

//Вузол стеку чисел для обчислення оберненого польського запису
struct NumNode {
    Money value;
    NumNode *next;
};

//Переводимо гроші в копійки, щоб рахувати й порівнювати одним цілим числом без окремого переносу копійок
int toKop(const Money &m)
{
    return m.hrn * 100 + m.kop;
}

Money operator+(const Money &m1, const Money &m2)
{
    int hrn = m1.hrn + m2.hrn;
    int kop = m1.kop + m2.kop;
    //100 копійок - це вже 1 гривня, тому умова саме >= 100
    if(kop >= 100)
    {
        hrn++;
        kop -= 100;
    }
    return { hrn, kop };
}

Money operator-(const Money &m1, const Money &m2)
{
    int hrn = m1.hrn - m2.hrn;
    int kop = m1.kop - m2.kop;
    //Позичаємо 1 гривню, якщо копійок не вистачає
    if(kop < 0)
    {
        hrn--;
        kop += 100;
    }
    return { hrn, kop };
}

Money operator*(const Money &m, int count)
{
    int kop = toKop(m) * count;
    return { kop / 100, kop % 100 };
}

bool operator<(const Money &m1, const Money &m2)
{
    return toKop(m1) < toKop(m2);
}

bool operator>(const Money &m1, const Money &m2)
{
    return toKop(m1) > toKop(m2);
}

bool operator==(const Money &m1, const Money &m2)
{
    return toKop(m1) == toKop(m2);
}

//Формуємо рядок через sprintf, щоб setw перед вартістю вирівнював усе число разом з копійками
ostream &operator<<(ostream &os, const Money &m)
{
    char buffer[16];
    //%02d гарантує два знаки копійок: 5 копійок друкуються як .05, а не .5
    sprintf(buffer, "%d.%02d", m.hrn, m.kop);
    return os << buffer;
}

ostream &operator<<(ostream &os, const DeviceType &type)
{
    if(type == DeviceType::PHONE) return os << "PHONE";
    else if(type == DeviceType::LAPTOP) return os << "LAPTOP";
    else return os << "TV";
}

ostream &operator<<(ostream &os, const Status &status)
{
    if(status == Status::WAITING) return os << "WAITING";
    else if(status == Status::REPAIR) return os << "REPAIR";
    else return os << "DONE";
}

ostream &operator<<(ostream &os, const Date &d)
{
    char buffer[16];
    //Формуємо дату окремим рядком, щоб setfill('0') не залишився в потоці і не зіпсував наступні стовпці
    sprintf(buffer, "%02d.%02d.%04d", d.day, d.month, d.year);
    return os << buffer;
}

//Текст стовпця «Деталі» залежно від того, яке поле union заповнене
const char *infoText(const Order &o, char *buffer)
{
    if(o.type == DeviceType::PHONE) sprintf(buffer, "IMEI %06d", o.info.imei);
    else if(o.type == DeviceType::LAPTOP) sprintf(buffer, "SN %s", o.info.serial);
    else sprintf(buffer, "%d inch", o.info.inches);
    return buffer;
}

//Рядок журналу друкується одним виразом cout << order; left і right задають вирівнювання стовпців
ostream &operator<<(ostream &os, const Order &o)
{
    char info[32];
    return os << "| " << right << setw(3) << o.id << " | " << left << setw(15) << o.client.name << " | " << setw(10) << o.client.phone
    << " | " << o.date << " | " << setw(6) << o.type << " | " << setw(14) << infoText(o, info) << " | " << right << setw(2) << o.priority
    << " | " << left << setw(7) << o.status << " | " << right << setw(9) << o.money << " |" << endl;
}

//Прототипи функцій, щоб main міг викликати їх до того, як вони визначені нижче
int readLine(char *line, int size);
bool validInt(const char *line, int &value);
bool validName(const char *name, int max_length);
bool validPhone(const char *phone);
int validDate(const char *text, Date &date);
bool validSerial(const char *serial);
char **splitWords(const char *names, int &count);
void freeWords(char **&words, int &count);
Master *createMasters(char **words, int n);
OrderNode *pushOrder(OrderList &orders, const Order &o);
void popOrder(OrderList &orders, OrderNode *node);
void swapOrderNode(OrderNode *&a, OrderNode *&b);
void pushPrioOrder(QNode *o, PrioQueue &prio_orders);
Order *popPrioOrder(PrioQueue &prio_orders);
void removePrioOrder(PrioQueue &prio_orders, const Order *o);
void pushAction(Action &actions, ActionType type, const Order &order);
bool popAction(Action &actions, Order &o, ActionType &type);
void deleteAction(Action &actions);
void pushNum(NumNode *&top, const Money &value);
bool popNum(NumNode *&top, Money &value);
void deleteNums(NumNode *&top);
bool isOperator(const char *token);
int readNumber(const char *token, Money &m);
bool evalRPN(const char *expr, Money &res);
bool addOrder(OrderList &orders, int &repair_queue, PrioQueue &prio_orders, Action &actions, int &order_id);
void printJournal(const OrderList &orders, int repair_queue);
void giveOrder(PrioQueue &prio_orders, Master *&masters, int &repair_queue);
OrderNode *findById(const OrderList &orders, int id);
Master *findMaster(Master *masters, const char *master_name);
bool readId(int &id, bool &end_input);
void finishRepair(OrderList &orders, Master *masters, int id);
void deleteOrder(OrderList &orders, PrioQueue &prio_orders, int id, int &repair_queue, Action &actions);
void cancelAction(OrderList &orders, PrioQueue &prio_orders, int &repair_queue, Action &actions);
bool goesFirst(const Order *a, const Order *b);
void merge(Order **report, int left, int right, int mid);
void mergeSort(Order **report, int left, int right);
Money revenue(const OrderNode *p);
void report(const OrderList &orders, Master *masters);
void reverseJournal(OrderList &orders);
void freeMemory(OrderList &orders, PrioQueue &prio_orders, int &n, Master *&masters, Action &actions);
int menu(OrderList &orders, PrioQueue &prio_orders, int &n, int &repair_queue, Master *&masters, Action &actions);

int main()
{
    char line[LINE];
    int n;
    cout << "Кількість майстрів (від " << MIN_WORKERS << " до " << MAX_WORKERS << "): ";
    //За умовою кожне значення зчитується цілим рядком через cin.getline, а потім перевіряється
    if(readLine(line, LINE) != 1 || !validInt(line, n) || n < MIN_WORKERS || n > MAX_WORKERS)
    {
        cout << "Помилка: Кількість майстрів має бути цілим числом від " << MIN_WORKERS << " до " << MAX_WORKERS << "." << endl;
        return 1;
    }

    char names[LINE];
    cout << "Імена майстрів через пробіл: ";
    int count = 0;
    char **words = nullptr;
    if(readLine(names, LINE) == 1) words = splitWords(names, count);
    //Перевіряємо кількість імен і кожне ім'я окремо
    bool correct = (words != nullptr && count == n);
    for(int i = 0; correct && i < count; i++)
    {
        if(!validName(words[i], MASTER_NAME - 1)) correct = false;
    }
    if(!correct)
    {
        cout << "Помилка: Кількість імен має дорівнювати " << n << ", кожне ім'я з латинських літер, до " << MASTER_NAME - 1 << " символів." << endl;
        //Звільняємо пам'ять і при помилці, щоб уникнути її витоку
        freeWords(words, count);
        return 1;
    }
    //Порівнюємо кожну пару імен, щоб знайти повтори
    for(int i = 0; i < count; i++)
    {
        for(int j = i + 1; j < count; j++)
        {
            if(strcmp(words[i], words[j]) == 0)
            {
                cout << "Помилка: Імена майстрів не повинні повторюватися." << endl;
                freeWords(words, count);
                return 1;
            }
        }
    }

    //masters завжди вказує на майстра, який отримає наступне замовлення
    Master *masters = createMasters(words, n);
    freeWords(words, count);

    OrderList orders;
    PrioQueue prio_orders;
    Action actions;
    int repair_queue = 0;

    return menu(orders, prio_orders, n, repair_queue, masters, actions);
}

//Зчитуємо рядок через cin.getline: 1 - рядок зчитано, 0 - кінець вводу, -1 - рядок задовгий
int readLine(char *line, int size)
{
    line[0] = '\0';
    //Другий параметр getline - це розмір буфера
    cin.getline(line, size);
    if(cin.eof() && line[0] == '\0') return 0;
    if(cin.fail())
    {
        //Рядок не вмістився в буфер: скидаємо стан помилки і пропускаємо залишок рядка, щоб він не потрапив у наступне поле
        cin.clear();
        cin.ignore(10000, '\n');
        return -1;
    }
    //Прибираємо '\r', якщо ввід підготовлено у Windows
    int length = strlen(line);
    if(length > 0 && line[length - 1] == '\r') line[length - 1] = '\0';
    return 1;
}

//Рядок вважається цілим числом, якщо в ньому є лише цифри (і, можливо, знак та пробіли по краях)
bool validInt(const char *line, int &value)
{
    int i = 0;
    while(line[i] == ' ') i++;
    bool negative = false;
    if(line[i] == '-' || line[i] == '+')
    {
        negative = (line[i] == '-');
        i++;
    }
    int digits = 0;
    long long result = 0;
    //Приводимо char до unsigned char, щоб уникнути невизначеної поведінки функцій <cctype> для символів поза ASCII
    while(isdigit((unsigned char)line[i]))
    {
        result = result * 10 + (line[i] - '0');
        digits++;
        i++;
        //Обмежуємо кількість цифр, щоб число гарантовано вмістилося в int
        if(digits > 9) return false;
    }
    while(line[i] == ' ') i++;
    if(digits == 0 || line[i] != '\0') return false;
    value = (negative ? -(int)result : (int)result);
    return true;
}

bool validName(const char *name, int max_length)
{
    int length = strlen(name);
    if(length < 1 || length > max_length) return false;
    for(int i = 0; i < length; i++)
    {
        if(!isalpha((unsigned char)name[i])) return false;
    }
    return true;
}

bool validPhone(const char *phone)
{
    //Рівно 10 символів і перша цифра 0
    if(strlen(phone) != PHONE_NUMBER - 1 || phone[0] != '0') return false;
    for(int i = 0; i < PHONE_NUMBER - 1; i++)
    {
        if(!isdigit((unsigned char)phone[i])) return false;
    }
    return true;
}

//1 - коректна дата, 0 - неіснуюча дата, -1 - неправильний формат ДД.ММ.РРРР
int validDate(const char *text, Date &date)
{
    //Спочатку перевіряємо формат, а вже потім переводимо символи в числа
    if(strlen(text) != 10 || text[2] != '.' || text[5] != '.') return -1;
    for(int i = 0; i < 10; i++)
    {
        if(i != 2 && i != 5 && !isdigit((unsigned char)text[i])) return -1;
    }
    date.day = (text[0] - '0') * 10 + (text[1] - '0');
    date.month = (text[3] - '0') * 10 + (text[4] - '0');
    date.year = (text[6] - '0') * 1000 + (text[7] - '0') * 100 + (text[8] - '0') * 10 + (text[9] - '0');

    if(date.year < YEAR_MIN || date.year > YEAR_MAX) return 0;
    if(date.month < MONTH_MIN || date.month > MONTH_MAX) return 0;
    //Замість окремого case для кожного місяця зберігаємо кількість днів у масиві
    int days[MONTH_MAX] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    //Високосний рік: ділиться на 4, але не на 100, або ділиться на 400
    if((date.year % 4 == 0 && date.year % 100 != 0) || date.year % 400 == 0) days[1] = 29;
    if(date.day < DAY_MIN || date.day > days[date.month - 1]) return 0;
    return 1;
}

bool validSerial(const char *serial)
{
    int length = strlen(serial);
    if(length < 1 || length > SERIAL - 1) return false;
    for(int i = 0; i < length; i++)
    {
        //Серійний номер складається лише з великих латинських літер і цифр
        if(!isdigit((unsigned char)serial[i]) && !(serial[i] >= 'A' && serial[i] <= 'Z')) return false;
    }
    return true;
}

char **splitWords(const char *names, int &count)
{
    count = 0;
    //Створюємо копію рядка того самого розміру, оскільки функція strtok модифікує вхідний рядок, замінюючи роздільники на '\0'
    char names_copy[LINE];
    strcpy(names_copy, names);
    //Виділяємо місце на одне слово більше за максимум, щоб помітити зайве ім'я, не виходячи за межі масиву
    char **words = new char*[MAX_WORKERS + 1];
    char *t = strtok(names_copy, " ");
    while(t != NULL && count < MAX_WORKERS + 1)
    {
        //Виділяємо точний обсяг пам'яті під кожне окреме слово з урахуванням нуль-термінатора '\0'
        words[count] = new char[strlen(t) + 1];
        strcpy(words[count], t);
        count++;
        t = strtok(NULL, " ");
    }
    return words;
}

void freeWords(char **&words, int &count)
{
    if(!words) return;
    for(int i = 0; i < count; i++)
    {
        //Масиви створені через new[], тому звільняємо їх через delete[]
        delete[] words[i];
        words[i] = nullptr;
    }
    delete[] words;
    words = nullptr;
    count = 0;
    return;
}

Master *createMasters(char **words, int n)
{
    Master *first = nullptr;
    Master *last = nullptr;
    for(int i = 0; i < n; i++)
    {
        //Кожен майстер - окремий вузол, тому кожного можна буде звільнити окремим delete
        Master *m = new Master;
        strcpy(m->master_name, words[i]);
        m->repairs_done = 0;
        m->money = { 0, 0 };
        m->next = nullptr;
        if(!first) first = m;
        else last->next = m;
        last = m;
    }
    //Замикаємо кільце: після останнього майстра знову йде перший
    last->next = first;
    return first;
}

//Додаємо копію замовлення в кінець журналу і повертаємо адресу нового вузла
OrderNode *pushOrder(OrderList &orders, const Order &o)
{
    OrderNode *node = new OrderNode;
    node->key = o;
    node->prev = orders.tail;
    node->next = nullptr;
    if(orders.tail == nullptr)
    {
        orders.head = node;
        orders.tail = node;
    }
    else
    {
        orders.tail->next = node;
        orders.tail = node;
    }
    orders.size++;
    return node;
}

//Вилучаємо вузол з будь-якого місця журналу (голова, середина, хвіст) і звільняємо його
void popOrder(OrderList &orders, OrderNode *node)
{
    //Якщо попереднього немає, вузол був головою, тому голова зсувається на наступний
    if(node->prev) node->prev->next = node->next;
    else orders.head = node->next;
    //Якщо наступного немає, вузол був хвостом, тому хвіст зсувається на попередній
    if(node->next) node->next->prev = node->prev;
    else orders.tail = node->prev;
    delete node;
    node = nullptr;
    orders.size--;
    return;
}

//Подаємо вказівники за посиланням, щоб міняти самі поля вузла, а не їх копії
void swapOrderNode(OrderNode *&a, OrderNode *&b)
{
    OrderNode *t = a;
    a = b;
    b = t;
    return;
}

void pushPrioOrder(QNode *o, PrioQueue &prio_orders)
{
    //Новий вузол стає головою, якщо черга порожня або його пріоритет вищий за пріоритет голови
    if(!prio_orders.head || o->order->priority > prio_orders.head->order->priority)
    {
        o->next = prio_orders.head;
        prio_orders.head = o;
        return;
    }
    //Інакше стаємо за всіма замовленнями з таким самим або вищим пріоритетом, щоб рівні обслуговувались у порядку надходження
    QNode *p = prio_orders.head;
    while(p->next && p->next->order->priority >= o->order->priority) p = p->next;
    o->next = p->next;
    p->next = o;
    return;
}

//Знімаємо голову черги і повертаємо замовлення з найвищим пріоритетом
Order *popPrioOrder(PrioQueue &prio_orders)
{
    if(!prio_orders.head) return nullptr;

    QNode *t = prio_orders.head;
    Order *o = t->order;
    prio_orders.head = prio_orders.head->next;
    delete t;
    t = nullptr;
    return o;
}

//Прибираємо з черги конкретне замовлення (потрібно при видаленні та скасуванні додавання)
void removePrioOrder(PrioQueue &prio_orders, const Order *o)
{
    QNode *prev = nullptr;
    for(QNode *p = prio_orders.head; p; p = p->next)
    {
        if(p->order == o)
        {
            if(prev) prev->next = p->next;
            else prio_orders.head = p->next;
            delete p;
            p = nullptr;
            return;
        }
        prev = p;
    }
    return;
}

void pushAction(Action &actions, ActionType type, const Order &order)
{
    //Новий запис кладемо на вершину стеку, а попередня вершина стає наступним елементом
    actions.top = new ANode{ type, order, actions.top };
    return;
}

bool popAction(Action &actions, Order &o, ActionType &type)
{
    //Перевіряємо порожній стек, щоб не розіменувати nullptr
    if(!actions.top) return false;
    ANode *t = actions.top;
    o = t->order_copy;
    type = t->action_type;
    actions.top = t->next;
    delete t;
    t = nullptr;
    return true;
}

void deleteAction(Action &actions)
{
    //Спочатку зсуваємо вершину, і лише потім звільняємо старий вузол
    while(actions.top)
    {
        ANode *t = actions.top;
        actions.top = actions.top->next;
        delete t;
        t = nullptr;
    }
    return;
}

void pushNum(NumNode *&top, const Money &value)
{
    top = new NumNode{ value, top };
    return;
}

bool popNum(NumNode *&top, Money &value)
{
    if(!top) return false;
    NumNode *t = top;
    value = t->value;
    top = t->next;
    delete t;
    t = nullptr;
    return true;
}

void deleteNums(NumNode *&top)
{
    Money skip;
    while(popNum(top, skip));
    return;
}

bool isOperator(const char *token)
{
    //Операція - це рівно один символ +, - або *
    return (strlen(token) == 1 && (token[0] == '+' || token[0] == '-' || token[0] == '*'));
}

//Число: до 6 цифр цілої частини і до 2 цифр після крапки. 1 - число, 0 - не число або записано в неправильному форматі, -1 - понад 100000.00
int readNumber(const char *token, Money &m)
{
    int i = 0;
    m.hrn = 0;
    m.kop = 0;
    while(isdigit((unsigned char)token[i]))
    {
        if(i == 6) return 0;
        m.hrn = m.hrn * 10 + (token[i] - '0');
        i++;
    }
    if(i == 0) return 0;
    if(token[i] == '.')
    {
        i++;
        int digits = 0;
        while(isdigit((unsigned char)token[i]))
        {
            if(digits == 2) return 0;
            m.kop = m.kop * 10 + (token[i] - '0');
            digits++;
            i++;
        }
        if(digits == 0) return 0;
        //Одна цифра після крапки означає десятки копійок: 99.9 - це 99 грн 90 коп
        if(digits == 1) m.kop *= 10;
    }
    if(token[i] != '\0') return 0;
    if(toKop(m) > MONEY_LIMIT) return -1;
    return 1;
}

//Обчислюємо вираз в оберненому польському записі за допомогою стеку чисел
bool evalRPN(const char *expr, Money &res)
{
    NumNode *top = nullptr;
    int count = 0;
    bool empty = true;
    char token[LINE];
    //Ділимо вираз на токени вручну, бо expr - це const char* і strtok його змінити не може
    for(int i = 0; expr[i]; )
    {
        if(expr[i] == ' ')
        {
            i++;
            continue;
        }
        int length = 0;
        while(expr[i] && expr[i] != ' ') token[length++] = expr[i++];
        token[length] = '\0';
        empty = false;

        if(!isOperator(token))
        {
            Money value;
            int number = readNumber(token, value);
            if(number == 0)
            {
                cout << "Помилка у виразі: «" << token << "» не є числом або операцією, або записано в неправильному форматі." << endl;
                //При помилці звільняємо стек, щоб уникнути витоку пам'яті
                deleteNums(top);
                return false;
            }
            if(number == -1)
            {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                deleteNums(top);
                return false;
            }
            pushNum(top, value);
            count++;
            continue;
        }

        //Для будь-якої операції потрібні два числа зі стеку
        if(count < 2)
        {
            cout << "Помилка у виразі: для операції «" << token << "» недостатньо чисел." << endl;
            deleteNums(top);
            return false;
        }
        Money b, a;
        //Першим знімається правий операнд, бо він був доданий у стек останнім
        popNum(top, b);
        popNum(top, a);
        count -= 2;

        Money result;
        if(token[0] == '+') result = a + b;
        else if(token[0] == '-')
        {
            if(a < b)
            {
                cout << "Помилка у виразі: проміжний результат від'ємний." << endl;
                deleteNums(top);
                return false;
            }
            result = a - b;
        }
        else
        {
            //Правий операнд множення - кількість однакових деталей, тому ціле число від 1 до 100
            if(b.kop != 0 || b.hrn < MULT_MIN || b.hrn > MULT_MAX)
            {
                cout << "Помилка у виразі: множник має бути цілим числом від " << MULT_MIN << " до " << MULT_MAX << "." << endl;
                deleteNums(top);
                return false;
            }
            result = a * b.hrn;
        }
        //Межу перевіряємо після кожного кроку, інакше під час множення відбудеться переповнення int
        if(toKop(result) > MONEY_LIMIT)
        {
            cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
            deleteNums(top);
            return false;
        }
        pushNum(top, result);
        count++;
    }

    if(empty)
    {
        cout << "Помилка у виразі: порожній вираз." << endl;
        return false;
    }
    //Наприкінці в стеку має залишитися рівно одне число - результат
    if(count != 1)
    {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << count << ", а має бути одне." << endl;
        deleteNums(top);
        return false;
    }
    popNum(top, res);
    if(toKop(res) == 0)
    {
        cout << "Помилка у виразі: вартість не може дорівнювати 0.00 грн." << endl;
        return false;
    }
    return true;
}

//Повертаємо false лише при кінці вводу; некоректне поле просто скасовує додавання
bool addOrder(OrderList &orders, int &repair_queue, PrioQueue &prio_orders, Action &actions, int &order_id)
{
    char line[LINE];
    int input;
    int value;
    Order o;

    cout << "Ім'я клієнта: ";
    //Перевірка на кінець вводу, щоб програма не ввійшла в нескінченний цикл
    if((input = readLine(line, LINE)) == 0) return false;
    if(input < 0 || !validName(line, NAME - 1))
    {
        cout << "Помилка: Ім'я має містити від 1 до " << NAME - 1 << " латинських літер." << endl;
        return true;
    }
    strcpy(o.client.name, line);

    cout << "Телефон (10 цифр): ";
    if((input = readLine(line, LINE)) == 0) return false;
    if(input < 0 || !validPhone(line))
    {
        cout << "Помилка: Телефон має складатися з 10 цифр і починатися з 0." << endl;
        return true;
    }
    strcpy(o.client.phone, line);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if((input = readLine(line, LINE)) == 0) return false;
    int date = ((input < 0) ? -1 : validDate(line, o.date));
    if(date == -1)
    {
        cout << "Помилка: Дата має бути у форматі ДД.ММ.РРРР." << endl;
        return true;
    }
    if(date == 0)
    {
        cout << "Помилка: Некоректна дата." << endl;
        return true;
    }

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    if((input = readLine(line, LINE)) == 0) return false;
    if(input < 0 || !validInt(line, value) || value < 1 || value > 3)
    {
        cout << "Помилка: Тип пристрою має бути 1, 2 або 3." << endl;
        return true;
    }
    //Значення enum class збігаються з номером, тому достатньо приведення типу
    o.type = (DeviceType)value;

    //Запитуємо лише дані, що відповідають типу, і записуємо їх у відповідне поле union
    switch(o.type)
    {
        case DeviceType::PHONE:
            cout << "Останні 6 цифр IMEI: ";
            if((input = readLine(line, LINE)) == 0) return false;
            //Перевіряємо саме 6 цифр без знаку, бо ведучі нулі теж входять у IMEI
            if(input < 0 || strlen(line) != 6 || !isdigit((unsigned char)line[0]) || !validInt(line, value))
            {
                cout << "Помилка: Потрібно рівно 6 цифр." << endl;
                return true;
            }
            o.info.imei = value;
            break;
        case DeviceType::LAPTOP:
            cout << "Серійний номер: ";
            if((input = readLine(line, LINE)) == 0) return false;
            if(input < 0 || !validSerial(line))
            {
                cout << "Помилка: Серійний номер має містити від 1 до " << SERIAL - 1 << " великих латинських літер і цифр." << endl;
                return true;
            }
            strcpy(o.info.serial, line);
            break;
        case DeviceType::TV:
            cout << "Діагональ (дюйми): ";
            if((input = readLine(line, LINE)) == 0) return false;
            if(input < 0 || !validInt(line, value) || value < INCHES_MIN || value > INCHES_MAX)
            {
                cout << "Помилка: Діагональ має бути цілим числом від " << INCHES_MIN << " до " << INCHES_MAX << "." << endl;
                return true;
            }
            o.info.inches = value;
            break;
    }

    cout << "Опис несправності: ";
    if((input = readLine(line, LINE)) == 0) return false;
    //Довжину рахуємо в байтах: кирилична літера в UTF-8 займає 2 байти, тому до 40 кириличних літер
    if(input < 0 || strlen(line) < 1 || strlen(line) > PROBLEM_TEXT - 1)
    {
        cout << "Помилка: Опис має містити від 1 до " << PROBLEM_TEXT - 1 << " байтів." << endl;
        return true;
    }
    strcpy(o.problem, line);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if((input = readLine(line, LINE)) == 0) return false;
    if(input < 0 || !validInt(line, value) || value < 1 || value > 3)
    {
        cout << "Помилка: Пріоритет має бути 1, 2 або 3." << endl;
        return true;
    }
    o.priority = value;

    cout << "Вартість (обернений польський запис): ";
    if((input = readLine(line, LINE)) == 0) return false;
    if(input < 0)
    {
        cout << "Помилка у виразі: вираз задовгий." << endl;
        return true;
    }
    //Результат виразу одразу записується у вартість замовлення
    if(!evalRPN(line, o.money)) return true;

    //Номер видаємо лише коректному замовленню; лічильник тільки росте, тому номери не повторюються навіть після видалення
    o.id = order_id++;
    o.status = Status::WAITING;
    o.master_name[0] = '\0';
    OrderNode *node = pushOrder(orders, o);
    //У чергу кладемо адресу замовлення всередині вузла журналу, а не адресу локальної змінної o
    pushPrioOrder(new QNode{ &node->key, nullptr }, prio_orders);
    pushAction(actions, ActionType::ADD, o);
    repair_queue++;
    cout << "Замовлення №" << o.id << " додано: вартість " << o.money << " грн, у черзі на ремонт: " << repair_queue << "." << endl;
    return true;
}

void printJournal(const OrderList &orders, int repair_queue)
{
    if(!orders.head)
    {
        cout << "Журнал порожній." << endl;
        return;
    }
    printf("+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n");
    printf("|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n");
    printf("+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n");
    //Друкуємо саме замовлення p->key, а не вказівник p (інакше вивелась би адреса)
    for(OrderNode *p = orders.head; p; p = p->next) cout << p->key;
    printf("+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n");
    cout << "Усього замовлень: " << orders.size << ", у черзі на ремонт: " << repair_queue << endl;
    return;
}

//Подаємо вказівник на майстра за посиланням, щоб перехід до наступного майстра зберігся після виходу з функції
void giveOrder(PrioQueue &prio_orders, Master *&masters, int &repair_queue)
{
    Order *o = popPrioOrder(prio_orders);
    if(!o)
    {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }
    strcpy(o->master_name, masters->master_name);
    o->status = Status::REPAIR;
    repair_queue--;
    cout << "Замовлення №" << o->id << " (пріоритет " << o->priority << ") передано майстру " << masters->master_name << "." << endl;
    cout << "Несправність: " << o->problem << endl;
    cout << "У черзі залишилось: " << repair_queue << endl;
    //Переводимо вказівник на наступного майстра, а не копіюємо його дані поверх поточного
    masters = masters->next;
    return;
}

OrderNode *findById(const OrderList &orders, int id)
{
    for(OrderNode *p = orders.head; p; p = p->next)
    {
        if(p->key.id == id) return p;
    }
    return nullptr;
}

Master *findMaster(Master *masters, const char *master_name)
{
    //Обходимо кільце циклом do while, доки не повернемося до майстра, з якого почали
    Master *p = masters;
    do {
        if(strcmp(p->master_name, master_name) == 0) return p;
        p = p->next;
    } while(p != masters);
    return nullptr;
}

//Зчитуємо номер замовлення для пунктів 4 і 5
bool readId(int &id, bool &end_input)
{
    char line[LINE];
    cout << "Номер замовлення: ";
    int input = readLine(line, LINE);
    if(input == 0)
    {
        end_input = true;
        return false;
    }
    if(input < 0 || !validInt(line, id))
    {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return false;
    }
    return true;
}

void finishRepair(OrderList &orders, Master *masters, int id)
{
    OrderNode *node = findById(orders, id);
    //Перевіряємо nullptr, щоб програма не впала на неіснуючому номері
    if(!node)
    {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if(node->key.status == Status::WAITING)
    {
        cout << "Замовлення №" << id << " ще не передано майстру." << endl;
        return;
    }
    if(node->key.status == Status::DONE)
    {
        cout << "Замовлення №" << id << " уже завершено." << endl;
        return;
    }
    Master *master = findMaster(masters, node->key.master_name);
    if(master)
    {
        node->key.status = Status::DONE;
        master->money = master->money + node->key.money;
        master->repairs_done++;
        cout << "Ремонт замовлення №" << id << " завершено. Майстер " << master->master_name << ": виконано " << master->repairs_done << ", виручка " << master->money << " грн." << endl;
    }
    return;
}

void deleteOrder(OrderList &orders, PrioQueue &prio_orders, int id, int &repair_queue, Action &actions)
{
    OrderNode *node = findById(orders, id);
    if(!node)
    {
        cout << "Замовлення №" << id << " не знайдено." << endl;
        return;
    }
    if(node->key.status != Status::WAITING)
    {
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }
    //Спочатку прибираємо вказівник з черги і зберігаємо копію в стек, бо після popOrder вузла вже не буде
    removePrioOrder(prio_orders, &node->key);
    pushAction(actions, ActionType::DELETE, node->key);
    popOrder(orders, node);
    repair_queue--;
    cout << "Замовлення №" << id << " видалено. У журналі: " << orders.size << ", у черзі: " << repair_queue << "." << endl;
    return;
}

void cancelAction(OrderList &orders, PrioQueue &prio_orders, int &repair_queue, Action &actions)
{
    Order o;
    ActionType type;
    if(!popAction(actions, o, type))
    {
        cout << "Немає дій для скасування." << endl;
        return;
    }
    if(type == ActionType::ADD)
    {
        //Статус перевіряємо в самому журналі, бо копія в стеку завжди має статус WAITING
        OrderNode *node = findById(orders, o.id);
        if(!node)
        {
            cout << "Додавання замовлення №" << o.id << " скасувати неможливо: воно вже видалене." << endl;
            return;
        }
        if(node->key.status != Status::WAITING)
        {
            cout << "Додавання замовлення №" << o.id << " скасувати неможливо: його вже передано майстру." << endl;
            return;
        }
        removePrioOrder(prio_orders, &node->key);
        popOrder(orders, node);
        repair_queue--;
        cout << "Скасовано додавання замовлення №" << o.id << ": його видалено з журналу і черги." << endl;
    }
    else
    {
        //Повертаємо замовлення в кінець журналу і в чергу за його пріоритетом
        OrderNode *node = pushOrder(orders, o);
        pushPrioOrder(new QNode{ &node->key, nullptr }, prio_orders);
        repair_queue++;
        cout << "Скасовано видалення замовлення №" << o.id << ": його повернуто в кінець журналу і в чергу." << endl;
    }
    return;
}

//Порядок звіту: за спаданням вартості, а за рівної вартості - за зростанням номера
bool goesFirst(const Order *a, const Order *b)
{
    if(a->money > b->money) return true;
    if(a->money < b->money) return false;
    return a->id < b->id;
}

void merge(Order **report, int left, int right, int mid)
{
    int i = left;
    int j = mid + 1;
    int k = 0;
    //Тимчасовий динамічний масив вказівників: міняємо лише вказівники, самі замовлення в журналі не змінюються
    Order **r = new Order*[right - left + 1];

    //На кожному кроці беремо рівно один елемент - з лівої або з правої половини
    while(i <= mid && j <= right)
    {
        if(goesFirst(report[j], report[i])) r[k++] = report[j++];
        else r[k++] = report[i++];
    }
    while(i <= mid) r[k++] = report[i++];
    while(j <= right) r[k++] = report[j++];

    for(int p = 0; p < k; p++) report[left + p] = r[p];
    //Звільняємо тимчасовий масив і обнулюємо його адресу
    delete[] r;
    r = nullptr;
    return;
}

void mergeSort(Order **report, int left, int right)
{
    if(left >= right) return;

    int mid = left + (right - left) / 2;

    mergeSort(report, left, mid);
    mergeSort(report, mid + 1, right);
    merge(report, left, right, mid);
    return;
}

//Рекурсивно рахуємо виручку: вартість поточного завершеного замовлення + виручка решти списку
Money revenue(const OrderNode *p)
{
    //База рекурсії: кінець списку
    if(!p) return { 0, 0 };
    //Крок рекурсії йде до p->next, інакше рекурсія була б нескінченною
    Money rest = revenue(p->next);
    if(p->key.status == Status::DONE) return p->key.money + rest;
    else return rest;
}

void report(const OrderList &orders, Master *masters)
{
    if(!orders.head) cout << "Журнал порожній." << endl;
    else
    {
        //Динамічний масив вказівників на замовлення журналу розміром із журнал
        Order **report = new Order*[orders.size];
        int i = 0;
        for(OrderNode *p = orders.head; p; p = p->next) report[i++] = &p->key;

        mergeSort(report, 0, orders.size - 1);

        cout << "Замовлення за вартістю:" << endl;
        for(i = 0; i < orders.size; i++)
        {
            cout << "  №" << report[i]->id << right << setw(11) << report[i]->money << " грн  " << report[i]->status << endl;
        }
        //Масив уже відсортований, тому найдорожче замовлення перше, а найдешевше - останнє
        cout << "Різниця між найдорожчим і найдешевшим: " << report[0]->money - report[orders.size - 1]->money << " грн" << endl;
        //Звільняємо лише сам масив вказівників: вузли журналу належать журналу
        delete[] report;
        report = nullptr;
    }
    cout << "Виручка за завершеними ремонтами: " << revenue(orders.head) << " грн" << endl;

    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    //Рухаємо локальний вказівник p, щоб не змінити, хто отримає наступне замовлення
    Master *p = masters;
    do {
        cout << "  " << left << setw(12) << p->master_name << " виконано: " << p->repairs_done << ", виручка: " << p->money << " грн" << endl;
        p = p->next;
    } while(p != masters);
    cout << right;
    return;
}

void reverseJournal(OrderList &orders)
{
    if(!orders.head)
    {
        cout << "Журнал порожній." << endl;
        return;
    }
    for(OrderNode *p = orders.head; p; )
    {
        //Запам'ятовуємо наступний вузол до обміну, бо після обміну p->next вказуватиме назад
        OrderNode *n = p->next;
        swapOrderNode(p->prev, p->next);
        p = n;
    }
    swapOrderNode(orders.head, orders.tail);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << orders.head->key.id << ", останнім №" << orders.tail->key.id << "." << endl;
    return;
}

//Для уникнення витоку пам'яті звільняємо всі динамічні структури в одній функції
void freeMemory(OrderList &orders, PrioQueue &prio_orders, int &n, Master *&masters, Action &actions)
{
    deleteAction(actions);
    //Чергу звільняємо раніше за журнал, бо вона зберігає вказівники на замовлення з журналу
    while(popPrioOrder(prio_orders));
    while(orders.head)
    {
        OrderNode *p = orders.head;
        orders.head = orders.head->next;
        delete p;
        p = nullptr;
    }
    orders.tail = nullptr;
    orders.size = 0;
    //Кільце не має кінця, тому видаляємо рівно n майстрів
    for(int i = 0; i < n; i++)
    {
        Master *p = masters;
        masters = masters->next;
        delete p;
        p = nullptr;
    }
    masters = nullptr;
    n = 0;
    return;
}

int menu(OrderList &orders, PrioQueue &prio_orders, int &n, int &repair_queue, Master *&masters, Action &actions)
{
    //Лічильник номерів замовлень починається зі 101
    int order_id = ID_START;
    char line[LINE];
    do {
        cout << "========== МЕНЮ ==========" << endl;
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

        int input = readLine(line, LINE);
        //Обробляємо кінець потоку введення, щоб коректно звільнити пам'ять і завершити роботу
        if(input == 0)
        {
            freeMemory(orders, prio_orders, n, masters, actions);
            return 0;
        }
        int action;
        //Некоректний вибір не завершує програму: виводимо помилку і показуємо меню знову
        if(input < 0 || !validInt(line, action))
        {
            cout << "Помилка: Некоректно введений вибір." << endl;
            continue;
        }

        int id;
        bool end_input = false;
        switch(action)
        {
            case 1:
                if(!addOrder(orders, repair_queue, prio_orders, actions, order_id)) end_input = true;
                break;
            case 2:
                printJournal(orders, repair_queue);
                break;
            case 3:
                giveOrder(prio_orders, masters, repair_queue);
                break;
            case 4:
                if(readId(id, end_input)) finishRepair(orders, masters, id);
                break;
            case 5:
                if(readId(id, end_input)) deleteOrder(orders, prio_orders, id, repair_queue, actions);
                break;
            case 6:
                cancelAction(orders, prio_orders, repair_queue, actions);
                break;
            case 7:
                report(orders, masters);
                break;
            case 8:
                reverseJournal(orders);
                break;
            case 0:
                cout << "До побачення!" << endl;
                //Звільняємо динамічну пам'ять перед завершенням програми, щоб уникнути її витоку
                freeMemory(orders, prio_orders, n, masters, actions);
                return 0;
            default:
                cout << "Помилка: Пункту " << action << " немає в меню." << endl;
                continue;
        }
        //Кінець вводу посеред пункту меню - теж звільняємо пам'ять і виходимо
        if(end_input)
        {
            freeMemory(orders, prio_orders, n, masters, actions);
            return 0;
        }
    } while(true);
}
