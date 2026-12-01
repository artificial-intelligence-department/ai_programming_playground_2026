#include <iostream>
#include <cctype>
#include <cstring>
#include <cstdio>
using namespace std;

enum class DeviceType { PHONE = 1, LAPTOP = 2, TV = 3};
enum class Status { WAITING, REPAIR, DONE };
struct Money { int hrn; int kop; };
struct Date {int day; int month; int year;};
struct Client {char name[16]; char phone[11];};
union DeviceInfo { int imei; char serial[12]; int inches; };
struct Order{
    int id;
    Client client;
    Date date;
    DeviceType type;
    DeviceInfo info;
    char problem[81];
    int priority;
    Money cost;
    Status status;
    char master[24];
}; 
struct OrderNode { Order data; OrderNode *prev; OrderNode *next; };
struct OrderList { OrderNode *head; OrderNode *tail; int size; };
struct QNode {Order *order; QNode *next; };
struct Master {char name_master[24]; int n_repair; Money earning; Master* next; };
enum class ActionType { ADD, REMOVE };
struct Action { ActionType type; Order order; Action *next; };
struct NumNode { Money value; NumNode *next; };

bool enter_n(int &n){
    cout << "Кількість майстрів (від 1 до 5): ";
    char n_copy[150];
    cin.getline(n_copy, 150);
    if(strlen(n_copy) != 1 || n_copy[0] < '1' || n_copy[0] > '5'){
        cout << "Помилка. Не коректно введено кількість майстрів.\n";
        return false;
    }
    n = n_copy[0] - '0';
    return true;
}

bool valid_masters_names(int n, char** names){
    cout << "Імена майстрів через пробіл: ";
    char names_copy[300];
    if(!cin.getline(names_copy, 300)){
        cout << "Виникла помилка при введені тексту.\n";
        return false;
    }

    int i = 0, j = 0, j_or = 0;
    int n_names = 0;
    while(names_copy[j] != '\0'){
        if(n_names >= n){
            cout << "Помилка. Ведено не коректну кількість імен.\n";
            return false;
        }
        while(names_copy[j] != ' ' && names_copy[j] != '\0'){
            if(j_or >= 23){                                     
                cout << "Помилка. Довжина імені(імен) не коректна.\n";                      
                return false;
            }
            if(!isalpha((unsigned char)names_copy[j])){     
                cout << "Помилка. Не коректно введено ім'я.\n";
                return false;
            }
            names[i][j_or] = names_copy[j];
            j++; 
            j_or++;
        }
        if(j_or < 1){
            cout << "Помилка. Порожнє слово.\n";
            return false;
        }
        n_names++;
        names[i][j_or] = '\0';
        i++;
        if(names_copy[j] == ' ') j++;
        j_or = 0;
    }

    if(n_names != n){
        cout << "Помилка: кількість імен має дорівнювати" << n << ", кожне ім'я з латинських літер, до 23 символів.\n";
        return false;
    }

    for(i = 0; i < n; i++){
        for(j = 0; j < strlen(names[i]); j++){
            if(!isalpha(names[i][j])){
                cout << "Помилка. Текст введено не коректно.\n";
                return false;
            }
        }
    }

    for(i = 0; i < n; i++){
        for(j = i + 1; j < n; j++){
            if(strcmp(names[i], names[j]) == 0){
                cout << "Помилка: імена майстрів не повинні повторюватися.\n";
                return false;
            } 
        }
    }
    cout << endl << endl;
    return true;
}

Master* masters_ring(char **names, int n){

    Master *f = nullptr;   
    Master *l = nullptr;     
    for(int i = 0; i < n; i++){
        Master *p = new Master;
        strcpy(p->name_master, names[i]);
        p->n_repair = 0;
        p->earning.hrn = 0;
        p->earning.kop = 0;
        p->next = nullptr;
        if(f == nullptr){
            f = p;      
        }else{
            l->next = p;    
        }
        l = p;            
    }
    l->next = f;            
    return f;
}

