/*
 * Задача: practice_task_1 (Сервісний центр: черга ремонтів)
 * Автор: Сачковський Андрій
 * Група: AI-11
 */
#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>
using namespace std;

enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionType { ADD, REMOVE };

struct Money { int hrn; int kop; };

int toKop(const Money &suma) { return suma.hrn * 100 + suma.kop; }
Money fromKop(long long k) { Money suma; suma.hrn = k / 100; suma.kop = k % 100; return suma; }
//преревантажеення операторів для моней 
Money operator+(const Money &a, const Money &b) { return fromKop(toKop(a) + toKop(b)); }
Money operator-(const Money &a, const Money &b) { return fromKop(toKop(a) - toKop(b)); }
Money operator*(const Money &a, int n)          { return fromKop((long long)toKop(a) * n); }
bool  operator<(const Money &a, const Money &b) { return toKop(a) < toKop(b); }

ostream &operator<<(ostream &os, const Money &suma) {
    os << suma.hrn << "." << setw(2) << setfill('0') << suma.kop << setfill(' ');
    return os;
}

struct Date { int day; int month; int year; };
struct Client { char name[16]; char phone[11]; };
union DeviceInfo { int imei; char serial[12]; int inches; };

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
//ЗАМОВЛЕННЯ
ostream &operator<<(ostream &os, const Order &zam) {
    char dataTekst[11];
    sprintf(dataTekst, "%02d.%02d.%04d", zam.date.day, zam.date.month, zam.date.year);

    char vyd[7];
    char detali[20];
    if (zam.type == DeviceType::PHONE) {
        strcpy(vyd, "PHONE");
        sprintf(detali, "IMEI %06d", zam.info.imei);
    } else if (zam.type == DeviceType::LAPTOP) {
        strcpy(vyd, "LAPTOP");
        sprintf(detali, "SN %s", zam.info.serial);
    } else {
        strcpy(vyd, "TV");
        sprintf(detali, "%d inch", zam.info.inches);
    }

    char stan[8];
    if (zam.status == Status::WAITING)     strcpy(stan, "WAITING");
    else if (zam.status == Status::REPAIR) strcpy(stan, "REPAIR");
    else                                 strcpy(stan, "DONE");

    char tsina[16];
    sprintf(tsina, "%d.%02d", zam.price.hrn, zam.price.kop);

    os << "| " << right << setw(3) << zam.id << " | "
       << left  << setw(15) << zam.client.name << " | "
       << setw(10) << zam.client.phone << " | "
       << setw(10) << dataTekst << " | "
       << setw(6)  << vyd << " | "
       << setw(14) << detali << " | "
       << right << setw(2) << zam.priority << " | "
       << left  << setw(7) << stan << " | "
       << right << setw(9) << tsina << " |";
    return os;
}

//ЖУРНАЛ
struct OrderNode { Order data; OrderNode *prev; OrderNode *next; };
struct OrderList { OrderNode *head; OrderNode *tail; int size; };

void journalPushBack(OrderList &spysok, const Order &zam) {
    OrderNode *n = new OrderNode;
    n->data = zam;
    n->next = nullptr;
    n->prev = spysok.tail;
    if (spysok.tail != nullptr) spysok.tail->next = n;
    else                      spysok.head = n;
    spysok.tail = n;
    spysok.size++;
}

OrderNode *findById(const OrderList &spysok, int nomerZam) {
    OrderNode *p = spysok.head;
    while (p != nullptr) {
        if (p->data.id == nomerZam) return p;
        p = p->next;
    }
    return nullptr;
}

void journalRemove(OrderList &spysok, OrderNode *p) {
    OrderNode *liviy  = p->prev;
    OrderNode *praviy = p->next;
    if (liviy != nullptr)  liviy->next = praviy;
    else                  spysok.head = praviy;
    if (praviy != nullptr) praviy->prev = liviy;
    else                  spysok.tail = liviy;
    delete p;
    spysok.size--;
}

Money revenue(const OrderNode *p) {
    if (p == nullptr) return {0, 0};
    Money reshta = revenue(p->next);  
    if (p->data.status == Status::DONE)
        return p->data.price + reshta;
    return reshta;
}