void delete_master_ring(Master* &master_head, int n){

    Master *p = master_head;
    for(int i = 1; i < n; i++){
        p = p->next;
    }
    p->next = nullptr;

    p = master_head;
    while(p != nullptr){
        Master *t = p->next;
        delete p;
        p = t;
    }

}

void delete_names(int n, char** &names){
    for(int i = 0; i < n; i++){
        delete[] names[i];
    }
    delete[] names;
}

void delete_nodes(OrderList &list){
    while(list.head != nullptr){
        OrderNode *t = list.head->next;
        delete list.head;
        list.head = t;
    }
    list.tail = nullptr;  
    list.size = 0;
}

void delete_qnode(QNode* &qhead){
    while(qhead != nullptr){
        QNode *t = qhead->next;
        delete qhead;
        qhead = t;
    }
}

void delete_action_node(Action* &top){
    while(top != nullptr){
        Action *t = top->next;
        delete top;
        top = t;
    }
}

void print_menu(){
    cout << "Пункт  Операція\n";
    cout << "1      Додати замовлення\n";
    cout << "2      Журнал замовлень\n";
    cout << "3      Видати замовлення майстру\n";
    cout << "4      Завершити ремонт\n";
    cout << "5      Видалити замовлення\n";
    cout << "6      Скасувати останню дію\n";
    cout << "7      Звіт\n";
    cout << "8      Розвернути журнал\n";
    cout << "0      Вийти\n";
}

void print_choice(int &v){ 

    cout << "Ваш вибір: "; 
    char v_cop[150];
    if(!cin.getline(v_cop, 150)){
        cout << "Виникла помилка при вводі.\n";
        v = 0;
        return;
    }

    if(strlen(v_cop) != 1 || !isdigit(((unsigned char)v_cop[0]))){
        cout << "Помилка: введіть номер пункту меню.\n";
        v = -1;
        return;
    }
    v = v_cop[0] - '0';         
    if(v > 8){                 
        cout << "Помилка: пункту " << v << " немає в меню.\n";
    }
    return;
}
   
bool print_int(int& copy){

    char cop[150];
    cin.getline(cop, 150);

    if(strlen(cop) != 1 || !isdigit(cop[0])){
        cout << "Помилка. Не коректно введено значення.\n";
        return false;
    }

    copy = cop[0] - '0';

    return true;
}

bool valid_name_order(Order& order){

    char name_copy[150];
    cin.getline(name_copy, 150);
    if(strlen(name_copy) < 1 || strlen(name_copy) > 15){
        cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
        return false;
    }
    for(int i = 0; i < strlen(name_copy); i++){
        if(!isalpha(name_copy[i])){
            cout << "Помилка: ім'я має містити від 1 до 15 латинських літер.\n";
            return false;
        }
    }
    strcpy(order.client.name, name_copy);
    return true;
}

bool valid_phone_order(Order& order){

    char phone_copy[150];
    cin.getline(phone_copy, 150);
    if(strlen(phone_copy) != 10){
        cout << "Помилка. Номер телефону має містити 10 цифр.\n";
        return false;
    }
    if(phone_copy[0] != '0'){
        cout << "Помилка. Перша цифра номеру телефону має бути 0.\n";
        return false;
    }
    for(int i = 0; i < 10; i++){
        if(!isdigit(phone_copy[i])){
            cout << "Помилка. Не коректно введено номер телефону.\n";
            return false;
        }
    }
    strcpy(order.client.phone, phone_copy);
    return true;
}