void journalReverse(OrderList &spysok) {
    OrderNode *p = spysok.head;
    while (p != nullptr) {
        OrderNode *t = p->next;
        p->next = p->prev; 
        p->prev = t;
        p = t;
    }
    OrderNode *t = spysok.head; 
    spysok.head = spysok.tail;
    spysok.tail = t;
}

void journalFree(OrderList &spysok) {
    while (spysok.head != nullptr) {
        OrderNode *t = spysok.head;
        spysok.head = t->next;
        delete t;
    }
    spysok.tail = nullptr;
    spysok.size = 0;
}

//ЧЕРГА
struct QNode { Order *order; QNode *next; };

void queueInsert(QNode *&cherga, Order *zam) {
    QNode *n = new QNode;
    n->order = zam;
    if (cherga == nullptr || cherga->order->priority < zam->priority) {
        n->next = cherga;
        cherga = n;
        return;
    }
    QNode *p = cherga;
    while (p->next != nullptr && p->next->order->priority >= zam->priority)
        p = p->next;
    n->next = p->next;
    p->next = n;
}
//взяти
Order *queuePopFront(QNode *&cherga) {
    if (cherga == nullptr) return nullptr;
    QNode *t = cherga;
    Order *zam = t->order;
    cherga = t->next;
    delete t;
    return zam;
}
//прибрати
void queueRemove(QNode *&cherga, Order *zam) {
    if (cherga == nullptr) return;
    if (cherga->order == zam) {
        QNode *t = cherga;
        cherga = cherga->next;
        delete t;
        return;
    }
    QNode *p = cherga;
    while (p->next != nullptr && p->next->order != zam)
        p = p->next;
    if (p->next != nullptr) {
        QNode *t = p->next;
        p->next = t->next;
        delete t;
    }
}

int queueSize(QNode *cherga) {
    int kilk = 0;
    while (cherga != nullptr) { kilk++; cherga = cherga->next; }
    return kilk;
}

void queueFree(QNode *&cherga) {
    while (cherga != nullptr) { QNode *t = cherga; cherga = cherga->next; delete t; }
}

//СТЕК ДІЙ
struct Action { ActionType type; Order order; Action *next; };

void actionPush(Action *&vershyna, ActionType vyd, const Order &zam) {
    Action *a = new Action;
    a->type = vyd;
    a->order = zam;
    a->next = vershyna;
    vershyna = a;
}

bool actionPop(Action *&vershyna, ActionType &vyd, Order &zam) {
    if (vershyna == nullptr) return false;
    Action *t = vershyna;
    vyd = t->type;
    zam = t->order;
    vershyna = t->next;
    delete t;
    return true;
}

void actionsFree(Action *&vershyna) {
    while (vershyna != nullptr) { Action *t = vershyna; vershyna = vershyna->next; delete t; }
}

//ОПЗ
struct NumNode { long long kop; NumNode *next; };

void numPush(NumNode *&vershyna, long long x) {
    NumNode *n = new NumNode;
    n->kop = x;
    n->next = vershyna;
    vershyna = n;
}

long long numPop(NumNode *&vershyna) {
    NumNode *t = vershyna;
    long long x = t->kop;
    vershyna = t->next;
    delete t;
    return x;
}

void numFree(NumNode *&vershyna) {
    while (vershyna != nullptr) numPop(vershyna);
}
//перевірка числа користовача 
bool parseNumber(const char *s, long long &kop) {
    int i = 0, tsyfrTsili = 0, tsyfrDrob = 0;
    long long hrn = 0, k = 0;
    while (isdigit(s[i])) { hrn = hrn * 10 + (s[i] - '0'); tsyfrTsili++; i++; }
    if (tsyfrTsili == 0 || tsyfrTsili > 6) return false;
    if (s[i] == '.') {
        i++;
        while (isdigit(s[i])) { k = k * 10 + (s[i] - '0'); tsyfrDrob++; i++; }
        if (tsyfrDrob == 0 || tsyfrDrob > 2) return false;
        if (tsyfrDrob == 1) k *= 10;      
    }
    if (s[i] != '\0') return false;
    kop = hrn * 100 + k;
    return true;
}