bool valid_date_order(char* date, Order& order){

    if(strlen(date) != 10 || date[2] != '.' || date[5] != '.'){
        cout << "Помилка. Не коректно введено дату. Перевірте правильність написання днів, місяців, років та розділових крапок\n";
        return false;
    }
    for(int i = 0; i < 10; i++){
        if(i == 2 || i == 5) continue;
        if(!isdigit(date[i])){ 
            cout << "Помилка. Ви не коректно ввели дату прийому.\n";
            return false;
        }
    }

    order.date.month = (date[3] - '0') * 10 + (date[4] - '0');
    if(order.date.month > 12 || order.date.month < 1){
        cout << "Помилка. Не коректно введено дату (помилка в написанні місяця, перевірте правильність написання).\n";
        return false;
    }

    order.date.year = (date[6] - '0') * 1000 + (date[7] - '0') * 100 + (date[8] - '0') * 10 + (date[9] - '0');
    if(order.date.year < 2000 || order.date.year > 2099){
        cout << "Помилка. Не коректно введено дату (помилка в написанні року, перевірте правильність написання).\n";
        return false;
    }

    int days_in_month[12] = {31,28,31,30,31,30,31,31,30,31,30,31}; 
    if(order.date.year % 4 == 0) days_in_month[1] = 29;   

    order.date.day = (date[0] - '0') * 10 + (date[1] - '0');        
    if(order.date.day < 1 || order.date.day > days_in_month[order.date.month - 1]){
        cout << "Помилка. Не коректно введено дату (помилка в написанні дня, перевірте правильність написання).\n";
        return false;
    }

    return true;
}

bool valid_problem_order(Order& order){

    char problem_copy[150];
    cin.getline(problem_copy, 150);
    if(strlen(problem_copy) < 1 || strlen(problem_copy) > 80){
        cout << "Помилка. Опис проблеми надто довгий або надто короткий.\n";
        return false;
    }
    strcpy(order.problem, problem_copy);
    return true;

}

bool valid_imei_phone(char* imei){

    if(strlen(imei) !=6) return false; 
    for(int i = 0; i < 6; i++){
        if(!isdigit(imei[i])) return false;
    }
    return true;
}

bool valid_ser_n_laptop(char* ser_number){
    
    if(strlen(ser_number) > 11 || strlen(ser_number) < 1){
        cout << "Помилка. Не коректне введення серійного номеру.\n";
        return false;
    }
    for(int i =0; i < strlen(ser_number); i++){
        if(!isupper((unsigned char)ser_number[i]) && !isdigit((unsigned char)ser_number[i])){
            cout << "Помилка. Не коректне введення серійного номеру.\n";
            return false;
        }
    }
    return true;
}

bool valid_dig_TV(char* diagonal, Order &order){

    if(strlen(diagonal) != 3 && strlen(diagonal) != 2){
        cout << "Помилка. Не коректний ввід.\n";
        return false;
    }
    for(int i = 0; i < strlen(diagonal); i++){
        if(!isdigit(diagonal[i])){
            cout << "Помилка. Не коректний ввід.\n";
            return false;
        }
    }
    if(strlen(diagonal) == 2){
        order.info.inches = ((unsigned char)diagonal[0] - '0') * 10 + ((unsigned char)diagonal[1] - '0');
    }else{
        order.info.inches = ((unsigned char)diagonal[0] - '0')*100 +((unsigned char)diagonal[1] - '0') * 10 + ((unsigned char)diagonal[2] - '0'); 
    }
    if(order.info.inches > 100 || order.info.inches < 19){
        cout << "Помилка. Не коректно введено величину діагоналі дисплею.\n";
        return false;
    }
    return true;
    
}

bool device_info_from_type(Order &order){

    switch (order.type){
    case DeviceType::PHONE:{
        cout << "Останні 6 цифр IMEI: ";
        char imei[150];
        cin.getline(imei, 150, '\n');
        if(!valid_imei_phone(imei)){
            cout << "Помилка: потрібно рівно 6 цифр.\n"; 
            return false;
        };
        order.info.imei = imei[5] - '0';
        int ten = 10;
        for(int i = 2; i <= 6; i++){
            order.info.imei += ((unsigned char)imei[6-i] - '0') * ten;
            ten *= 10; 
        } 
        break;
    } 
    
    case DeviceType::LAPTOP: {
        cout << "Серійний номер (від 1 до 11 великих латинських літер): ";
        char ser_number[150];
        cin.getline(ser_number, 150, '\n');
        if(!valid_ser_n_laptop(ser_number)){
            return false;
        }
        strcpy(order.info.serial, ser_number);
        break;
    }
    
    case DeviceType::TV: {
        cout << "Діагональ від 19 до 100 дюймів: ";
        char diagonal[150];
        cin.getline(diagonal, 150, '\n');
        if(!valid_dig_TV(diagonal, order)){
            return false;
        }
        break;
    }
    }
    return true;
}

bool prior(Order &order){
 
    char p_cop[150];
    cin.getline(p_cop, 150);

    if(strlen(p_cop) != 1 || !isdigit(((unsigned char)p_cop[0]))){
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return false;
    }
    if(strlen(p_cop) != 1 || p_cop[0] < '1' || p_cop[0] > '3'){
        cout << "Помилка: пріоритет має бути 1, 2 або 3.\n";
        return false;
    }
    order.priority = p_cop[0] - '0';         
    return true;

}

void num_node(NumNode *&top, const Money &m){
    NumNode *p = new NumNode;
    p->value = m;
    p->next = top;
    top = p;
}

bool pop_num(NumNode *&top, Money &m){
    if(top == nullptr) return false;    
    NumNode *t = top;
    m = t->value;                         
    top = t->next;
    delete t;
    return true;
}

void free_nums(NumNode *&top){
    Money tmp;
    while(pop_num(top, tmp)){ }
}

bool parse_money(const char *s, Money &m){

    int i = 0, hrn = 0, digits = 0;
    while(isdigit((unsigned char)s[i])){
        hrn = hrn * 10 + (s[i] - '0');
        i++;
        digits++;
        if(digits > 6) return false;          
    }
    if(digits == 0) return false;             

    int kop = 0, frac = 0;
    if(s[i] == '.'){
        i++;
        while(isdigit((unsigned char)s[i])){
            kop = kop * 10 + (s[i] - '0');
            frac++;
            i++;
            if(frac > 2) return false;         
        }
        if(frac == 0) return false;          
        if(frac == 1) kop = kop * 10;         
    }
    if(s[i] != '\0') return false;          

    m.hrn = hrn;
    m.kop = kop;
    return true;

}

Money operator*(const Money &a, int k){
    int sum = 0;
    sum = (a.hrn * 100 + a.kop) * k;
    Money zr;
    zr.hrn = sum / 100;
    zr.kop = sum - zr.hrn * 100;
    return zr;
}

Money operator+(const Money &a, const Money &b){

    int sum = (a.hrn * 100 + a.kop) + (b.hrn * 100 + b.kop);    
    Money zr;
    zr.hrn = sum / 100;
    zr.kop = sum - zr.hrn * 100;
    return zr;
}

Money operator-(const Money &a, const Money &b){

    int difference = (a.hrn * 100 + a.kop) - (b.hrn * 100 + b.kop);
    Money zr;
    zr.hrn = difference / 100;
    zr.kop = difference - zr.hrn * 100;
    return zr;

}

int kop(const Money &a){
    int sum = 0;
    sum = a.hrn * 100 + a.kop;
    return sum;
}

bool polish(const char *poland, Money &res){

    NumNode *top = nullptr;
    int count = 0;                           
    int i = 0;
    const int MAX_KOP = 10000000; 

    while(poland[i] != '\0'){

        if(poland[i] == ' '){ i++; continue; }

        char tok[64];                        
        int len = 0;
        while(poland[i] != '\0' && poland[i] != ' '){
            if(len < 63) tok[len++] = poland[i];
            i++;
        }
        tok[len] = '\0';

        if(len == 1 && (tok[0] == '+' || tok[0] == '-' || tok[0] == '*')){
            if(count < 2){
                cout << "Помилка у виразі: для операції " << tok << " бракує чисел.\n";
                free_nums(top);
                return false;
            }
            Money a, b;
            pop_num(top, b);              
            pop_num(top, a);
            count -= 2;

            Money r;
            if(tok[0] == '+'){
                r = a + b;
            }else if(tok[0] == '-'){
                if(kop(a) < kop(b)){
                    cout << "Помилка у виразі: проміжний результат від'ємний.\n";
                    free_nums(top);
                    return false;
                }
                r = a - b;
            }else{
                if(b.kop != 0 || b.hrn < 1 || b.hrn > 100){
                    cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100.\n";
                    free_nums(top);
                    return false;
                }
                r = a * b.hrn;
            }

            if(kop(r) > MAX_KOP){
                cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
                free_nums(top);
                return false;
            }
            num_node(top, r);
            count++;
            continue;
        }

        Money m;
        if(!parse_money(tok, m)){
            cout << "Помилка у виразі: «" << tok << "» не є числом або операцією.\n";
            free_nums(top);
            return false;
        }
        if(kop(m) > MAX_KOP){
            cout << "Помилка у виразі: сума перевищує 100000.00 грн.\n";
            free_nums(top);
            return false;
        }
        num_node(top, m);
        count++;
    }

    if(count == 0){
        cout << "Помилка у виразі: порожній вираз.\n";
        return false;
    }
    if(count > 1){
        cout << "Помилка у виразі: у стеку залишилось чисел: " << count << ", а має бути одне.\n";
        free_nums(top);
        return false;
    }

    pop_num(top, res);
    if(kop(res) == 0){
        cout << "Помилка у виразі: вартість має бути більшою за 0.00 грн.\n";
        return false;
    }
    return true;
}