bool evalRPN(const char *vyraz, Money &rezultat) {
    const long long MEZHA = 10000000; 
    char bufer[300];
    strcpy(bufer, vyraz);
    NumNode *stan = nullptr;
    int kilk = 0;

    char *slovoViraz = strtok(bufer, " ");
    if (slovoViraz == nullptr) {
        cout << "Помилка у виразі: порожній вираз." << endl;
        return false;
    }
    while (slovoViraz != nullptr) {
        long long x;
        if (parseNumber(slovoViraz, x)) { 
            if (x > MEZHA) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                numFree(stan); return false;
            }
            numPush(stan, x);
            kilk++;
        }
        else if (strcmp(slovoViraz, "+") == 0 || strcmp(slovoViraz, "-") == 0 || strcmp(slovoViraz, "*") == 0) {
            if (kilk < 2) {
                cout << "Помилка у виразі: для операції «" << slovoViraz << "» бракує чисел." << endl;
                numFree(stan); return false;
            }
            long long b = numPop(stan);
            long long a = numPop(stan);
            kilk -= 2;
            long long r;
            if (slovoViraz[0] == '+') r = a + b;
            else if (slovoViraz[0] == '-') {
                r = a - b;
                if (r < 0) {
                    cout << "Помилка у виразі: проміжний результат від'ємний." << endl;
                    numFree(stan); return false;
                }
            } else {
                if (b % 100 != 0 || b < 100 || b > 10000) {   // множник 1..100, ціле
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100." << endl;
                    numFree(stan); return false;
                }
                r = a * (b / 100);
            }
            if (r > MEZHA) {
                cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
                numFree(stan); return false;
            }
            numPush(stan, r);
            kilk++;
        }
        else {
            cout << "Помилка у виразі: «" << slovoViraz << "» не є числом або операцією." << endl;
            numFree(stan); return false;
        }
        slovoViraz = strtok(nullptr, " ");
    }

    if (kilk != 1) {
        cout << "Помилка у виразі: у стеку залишилось чисел: " << kilk << ", а має бути одне." << endl;
        numFree(stan); return false;
    }
    long long vidpovid = numPop(stan);
    if (vidpovid == 0) {
        cout << "Помилка у виразі: вартість не може дорівнювати 0.00." << endl;
        return false;
    }
    rezultat = fromKop(vidpovid);
    return true;
}

//МАЙСТРИ
struct Master { char name[24]; int done; Money revenue; Master *next; };


bool readMasters(char imena[5][24], int &n) {
    char ryadok[200];
    cout << "Кількість майстрів (від 1 до 5): ";
    if (!cin.getline(ryadok, 200)) return false;
    if (strlen(ryadok) != 1 || ryadok[0] < '1' || ryadok[0] > '5') {
        cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5." << endl;
        return false;
    }
    n = ryadok[0] - '0';

    cout << "Імена майстрів через пробіл: ";
    if (!cin.getline(ryadok, 200)) return false;
    int kilk = 0;
    char *slovo = strtok(ryadok, " ");
    while (slovo != nullptr) {
        kilk++;
        if (kilk > n) break;
        int dovzh = strlen(slovo);
        bool dobre = (dovzh <= 23);
        for (int i = 0; i < dovzh; i++)
            if (!((slovo[i] >= 'a' && slovo[i] <= 'z') || (slovo[i] >= 'A' && slovo[i] <= 'Z'))) dobre = false;
        if (!dobre) break;
        if (slovo[0] < 'A' || slovo[0] > 'Z') {    
            cout << "Помилка: ім'я майстра має починатися з великої літери." << endl;
            return false;
        }
        strcpy(imena[kilk - 1], slovo);
        slovo = strtok(nullptr, " ");
    }
    if (kilk != n || slovo != nullptr) {
        cout << "Помилка: кількість імен має дорівнювати " << n
             << ", кожне ім'я з латинських літер, до 23 символів." << endl;
        return false;
    }
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (strcmp(imena[i], imena[j]) == 0) {
                cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
                return false;
            }
    return true;
}
//кільце
Master *ringCreate(char imena[5][24], int n) {
    Master *pershyi = nullptr;
    Master *ostanniy = nullptr;
    for (int i = 0; i < n; i++) {
        Master *maystr = new Master;
        strcpy(maystr->name, imena[i]);
        maystr->done = 0;
        maystr->revenue = {0, 0};
        maystr->next = nullptr;
        if (pershyi == nullptr) pershyi = maystr;
        else                  ostanniy->next = maystr;
        ostanniy = maystr;
    }
    ostanniy->next = pershyi;
    return pershyi;
}