bool enter_order_punct_1(Order& order){

    cout << "\nІм'я клієнта: ";
    if(!valid_name_order(order)) return false;
    
    cout << "Телефон (10 цифр): ";
    if(!valid_phone_order(order)) return false;

    cout << "Дата прийому (ДД.ММ.РРРР): ";
    char date_char[150];
    cin.getline(date_char, 150);
    if(!valid_date_order(date_char, order)) return false;

    cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
    int typ = 0;
    if(!print_int(typ)) return false;
    if(typ == 1) order.type = DeviceType::PHONE;
    else if(typ == 2) order.type = DeviceType::LAPTOP;
    else if(typ == 3) order.type = DeviceType::TV;
    else{cout << "Помилка. Не коректне значення."; return false;};
    if(!device_info_from_type(order)) return false;

    cout << "Опис несправності: ";
    if(!valid_problem_order(order)) return false;

    cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
    if(!prior(order)){
        return false;
    }

    cout << "Вартість (обернений польський запис): ";
    char print_poland[300];
    cin.getline(print_poland, 300);
    if(!polish(print_poland, order.cost)) return false;
    
    return true;
}

void node_orders(OrderList &list, const Order &o){

    OrderNode* p = new OrderNode;
    p->data = o;
    p->next = nullptr;
    p->prev = list.tail;

    if(list.tail == nullptr){
        list.head = p;
    }else{
        list.tail->next = p;
    }
    list.tail = p;
    list.size++;
}

const char* print_type_device(const Order &p){
    switch (p.type) {
        case DeviceType::PHONE:  return "PHONE";
        case DeviceType::LAPTOP: return "LAPTOP";
        case DeviceType::TV:     return "TV";
    }
    return "Невідомо";
}

void print_info_type_device(const Order &p){

    if(p.type == DeviceType::PHONE){
        printf(" IMEI %-11d", p.info.imei);   
        return;
    }else if(p.type == DeviceType::LAPTOP){
        printf(" SN %-12s", p.info.serial);
        return;
    }else{
        printf(" %-3d %-11s", p.info.inches, "inch");
        return;
    };

}

void device_type_for_out(const Order &p, char *info){
    switch(p.type){
        case DeviceType::PHONE:  sprintf(info, "IMEI %06d", p.info.imei); break;
        case DeviceType::LAPTOP: sprintf(info, "SN %s", p.info.serial);   break;
        case DeviceType::TV:     sprintf(info, "%d inch", p.info.inches); break;
    }
}

const char* print_status(const Order &p){
    switch(p.status){
        case Status::WAITING: return "WAITING";
        case Status::REPAIR: return "REPAIR";
        case Status::DONE: return "DONE";
    }
    return "Невідомо";
}