Master *ringFind(Master *pochatok, const char *imya) {
    Master *p = pochatok;
    do {
        if (strcmp(p->name, imya) == 0) return p;
        p = p->next;
    } while (p != pochatok);
    return nullptr;
}

// знищити кільце з другого
void ringFree(Master *&pochatok) {
    if (pochatok == nullptr) return;
    Master *p = pochatok->next;
    while (p != pochatok) {  
        Master *t = p;
        p = p->next;
        delete t;
    }
    delete pochatok;
    pochatok = nullptr;
}
//Додаємо замовлення
void point1(OrderList &zhurnal, QNode *&cherga, Action *&stek, int &nomer) {
    Order zam;
    char ryadok[300];

    cout << "Ім'я клієнта: ";
    if (!cin.getline(ryadok, 300)) return;
    int dovzh = strlen(ryadok);
    bool dobre = (dovzh >= 1 && dovzh <= 15);
    for (int i = 0; i < dovzh; i++)
        if (!((ryadok[i] >= 'a' && ryadok[i] <= 'z') || (ryadok[i] >= 'A' && ryadok[i] <= 'Z')))
            dobre = false;
    if (!dobre) {
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
        return;
    }
    strcpy(zam.client.name, ryadok);

    cout << "Телефон (10 цифр): ";
    if (!cin.getline(ryadok, 300)) return;
    dobre = (strlen(ryadok) == 10 && ryadok[0] == '0');
    for (int i = 0; i < 10 && dobre; i++)
        if (!isdigit(ryadok[i])) dobre = false;
    if (!dobre) {
        cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
        return;
    }
    strcpy(zam.client.phone, ryadok);

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    if (!cin.getline(ryadok, 300)) return;
    dobre = (strlen(ryadok) == 10 && ryadok[2] == '.' && ryadok[5] == '.');
    for (int i = 0; i < 10 && dobre; i++)
        if (i != 2 && i != 5 && !isdigit(ryadok[i])) dobre = false;
    if (!dobre) {
        cout << "Помилка: дата має бути у форматі ДД.ММ.РРРР." << endl;
        return;
    }
    int den   = (ryadok[0] - '0') * 10 + (ryadok[1] - '0');
    int misyats = (ryadok[3] - '0') * 10 + (ryadok[4] - '0');
    int rik  = (ryadok[6] - '0') * 1000 + (ryadok[7] - '0') * 100 + (ryadok[8] - '0') * 10 + (ryadok[9] - '0');
    int maxDen = 31;
    if (misyats == 4 || misyats == 6 || misyats == 9 || misyats == 11) maxDen = 30;
    if (misyats == 2) {
        if ((rik % 4 == 0 && rik % 100 != 0) || rik % 400 == 0) maxDen = 29;
        else maxDen = 28;
    }
    if (rik < 2000 || rik > 2099 || misyats < 1 || misyats > 12 || den < 1 || den > maxDen) {
        cout << "Помилка: некоректна дата." << endl;
        return;
    }
    zam.date.day = den;
    zam.date.month = misyats;
    zam.date.year = rik;

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    if (!cin.getline(ryadok, 300)) return;
    if (strlen(ryadok) != 1 || ryadok[0] < '1' || ryadok[0] > '3') {
        cout << "Помилка: тип пристрою має бути 1, 2 або 3." << endl;
        return;
    }
    zam.type = (DeviceType)(ryadok[0] - '0');

    if (zam.type == DeviceType::PHONE) {
        cout << "Останні 6 цифр IMEI: ";
        if (!cin.getline(ryadok, 300)) return;
        dobre = (strlen(ryadok) == 6);
        for (int i = 0; i < 6 && dobre; i++)
            if (!isdigit(ryadok[i])) dobre = false;
        if (!dobre) {
            cout << "Помилка: потрібно рівно 6 цифр." << endl;
            return;
        }
        zam.info.imei = 0;
        for (int i = 0; i < 6; i++)
            zam.info.imei = zam.info.imei * 10 + (ryadok[i] - '0');
    }
    else if (zam.type == DeviceType::LAPTOP) {
        cout << "Серійний номер: ";
        if (!cin.getline(ryadok, 300)) return;
        dovzh = strlen(ryadok);
        dobre = (dovzh >= 1 && dovzh <= 11);
        for (int i = 0; i < dovzh; i++)
            if (!((ryadok[i] >= 'A' && ryadok[i] <= 'Z') || isdigit(ryadok[i]))) dobre = false;
        if (!dobre) {
            cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр." << endl;
            return;
        }
        strcpy(zam.info.serial, ryadok);
    }
    else {
        cout << "Діагональ (дюйми): ";
        if (!cin.getline(ryadok, 300)) return;
        dovzh = strlen(ryadok);
        dobre = (dovzh >= 2 && dovzh <= 3);
        for (int i = 0; i < dovzh && dobre; i++)
            if (!isdigit(ryadok[i])) dobre = false;
        int dyuimy = 0;
        if (dobre)
            for (int i = 0; i < dovzh; i++)
                dyuimy = dyuimy * 10 + (ryadok[i] - '0');
        if (!dobre || dyuimy < 19 || dyuimy > 100) {
            cout << "Помилка: діагональ має бути цілим числом від 19 до 100." << endl;
            return;
        }
        zam.info.inches = dyuimy;
    }

    cout << "Опис несправності: ";
    if (!cin.getline(ryadok, 300)) return;
    dovzh = strlen(ryadok);
    if (dovzh < 1 || dovzh > 80) {
        cout << "Помилка: опис має містити від 1 до 80 байтів." << endl;
        return;
    }
    strcpy(zam.problem, ryadok);

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if (!cin.getline(ryadok, 300)) return;
    if (strlen(ryadok) != 1 || ryadok[0] < '1' || ryadok[0] > '3') {
        cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl;
        return;
    }
    zam.priority = ryadok[0] - '0';

    cout << "Вартість (обернений польський запис): ";
    if (!cin.getline(ryadok, 300)) return;
    if (!evalRPN(ryadok, zam.price)) return;

    zam.id = nomer++;
    zam.status = Status::WAITING;
    zam.master[0] = '\0';

    journalPushBack(zhurnal, zam); 
    queueInsert(cherga, &zhurnal.tail->data); 
    actionPush(stek, ActionType::ADD, zam);

    cout << "Замовлення №" << zam.id << " додано: вартість " << zam.price
         << " грн, у черзі на ремонт: " << queueSize(cherga) << "." << endl;
}