ostream& operator<<(ostream &os, const Order &p){
    char details[32], cost[16], line[200];
    device_type_for_out(p, details);
    sprintf(cost, "%d.%02d", p.cost.hrn, p.cost.kop);
    sprintf(line,
        "| %3d | %-15s | %s | %02d.%02d.%04d | %-6s | %-14s | %2d | %-7s | %9s |",
        p.id, p.client.name, p.client.phone,
        p.date.day, p.date.month, p.date.year,
        print_type_device(p), details,
        p.priority, print_status(p), cost);
    os << line;
    return os;
}

void is_waiting(const Order &p, int &n_waiting){
    if(p.status == Status::WAITING) n_waiting++;
}

void print_table_punct_2(const OrderList &list){

    if(list.size == 0){
        cout << "Журнал порожній.\n";
        return;
    }

    int n_waiting = 0;

    cout<<"+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    cout<<"|   № | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  |  Вартість |\n";
    cout<<"+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    
    OrderNode* p = list.head;
    while(p != nullptr){
        cout << p->data << "\n";
        is_waiting(p->data, n_waiting);
        p = p->next;
    }
    cout<<"+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+\n";
    cout << "Усього замовлень: " << list.size << ", у черзі на ремонт: " << n_waiting << endl;

}

void give_order_punct_3(QNode* &qhead, Master* &free_master, int &qsize){
    
    QNode *p = qhead;
    if(qhead == nullptr){
        cout << "Черга на ремонт порожня.\n";
        return;
    }
    Master *m = free_master;
    strcpy(p->order->master, m->name_master);
    free_master = m->next;
    p->order->status = Status::REPAIR;
    cout<<"Замовлення №"<<p->order->id<<" (пріоритет "<< p->order->priority<<") передано майстру "<< m->name_master<< ".\n";
    cout << "Несправність: " << p->order->problem << endl;
    qhead = p->next;
    delete p;
    qsize --;
    cout << "У черзі залишилось: " << qsize << endl;

}

void qnode(QNode* &qhead, Order* o, int &qsize){

    QNode *p = new QNode;
    p->order = o;
    if(qhead == nullptr || qhead->order->priority < o->priority){
        p->next = qhead;
        qhead = p;
        qsize++;
        return;
    }
    QNode *t = qhead;
    while(t->next != nullptr && t->next->order->priority >= o->priority){
        t = t->next;
    }
    p->next = t->next;
    t->next = p;
    qsize++;


}

bool enter_number_of_order(int &number_order){

    number_order = 0;
    char order_buffer[150];
    cin.getline(order_buffer, 150);
    if(strlen(order_buffer) == 0 || strlen(order_buffer) > 9){
        cout << "Помилка: номер замовлення має бути цілим числом.\n";
        return false;
    }
    for(int i = 0; i < strlen(order_buffer); i++){
        if(!isdigit(order_buffer[i])){
            cout << "Помилка: номер замовлення має бути цілим числом.\n";
            return false;
        }
    }

    for(int i = 0; i < strlen(order_buffer); i++){
        number_order = number_order * 10 + (order_buffer[i] - '0');
    }
    return true;
}

OrderNode *findById(const OrderList &list, int id){

    OrderNode *p = list.head;
    while(p != nullptr && p->data.id != id){
        p = p->next;
    }
    return p;

}

ostream& operator<<(ostream &os, const Money &m){

    char mo[24];
    sprintf(mo, "%d.%02d", m.hrn, m.kop);
    return os << mo;
}

ostream& operator<<(ostream &os, Order* o){

    char text[150];
    char status[30];
    switch(o->status){
        case Status::DONE: strcpy(status, "DONE"); break;
        case Status::WAITING: strcpy(status, "WAITING"); break;
        case Status::REPAIR: strcpy(status, "REPAIR"); break;
    }
    snprintf(text, 150, "  №%3d%8d.%02d грн %s", o->id, o->cost.hrn, o->cost.kop, status);
    os << text;
    return os;

}