//Друк замовлення
void point2(const OrderList &zhurnal, QNode *cherga) {
    if (zhurnal.head == nullptr) {
        cout << "Журнал порожній." << endl;
        return;
    }
    const char *ryadok = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
    cout << ryadok << endl;
    cout << "|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |" << endl;
    cout << ryadok << endl;
    OrderNode *p = zhurnal.head;
    while (p != nullptr) {
        cout << p->data << endl;
        p = p->next;
    }
    cout << ryadok << endl;
    cout << "Усього замовлень: " << zhurnal.size
         << ", у черзі на ремонт: " << queueSize(cherga) << endl;
}

//Видаємо замовлення майстру
void point3(QNode *&cherga, Master *&master) {
    Order *zam = queuePopFront(cherga);
    if (zam == nullptr) {
        cout << "Черга на ремонт порожня." << endl;
        return;
    }
    zam->status = Status::REPAIR;
    strcpy(zam->master, master->name); 
    cout << "Замовлення №" << zam->id << " (пріоритет " << zam->priority
         << ") передано майстру " << master->name << "." << endl;
    cout << "Несправність: " << zam->problem << endl;
    cout << "У черзі залишилось: " << queueSize(cherga) << endl;

    master = master->next;
}

//завершення ремонту
void point4(OrderList &zhurnal, Master *master) {
    char ryadok[100];
    cout << "Номер замовлення: ";
    if (!cin.getline(ryadok, 100)) return;

    int dovzh = strlen(ryadok);
    bool dobre = (dovzh >= 1 && dovzh <= 9);
    for (int i = 0; i < dovzh; i++)
        if (!isdigit(ryadok[i])) dobre = false;
    if (!dobre) {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }
    int nomerZam = 0;
    for (int i = 0; i < dovzh; i++)
        nomerZam = nomerZam * 10 + (ryadok[i] - '0');
    OrderNode *vuzol = findById(zhurnal, nomerZam);
    if (vuzol == nullptr) {
        cout << "Замовлення №" << nomerZam << " не знайдено." << endl;
        return;
    }
    Order &zam = vuzol->data;


    if (zam.status == Status::WAITING) {
        cout << "Замовлення №" << nomerZam << " ще не передано майстру." << endl;
        return;
    }
    if (zam.status == Status::DONE) {
        cout << "Замовлення №" << nomerZam << " уже завершено." << endl;
        return;
    }

    zam.status = Status::DONE;
    Master *maystr = ringFind(master, zam.master);
    maystr->done++;
    maystr->revenue = maystr->revenue + zam.price;

    cout << "Ремонт замовлення №" << nomerZam << " завершено. Майстер " << maystr->name
         << ": виконано " << maystr->done << ", виручка " << maystr->revenue << " грн." << endl;
}