void finish_order_punct_4(const OrderList &list, Master* &master_head){

    cout << "Номер замовлення: ";
    int number_order = 0;
    if(!enter_number_of_order(number_order)) return;
    
    OrderNode *p = findById(list, number_order);
    if(p == nullptr){
        cout << "Замовлення №" << number_order << " не знайдено.\n";
        return;
    }
    switch(p->data.status){
        case Status::DONE:{
            cout << "Замовлення №" << number_order << " уже завершено.\n";
            return;
        }
        case Status::WAITING:{
            cout << "Замовлення №" << number_order << " ще не передано майстру.\n";
            return;
        }
        default: break;
    }

    Master *n = master_head;
    while(strcmp(n->name_master, p->data.master) != 0){
        n = n->next;
    }

    p->data.status = Status::DONE;
    n->earning = n->earning + p->data.cost;
    n->n_repair ++;

    cout << "Ремонт замовлення №" << number_order << " завершено. ";
    cout<<"Майстер "<<n->name_master<<": виконано "<<n->n_repair<<", виручка ";
    cout << n->earning << " грн.\n";

}

void remove_order(OrderList &list, QNode *&qhead, int &qsize, OrderNode *p){

    QNode *m = qhead;
    while(m != nullptr && m->order->id != p->data.id){
        m = m->next;
    }
    if(m == qhead){
        qhead = qhead->next;
        delete m;
    }else{
        QNode *k = qhead;
        while(k->next != nullptr && k->next->order->id != p->data.id){
            k = k->next;
        }
        k->next = k->next->next;
        delete m;
    }
    qsize --;
    list.size --;

    if(p->next == nullptr){
        list.tail = p->prev;
    }else{
        p->next->prev = p->prev;
    }
    if(p->prev == nullptr){
        list.head = p->next;
    }else{
        p->prev->next = p->next;
    }
    delete p;

}

void action_node(Action* &top, ActionType type, const Order &o){
    Action *a = new Action;
    a->type = type;
    a->order = o;
    a->next = top;
    top = a;
}

void delete_order_punct_5(OrderList &list, QNode* &qhead, int &qsize, Action* &top){

    cout << "Номер замовлення: ";
    int number_order = 0;
    if(!enter_number_of_order(number_order)) return;

    OrderNode *p = list.head;
    while(p != nullptr && p->data.id != number_order){
        p = p->next;
    }
    if(p == nullptr){
        cout << "Замовлення №" << number_order << " не знайдено.\n";
        return;
    }
    if(p->data.status != Status::WAITING){
        cout << "Видалити можна лише замовлення, яке очікує в черзі.\n";
        return;
    }

    action_node(top, ActionType::REMOVE, p->data);
    remove_order(list, qhead, qsize, p);

    cout << "Замовлення №" << number_order << " видалено.";
    cout << " У журналі: " << list.size << ", у черзі: " << qsize << ".\n";

}

void cancel_punct_6(Action* &top, OrderList &list, QNode* &qhead, int &qsize){

    if(top == nullptr){
        cout << "Немає дій для скасування.\n";
        return;
    }
    Action *t = top;
    top = t->next;

    if(t->type == ActionType::ADD){
        OrderNode *m = findById(list, t->order.id);
        if(m == nullptr || m->data.status != Status::WAITING){
            cout << "Додавання замовлення №" << t->order.id << " скасувати неможливо: його вже передано майстру.\n";
            delete t;
            return;
        }
        remove_order(list, qhead, qsize, m);
        cout << "Скасовано додавання замовлення №" << t->order.id << ".\n";
        delete t;
        return;
    }
    if(t->type == ActionType::REMOVE){
        node_orders(list, t->order); 
        qnode(qhead, &list.tail->data, qsize);
        cout << "Скасовано видалення замовлення №" << t->order.id << ": його повернуто в кінець журналу і в чергу.\n";
        delete t;
        return;
    }

}

bool operator<(const Money &a, const Money &b){

    return (a.hrn * 100 + a.kop) < (b.hrn * 100 + b.kop);
}

bool goes_before(const Order *a, const Order *b){
    if(b->cost < a->cost) return true;   
    if(a->cost < b->cost) return false;   
    return a->id < b->id;                 
}

void bubble_sort(Order** &order_price, const OrderList &list){

    for(int i = 0; i < list.size - 1; i++){
        for(int j = 0; j < list.size - i - 1; j++){
            if(goes_before(order_price[j + 1], order_price[j])){
                Order *p = order_price[j];
                order_price[j] = order_price[j+1];
                order_price[j+1] = p;
            }
        }
    }
}