//дидалити замовлення
void point5(OrderList &zhurnal, QNode *&cherga, Action *&stek) {
    char ryadok[100];
    cout << "Номер замовлення: ";
    if (!cin.getline(ryadok, 100)) return;

    int dovzh = strlen(ryadok);
    bool dobre = (dovzh >= 1 && dovzh <= 9);
    for (int i = 0; i < dovzh; i++)
        if (!isdigit(ryadok[i])) dobre = false;
    if (!dobre) {
        cout << "Помилка: номер замовлення має бути цілим числом." << endl;
        return;
    }
    int nomerZam = 0;
    for (int i = 0; i < dovzh; i++)
        nomerZam = nomerZam * 10 + (ryadok[i] - '0');

    OrderNode *vuzol = findById(zhurnal, nomerZam);
    if (vuzol == nullptr) {
        cout << "Замовлення №" << nomerZam << " не знайдено." << endl;
        return;
    }
    if (vuzol->data.status != Status::WAITING) {
        cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
        return;
    }

    Order kopiya = vuzol->data;
    queueRemove(cherga, &vuzol->data); 
    journalRemove(zhurnal, vuzol); 
    actionPush(stek, ActionType::REMOVE, kopiya);

    cout << "Замовлення №" << nomerZam << " видалено. У журналі: " << zhurnal.size
         << ", у черзі: " << queueSize(cherga) << "." << endl;
}

// скасувати останю дію
void point6(OrderList &zhurnal, QNode *&cherga, Action *&stek) {
    ActionType vyd;
    Order zam;
    if (!actionPop(stek, vyd, zam)) {
        cout << "Немає дій для скасування." << endl;
        return;
    }

    if (vyd == ActionType::ADD) {
        
        OrderNode *vuzol = findById(zhurnal, zam.id);
        if (vuzol == nullptr || vuzol->data.status != Status::WAITING) {
            cout << "Додавання замовлення №" << zam.id
                 << " скасувати неможливо: його вже передано майстру." << endl;
            return;
        }
        queueRemove(cherga, &vuzol->data);
        journalRemove(zhurnal, vuzol);
        cout << "Скасовано додавання замовлення №" << zam.id
             << ": його вилучено з журналу і черги." << endl;
    }
    else {

        journalPushBack(zhurnal, zam);
        queueInsert(cherga, &zhurnal.tail->data);
        cout << "Скасовано видалення замовлення №" << zam.id
             << ": його повернуто в кінець журналу і в чергу." << endl;
    }
}

//звіт
void point7(const OrderList &zhurnal, Master *master) {
    if (zhurnal.head == nullptr) {
        cout << "Журнал порожній." << endl;
    } else {
        int n = zhurnal.size;
        Order **masyv = new Order*[n];
        int i = 0;
        for (OrderNode *p = zhurnal.head; p != nullptr; p = p->next)
            masyv[i++] = &p->data;

        for (int a = 0; a < n - 1; a++)
            for (int j = 0; j < n - 1 - a; j++) {
                Order *x = masyv[j];
                Order *y = masyv[j + 1];
                bool minyaty = (x->price < y->price) ||
                    (!(y->price < x->price) && x->id > y->id); 
                if (minyaty) {
                    masyv[j] = y;
                    masyv[j + 1] = x;
                }
            }
        cout << "Замовлення за вартістю:" << endl;
        for (int k = 0; k < n; k++) {
            char tsina[16];
            sprintf(tsina, "%d.%02d", masyv[k]->price.hrn, masyv[k]->price.kop);
            const char *stan = "WAITING";
            if (masyv[k]->status == Status::REPAIR) stan = "REPAIR";
            if (masyv[k]->status == Status::DONE)   stan = "DONE";
            cout << "  №" << masyv[k]->id << right << setw(11) << tsina << " грн  " << stan << endl;
        }

        cout << "Різниця між найдорожчим і найдешевшим: "
             << masyv[0]->price - masyv[n - 1]->price << " грн" << endl;

        delete[] masyv;
    }

    cout << "Виручка за завершеними ремонтами: " << revenue(zhurnal.head) << " грн" << endl;

    cout << "Майстри, починаючи з наступного в черзі:" << endl;
    Master *maystr = master;
    do {
        cout << "  " << left << setw(13) << maystr->name
             << "виконано: " << maystr->done << ", виручка: " << maystr->revenue << " грн" << endl;
        maystr = maystr->next;
    } while (maystr != master);
}

//розворотик
void point8(OrderList &zhurnal) {
    if (zhurnal.head == nullptr) {
        cout << "Журнал порожній." << endl;
        return;
    }
    journalReverse(zhurnal);
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << zhurnal.head->data.id
         << ", останнім №" << zhurnal.tail->data.id << "." << endl;
}

int main() {
    char imena[5][24];
    int kilkistMaystriv = 0;
    if (!readMasters(imena, kilkistMaystriv)) return 0;
    Master *master = ringCreate(imena, kilkistMaystriv); 

    OrderList zhurnal = {nullptr, nullptr, 0};
    QNode *cherga = nullptr;
    Action *stek = nullptr;
    int nomer = 101;

    char ryadok[100];
    int punkt;
    do {
        cout << endl << "Меню:" << endl;
        cout << "1 \t Додати замовлення" << endl;
        cout << "2 \t Журнал замовлень" << endl;
        cout << "3 \t Видати замовлення майстру" << endl;
        cout << "4 \t Завершити ремонт" << endl;
        cout << "5 \t Видалити замовлення" << endl;
        cout << "6 \t Скасувати останню дію" << endl;
        cout << "7 \t Звіт" << endl;
        cout << "8 \t Розвернути журнал" << endl;
        cout << "0 \t Вийти" << endl;
        cout << "Ваш вибір: ";

        if (!cin.getline(ryadok, 100)) break;
        if (strlen(ryadok) != 1 || !isdigit(ryadok[0])) {
            cout << "Помилка: введіть номер пункту меню." << endl;
            punkt = -1;
            continue;
        }
        punkt = ryadok[0] - '0';

        switch (punkt) {
            case 1: point1(zhurnal, cherga, stek, nomer); break;
            case 2: point2(zhurnal, cherga); break;
            case 3: point3(cherga, master); break;
            case 4: point4(zhurnal, master); break;
            case 5: point5(zhurnal, cherga, stek); break;
            case 6: point6(zhurnal, cherga, stek); break;
            case 7: point7(zhurnal, master); break;
            case 8: point8(zhurnal); break;
            case 0: break;
            default:
                cout << "Помилка: пункту " << punkt << " немає в меню." << endl;
        }
    } while (punkt != 0);

    queueFree(cherga);
    actionsFree(stek);
    journalFree(zhurnal);
    ringFree(master);
    return 0;
}