Money revenue(const OrderNode *p){

    if(p == nullptr){
        Money zero = {0, 0};
        return zero;                      
    }
    Money rest = revenue(p->next);           
    if(p->data.status == Status::DONE)
        return p->data.cost + rest;                        
    return rest;                            

}

void report_punct_7(const OrderList &list, Master* free_master){

    if(list.size == 0){
        cout << "Журнал порожній.\n";     
        return;
    }

    Order **order_price = new Order*[list.size];
    OrderNode *p = list.head;
    int i = 0;
    while(p != nullptr){
        order_price[i] = &p->data;
        i++;
        p = p->next;
    }
    bubble_sort(order_price, list);

    cout << "Замовлення за вартістю:\n";
    for(int i = 0; i < list.size; i++){
        cout << order_price[i] << endl;
    }
    
    cout << "Різниця між найдорожчим і найдешевшим: ";
    cout << (order_price[0]->cost - order_price[list.size - 1]->cost) << " грн\n";

    OrderNode *b = list.head;
    Money receipts = revenue(b);
    cout << "Виручка за завершеними ремонтами: " << receipts << " грн\n";

    cout << "Майстри, починаючи з наступного в черзі:\n";
    Master *k = free_master;
    do{
        printf("  %-12s виконано:%2d, виручка: %d.%02d грн\n", k->name_master, k->n_repair, k->earning.hrn, k->earning.kop);  
        k = k->next;
    }while(k != free_master);

    delete[] order_price;
}

void reverse_punct_8(OrderList &list){

    if(list.size == 0){
        cout << "Журнал порожній.\n";
        return;
    }

    OrderNode *p = list.head;
    list.head = list.tail;
    list.tail = p;
    
    while(p != nullptr){
        OrderNode *nx = p->next;     
        p->next = p->prev;           
        p->prev = nx;           
        p = nx;                   
    }
    
    cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head->data.id << ", останнім №" << list.tail->data.id << ".\n";
    
}

int main(){

    int n = 0;
    if(!enter_n(n)) return 0;

    char** names = new char*[n];
    for(int i = 0; i < n; i++){
        names[i] = new char[24];
    }
    if(!valid_masters_names(n, names)){
        delete_names(n, names);
        return 0;
    }
    Master *master_head = masters_ring(names, n);
    Master *free_master = master_head;  
    
    int nextId = 101;
    OrderList list = {nullptr, nullptr, 0};

    QNode *qhead = nullptr;
    int qsize = 0;

    Action *top = nullptr;

    int choice = 0;
    do{

        print_menu();
        print_choice(choice);

        switch(choice){

        case 1:{
            Order o;
            if(enter_order_punct_1(o)){
                o.id = nextId;     
                o.status = Status::WAITING;
                o.master[0] = '\0';
                node_orders(list, o);   
                qnode(qhead, &list.tail->data, qsize);
                cout << "Замовлення №" << o.id << " додано: вартість ";
                printf("%d.%02d", o.cost.hrn, o.cost.kop);
                cout << " грн, у черзі на ремонт: " << qsize << ".\n" << endl;
                nextId++;
                action_node(top, ActionType::ADD, o);
            }
            break;
        }

        case 2: {
            print_table_punct_2(list);
            break;
        }

        case 3: {
            give_order_punct_3(qhead, free_master, qsize);
            break;
        }

        case 4: {   
            finish_order_punct_4(list, master_head);
            break;
        }

        case 5: {
            delete_order_punct_5(list, qhead, qsize, top);
            break;
        }

        case 6: {
            cancel_punct_6(top, list, qhead, qsize);
            break;
        }

        case 7: {
            report_punct_7(list, free_master);
            break;
        }
        case 8: reverse_punct_8(list); break;

        default: break; 

        }


    }while (choice != 0);
    delete_names(n, names);
    delete_nodes(list);
    delete_qnode(qhead);
    delete_master_ring(master_head, n);
    delete_action_node(top);

}