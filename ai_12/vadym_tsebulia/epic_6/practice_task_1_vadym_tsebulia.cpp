/*
Сервісний центр: черга ремонтів
Цебуля Вадим
ШІ-12
*/
#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

const int FIRST_ID = 101;
const int MAX_KOP = 10000000;   // 100000.00 грн у копійках

int nextId = FIRST_ID;          // номери не використовуються повторно
bool inputEnded = false;        // true, коли ввід закінчився (EOF)

// == Переліки та об'єднання ==

enum class DeviceType { PHONE = 1, LAPTOP, TV };
enum class Status { WAITING, REPAIR, DONE };
enum class ActionType { ADD, REMOVE };

union DeviceInfo{
	int imei;
	char serial[12];
	int inches;
};

// == Структури ==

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
	char master[24];
};

struct OrderNode{
	Order data;
	OrderNode *prev;
	OrderNode *next;
};

struct OrderList{
	OrderNode *head;
	OrderNode *tail;
	int size;
};

struct QNode{
	Order *order;
	QNode *next;
};

struct Queue{
	QNode *head;
	int size;
};

struct Master{
	char name[24];
	int done;
	Money revenue;
	Master *next;
};

struct Action{
	ActionType kind;
	Order order;
	Action *next;
};

struct NumNode{
	int value;
	NumNode *next;
};

// == Оператори Money ==

// Усі обчислення ведемо в копійках, потім розкладаємо назад
int toKop(const Money &m){
	return m.hrn * 100 + m.kop;
}

Money fromKop(int kop){
	Money m;
	m.hrn = kop / 100;
	m.kop = kop % 100;
	return m;
}

Money operator+(const Money &a, const Money &b){
	return fromKop(toKop(a) + toKop(b));
}

Money operator-(const Money &a, const Money &b){
	return fromKop(toKop(a) - toKop(b));
}

Money operator*(const Money &a, int k){
	return fromKop(toKop(a) * k);
}

bool operator<(const Money &a, const Money &b){
	return toKop(a) < toKop(b);
}

// Копійки завжди двома цифрами: 5 коп -> .05
ostream &operator<<(ostream &os, const Money &m){
	char buf[16];
	snprintf(buf, sizeof(buf), "%d.%02d", m.hrn, m.kop);
	os << buf;
	return os;
}

// == Вивід замовлення ==

const char *statusText(Status s){
	switch (s){
		case Status::WAITING: return "WAITING";
		case Status::REPAIR:  return "REPAIR";
		case Status::DONE:    return "DONE";
	}
	return "";
}

const char *typeText(DeviceType t){
	switch (t){
		case DeviceType::PHONE:  return "PHONE";
		case DeviceType::LAPTOP: return "LAPTOP";
		case DeviceType::TV:     return "TV";
	}
	return "";
}

// Рядок таблиці журналу. setw застосовуємо лише до латиниці й цифр
ostream &operator<<(ostream &os, const Order &o){
	char date[11], details[20], price[16];
	snprintf(date, sizeof(date), "%02d.%02d.%04d", o.date.day, o.date.month, o.date.year);

	// поле union обирається за типом пристрою
	if (o.type == DeviceType::PHONE) snprintf(details, sizeof(details), "IMEI %06d", o.info.imei);
	else if (o.type == DeviceType::LAPTOP) snprintf(details, sizeof(details), "SN %s", o.info.serial);
	else snprintf(details, sizeof(details), "%d inch", o.info.inches);

	snprintf(price, sizeof(price), "%d.%02d", o.price.hrn, o.price.kop);

	os << "| " << right << setw(3) << o.id
	   << " | " << left << setw(15) << o.client.name
	   << " | " << setw(10) << o.client.phone
	   << " | " << setw(10) << date
	   << " | " << setw(6) << typeText(o.type)
	   << " | " << setw(14) << details
	   << " | " << right << setw(2) << o.priority
	   << " | " << left << setw(7) << statusText(o.status)
	   << " | " << right << setw(9) << price << " |";
	return os;
}

// == Журнал (двозв'язний список) ==

OrderNode *pushBack(OrderList &list, const Order &o){
	OrderNode *node = new OrderNode;
	node->data = o;
	node->next = nullptr;
	node->prev = list.tail;

	if (list.tail != nullptr) list.tail->next = node;
	else list.head = node;   // список був порожній
	list.tail = node;
	list.size++;
	return node;
}

OrderNode *findById(const OrderList &list, int id){
	for (OrderNode *p = list.head; p != nullptr; p = p->next){
		if (p->data.id == id) return p;
	}
	return nullptr;
}

// Вилучення з будь-якого місця: голова, середина, хвіст або єдиний вузол
void removeNode(OrderList &list, OrderNode *node){
	if (node->prev != nullptr) node->prev->next = node->next;
	else list.head = node->next;

	if (node->next != nullptr) node->next->prev = node->prev;
	else list.tail = node->prev;

	delete node;
	list.size--;
}

// Розворот на місці: у кожному вузлі міняємо prev і next
void reverseList(OrderList &list){
	OrderNode *p = list.head;
	while (p != nullptr){
		OrderNode *oldNext = p->next;   // зберігаємо до обміну
		OrderNode *temp = p->prev;
		p->prev = p->next;
		p->next = temp;
		p = oldNext;
	}
	OrderNode *temp = list.head;
	list.head = list.tail;
	list.tail = temp;
}

void freeList(OrderList &list){
	OrderNode *p = list.head;
	while (p != nullptr){
		OrderNode *next = p->next;
		delete p;
		p = next;
	}
	list.head = list.tail = nullptr;
	list.size = 0;
}

// == Пріоритетна черга ==

// Новий вузол стає після останнього вузла з таким самим або вищим пріоритетом
void queueInsert(Queue &q, Order *o){
	QNode *node = new QNode;
	node->order = o;
	node->next = nullptr;

	if (q.head == nullptr || q.head->order->priority < o->priority){
		node->next = q.head;
		q.head = node;
	} else {
		QNode *p = q.head;
		while (p->next != nullptr && p->next->order->priority >= o->priority){
			p = p->next;
		}
		node->next = p->next;
		p->next = node;
	}
	q.size++;
}

Order *queuePop(Queue &q){
	if (q.head == nullptr) return nullptr;
	QNode *node = q.head;
	Order *o = node->order;
	q.head = node->next;
	delete node;
	q.size--;
	return o;
}

// Вилучення вузла з конкретним вказівником (перед видаленням із журналу)
void queueRemove(Queue &q, const Order *o){
	QNode *prev = nullptr;
	QNode *p = q.head;
	while (p != nullptr && p->order != o){
		prev = p;
		p = p->next;
	}
	if (p == nullptr) return;

	if (prev == nullptr) q.head = p->next;
	else prev->next = p->next;
	delete p;
	q.size--;
}

void freeQueue(Queue &q){
	while (q.head != nullptr){
		QNode *next = q.head->next;
		delete q.head;
		q.head = next;
	}
	q.size = 0;
}

// == Майстри (кільцевий список) ==

Master *buildRing(char names[][24], int n){
	Master *first = nullptr;
	Master *last = nullptr;
	for (int i = 0; i < n; i++){
		Master *m = new Master;
		strcpy(m->name, names[i]);
		m->done = 0;
		m->revenue = fromKop(0);
		m->next = nullptr;
		if (first == nullptr) first = m;
		else last->next = m;
		last = m;
	}
	last->next = first;   // замикаємо кільце
	return first;
}

Master *findMaster(Master *start, const char *name){
	if (start == nullptr) return nullptr;
	Master *p = start;
	do {
		if (strcmp(p->name, name) == 0) return p;
		p = p->next;
	} while (p != start);
	return nullptr;
}

// У кільця немає nullptr у кінці, тому спершу розриваємо його
void freeRing(Master *&start){
	if (start == nullptr) return;
	Master *p = start->next;
	start->next = nullptr;
	while (p != nullptr){
		Master *next = p->next;
		delete p;
		p = next;
	}
	start = nullptr;
}

// == Стек дій ==

void pushAction(Action *&top, ActionType kind, const Order &o){
	Action *a = new Action;
	a->kind = kind;
	a->order = o;   // копія, бо оригінал може бути видалено
	a->next = top;
	top = a;
}

bool popAction(Action *&top, Action &out){
	if (top == nullptr) return false;
	Action *a = top;
	out = *a;
	top = a->next;
	delete a;
	return true;
}

void freeActions(Action *&top){
	while (top != nullptr){
		Action *next = top->next;
		delete top;
		top = next;
	}
}

// == Стек чисел і обернений польський запис ==

void pushNum(NumNode *&top, int value){
	NumNode *n = new NumNode;
	n->value = value;
	n->next = top;
	top = n;
}

bool popNum(NumNode *&top, int &value){
	if (top == nullptr) return false;
	NumNode *n = top;
	value = n->value;
	top = n->next;
	delete n;
	return true;
}

void freeNums(NumNode *&top){
	int skip;
	while (popNum(top, skip)){}
}

// Число: до 6 цифр цілої частини і до 2 після крапки; результат у копійках
bool parseNumber(const char *token, int &kop){
	int i = 0, whole = 0, frac = 0, intDigits = 0, fracDigits = 0;
	while (isdigit(token[i])){
		if (++intDigits > 6) return false;
		whole = whole * 10 + (token[i] - '0');
		i++;
	}
	if (intDigits == 0) return false;

	if (token[i] == '.'){
		i++;
		while (isdigit(token[i])){
			if (++fracDigits > 2) return false;
			frac = frac * 10 + (token[i] - '0');
			i++;
		}
		if (fracDigits == 0) return false;   // "5." без цифр після крапки
		if (fracDigits == 1) frac *= 10;     // "0.5" -> 50 копійок
	}
	if (token[i] != '\0') return false;

	kop = whole * 100 + frac;
	return true;
}

bool evalRPN(const char *expr, Money &res){
	char buf[256];
	strncpy(buf, expr, sizeof(buf) - 1);   // strtok псує рядок, тому працюємо з копією
	buf[sizeof(buf) - 1] = '\0';

	NumNode *stack = nullptr;
	int count = 0;
	bool hasTokens = false;

	char *token = strtok(buf, " \t");
	while (token != nullptr){
		hasTokens = true;
		int value;

		if (parseNumber(token, value)){
			if (value > MAX_KOP){
				cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
				freeNums(stack);
				return false;
			}
			pushNum(stack, value);
			count++;
		} else if (strcmp(token, "+") == 0 || strcmp(token, "-") == 0 || strcmp(token, "*") == 0){
			int b, a;
			if (count < 2){
				cout << "Помилка у виразі: для операції «" << token << "» бракує чисел." << endl;
				freeNums(stack);
				return false;
			}
			popNum(stack, b);
			popNum(stack, a);
			count -= 2;

			int result;
			if (token[0] == '+'){
				result = a + b;
			} else if (token[0] == '-'){
				result = a - b;
			} else {
				// правий операнд — кількість деталей, ціле від 1 до 100
				if (b % 100 != 0 || b / 100 < 1 || b / 100 > 100){
					cout << "Помилка у виразі: множник має бути цілим числом від 1 до 100." << endl;
					freeNums(stack);
					return false;
				}
				result = a * (b / 100);   // a <= 10^7, множник <= 100: переповнення немає
			}

			// межі перевіряємо після кожного кроку
			if (result < 0){
				cout << "Помилка у виразі: проміжний результат від'ємний." << endl;
				freeNums(stack);
				return false;
			}
			if (result > MAX_KOP){
				cout << "Помилка у виразі: сума перевищує 100000.00 грн." << endl;
				freeNums(stack);
				return false;
			}
			pushNum(stack, result);
			count++;
		} else {
			cout << "Помилка у виразі: «" << token << "» не є числом або операцією." << endl;
			freeNums(stack);
			return false;
		}
		token = strtok(nullptr, " \t");
	}

	if (!hasTokens){
		cout << "Помилка у виразі: порожній вираз." << endl;
		return false;
	}
	if (count != 1){
		cout << "Помилка у виразі: у стеку залишилось чисел: " << count << ", а має бути одне." << endl;
		freeNums(stack);
		return false;
	}

	int total;
	popNum(stack, total);
	if (total == 0){
		cout << "Помилка у виразі: вартість не може дорівнювати 0.00 грн." << endl;
		return false;
	}
	res = fromKop(total);
	return true;
}

// == Ввід і валідація ==

// false: кінець вводу (inputEnded = true) або рядок не вмістився в буфер
bool readLine(char *buf, int size){
	buf[0] = '\0';
	cin.getline(buf, size);
	if (cin.eof() && cin.gcount() == 0){
		inputEnded = true;
		return false;
	}
	if (cin.fail() && !cin.eof()){
		cin.clear();                  // рядок задовгий: знімаємо стан помилки
		cin.ignore(100000, '\n');     // і дочитуємо решту рядка
		buf[0] = '\0';
		return false;
	}
	int len = strlen(buf);
	if (len > 0 && buf[len - 1] == '\r') buf[len - 1] = '\0';   // Windows
	return true;
}

// Ціле число: необов'язковий мінус і до 9 цифр (щоб не було переповнення)
bool parseInt(const char *s, int &value){
	int i = 0, sign = 1, digits = 0;
	value = 0;
	if (s[0] == '-'){
		sign = -1;
		i++;
	}
	while (isdigit(s[i])){
		if (++digits > 9) return false;
		value = value * 10 + (s[i] - '0');
		i++;
	}
	if (digits == 0 || s[i] != '\0') return false;
	value *= sign;
	return true;
}

bool isValidName(const char *s){
	int len = strlen(s);
	if (len < 1 || len > 15) return false;
	for (int i = 0; i < len; i++){
		if (!((s[i] >= 'a' && s[i] <= 'z') || (s[i] >= 'A' && s[i] <= 'Z'))) return false;
	}
	return true;
}

bool isValidPhone(const char *s){
	if (strlen(s) != 10 || s[0] != '0') return false;
	for (int i = 0; i < 10; i++){
		if (!isdigit(s[i])) return false;
	}
	return true;
}

bool isLeap(int year){
	return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

// Сама виводить, що саме не так: формат чи реальність дати
bool parseDate(const char *s, Date &d){
	bool format = (strlen(s) == 10 && s[2] == '.' && s[5] == '.');
	for (int i = 0; format && i < 10; i++){
		if (i != 2 && i != 5 && !isdigit(s[i])) format = false;
	}
	if (!format){
		cout << "Помилка: дата має бути у форматі ДД.ММ.РРРР." << endl;
		return false;
	}

	d.day = (s[0] - '0') * 10 + (s[1] - '0');
	d.month = (s[3] - '0') * 10 + (s[4] - '0');
	d.year = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');

	int daysInMonth[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	if (isLeap(d.year)) daysInMonth[2] = 29;

	if (d.year < 2000 || d.year > 2099 || d.month < 1 || d.month > 12 ||
	    d.day < 1 || d.day > daysInMonth[d.month]){
		cout << "Помилка: некоректна дата." << endl;
		return false;
	}
	return true;
}

bool parseImei(const char *s, int &imei){
	if (strlen(s) != 6) return false;
	imei = 0;
	for (int i = 0; i < 6; i++){
		if (!isdigit(s[i])) return false;
		imei = imei * 10 + (s[i] - '0');
	}
	return true;
}

bool isValidSerial(const char *s){
	int len = strlen(s);
	if (len < 1 || len > 11) return false;
	for (int i = 0; i < len; i++){
		if (!((s[i] >= 'A' && s[i] <= 'Z') || isdigit(s[i]))) return false;
	}
	return true;
}

bool parseInches(const char *s, int &inches){
	return parseInt(s, inches) && inches >= 19 && inches <= 100;
}

// strlen рахує байти: кирилична літера в UTF-8 займає 2 байти
bool isValidProblem(const char *s){
	int len = strlen(s);
	if (len < 1 || len > 80) return false;
	for (int i = 0; i < len; i++){
		if (s[i] != ' ') return true;   // не лише пробіли
	}
	return false;
}

bool readMasters(Master *&ring){
	char line[256];
	int n;

	cout << "Кількість майстрів (від 1 до 5): ";
	if (!readLine(line, sizeof(line))){
		if (!inputEnded) cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5." << endl;
		return false;
	}
	if (!parseInt(line, n) || n < 1 || n > 5){
		cout << "Помилка: кількість майстрів має бути цілим числом від 1 до 5." << endl;
		return false;
	}

	cout << "Імена майстрів через пробіл: ";
	bool ok = readLine(line, sizeof(line));
	if (inputEnded) return false;

	char names[5][24];
	int count = 0;
	char *token = ok ? strtok(line, " \t") : nullptr;
	while (ok && token != nullptr){
		int len = strlen(token);
		bool latin = (len >= 1 && len <= 23);
		for (int i = 0; latin && i < len; i++){
			if (!((token[i] >= 'a' && token[i] <= 'z') || (token[i] >= 'A' && token[i] <= 'Z'))) latin = false;
		}
		if (!latin || count == n){
			ok = false;
			break;
		}
		strcpy(names[count], token);
		count++;
		token = strtok(nullptr, " \t");
	}

	if (!ok || count != n){
		cout << "Помилка: кількість імен має дорівнювати " << n
		     << ", кожне ім'я з латинських літер, до 23 символів." << endl;
		return false;
	}

	for (int i = 0; i < n; i++){
		for (int j = i + 1; j < n; j++){
			if (strcmp(names[i], names[j]) == 0){
				cout << "Помилка: імена майстрів не повинні повторюватися." << endl;
				return false;
			}
		}
	}

	ring = buildRing(names, n);
	return true;
}

// == Сортування і рекурсія ==

// Сортування вибором: за спаданням вартості, за рівної — за зростанням номера
void sortOrders(Order **arr, int n){
	for (int i = 0; i < n - 1; i++){
		int best = i;
		for (int j = i + 1; j < n; j++){
			bool more = arr[best]->price < arr[j]->price;
			bool equal = !(arr[best]->price < arr[j]->price) && !(arr[j]->price < arr[best]->price);
			if (more || (equal && arr[j]->id < arr[best]->id)) best = j;
		}
		Order *temp = arr[i];
		arr[i] = arr[best];
		arr[best] = temp;
	}
}

// Виручка за завершеними: ціна цього вузла (якщо DONE) + виручка решти списку
Money revenue(const OrderNode *p){
	if (p == nullptr) return fromKop(0);
	Money own = (p->data.status == Status::DONE) ? p->data.price : fromKop(0);
	return own + revenue(p->next);
}

// == Функції пунктів меню ==

void printMenu(){
	cout << endl;
	cout << "=== Меню ===" << endl;
	cout << "1. Додати замовлення" << endl;
	cout << "2. Журнал замовлень" << endl;
	cout << "3. Видати замовлення майстру" << endl;
	cout << "4. Завершити ремонт" << endl;
	cout << "5. Видалити замовлення" << endl;
	cout << "6. Скасувати останню дію" << endl;
	cout << "7. Звіт" << endl;
	cout << "8. Розвернути журнал" << endl;
	cout << "0. Вийти" << endl;
	cout << "Ваш вибір: ";
}

// Зчитати номер замовлення; false — помилка вже виведена або кінець вводу
bool readId(int &id){
	char line[32];
	cout << "Номер замовлення: ";
	bool ok = readLine(line, sizeof(line));
	if (inputEnded) return false;
	if (!ok || !parseInt(line, id)){
		cout << "Помилка: номер замовлення має бути цілим числом." << endl;
		return false;
	}
	return true;
}

// 1. Додати замовлення
bool addOrder(OrderList &list, Queue &q, Action *&actions){
	Order o;
	char line[256];
	int value;

	o.id = 0;
	o.status = Status::WAITING;
	o.master[0] = '\0';

	cout << "Ім'я клієнта: ";
	bool ok = readLine(line, sizeof(line));
	if (inputEnded) return false;
	if (!ok || !isValidName(line)){
		cout << "Помилка: ім'я має містити від 1 до 15 латинських літер." << endl;
		return false;
	}
	strcpy(o.client.name, line);

	cout << "Телефон (10 цифр): ";
	ok = readLine(line, sizeof(line));
	if (inputEnded) return false;
	if (!ok || !isValidPhone(line)){
		cout << "Помилка: телефон має складатися з 10 цифр і починатися з 0." << endl;
		return false;
	}
	strcpy(o.client.phone, line);

	cout << "Дата прийому (ДД.ММ.РРРР): ";
	ok = readLine(line, sizeof(line));
	if (inputEnded) return false;
	if (!ok){
		cout << "Помилка: дата має бути у форматі ДД.ММ.РРРР." << endl;
		return false;
	}
	if (!parseDate(line, o.date)) return false;

	cout << "Тип пристрою (1 телефон, 2 ноутбук, 3 телевізор): ";
	ok = readLine(line, sizeof(line));
	if (inputEnded) return false;
	if (!ok || !parseInt(line, value) || value < 1 || value > 3){
		cout << "Помилка: тип пристрою має бути 1, 2 або 3." << endl;
		return false;
	}
	o.type = (DeviceType)value;

	// запитуємо лише дані, що відповідають типу, і пишемо у відповідне поле union
	if (o.type == DeviceType::PHONE){
		cout << "Останні 6 цифр IMEI: ";
		ok = readLine(line, sizeof(line));
		if (inputEnded) return false;
		if (!ok || !parseImei(line, o.info.imei)){
			cout << "Помилка: потрібно рівно 6 цифр." << endl;
			return false;
		}
	} else if (o.type == DeviceType::LAPTOP){
		cout << "Серійний номер: ";
		ok = readLine(line, sizeof(line));
		if (inputEnded) return false;
		if (!ok || !isValidSerial(line)){
			cout << "Помилка: серійний номер має містити від 1 до 11 великих латинських літер і цифр." << endl;
			return false;
		}
		strcpy(o.info.serial, line);
	} else {
		cout << "Діагональ (дюймів): ";
		ok = readLine(line, sizeof(line));
		if (inputEnded) return false;
		if (!ok || !parseInches(line, o.info.inches)){
			cout << "Помилка: діагональ має бути від 19 до 100 дюймів." << endl;
			return false;
		}
	}

	cout << "Опис несправності: ";
	ok = readLine(line, sizeof(line));   // буфер більший за 81, щоб помітити задовгий опис
	if (inputEnded) return false;
	if (!ok || !isValidProblem(line)){
		cout << "Помилка: опис має містити від 1 до 80 байтів (до 80 латинських або до 40 кириличних літер)." << endl;
		return false;
	}
	strcpy(o.problem, line);

	cout << "Пріоритет (1 звичайний, 2 підвищений, 3 терміновий): ";
	ok = readLine(line, sizeof(line));
	if (inputEnded) return false;
	if (!ok || !parseInt(line, value) || value < 1 || value > 3){
		cout << "Помилка: пріоритет має бути 1, 2 або 3." << endl;
		return false;
	}
	o.priority = value;

	cout << "Вартість (обернений польський запис): ";
	ok = readLine(line, sizeof(line));
	if (inputEnded) return false;
	if (!ok){
		cout << "Помилка у виразі: вираз задовгий." << endl;
		return false;
	}
	if (!evalRPN(line, o.price)) return false;

	// усі поля коректні: лише тепер видаємо номер і змінюємо структури
	o.id = nextId++;
	OrderNode *node = pushBack(list, o);
	queueInsert(q, &node->data);   // у черзі лише вказівник на дані вузла журналу
	pushAction(actions, ActionType::ADD, o);

	cout << "Замовлення №" << o.id << " додано: вартість " << o.price
	     << " грн, у черзі на ремонт: " << q.size << "." << endl;
	return true;
}

// 2. Журнал замовлень
void printJournal(const OrderList &list, const Queue &q){
	if (list.head == nullptr){
		cout << "Журнал порожній." << endl;
		return;
	}

	// рамки й кириличний заголовок — готові рядки, бо setw рахує байти
	const char *border = "+-----+-----------------+------------+------------+--------+----------------+----+---------+-----------+";
	cout << border << endl;
	cout << "| №   | Клієнт          | Телефон    | Дата       | Тип    | Деталі         | Пр | Статус  | Вартість  |" << endl;
	cout << border << endl;
	for (OrderNode *p = list.head; p != nullptr; p = p->next){
		cout << p->data << endl;
	}
	cout << border << endl;
	cout << "Усього замовлень: " << list.size << ", у черзі на ремонт: " << q.size << endl;
}

// 3. Видати замовлення майстру
void assignOrder(Queue &q, Master *&nextMaster){
	Order *o = queuePop(q);
	if (o == nullptr){
		cout << "Черга на ремонт порожня." << endl;
		return;
	}

	o->status = Status::REPAIR;
	strcpy(o->master, nextMaster->name);
	cout << "Замовлення №" << o->id << " (пріоритет " << o->priority
	     << ") передано майстру " << nextMaster->name << "." << endl;
	cout << "Несправність: " << o->problem << endl;
	cout << "У черзі залишилось: " << q.size << endl;

	nextMaster = nextMaster->next;   // по колу
}

// 4. Завершити ремонт
bool finishRepair(OrderList &list, Master *nextMaster){
	int id;
	if (!readId(id)) return false;

	OrderNode *node = findById(list, id);
	if (node == nullptr){
		cout << "Замовлення №" << id << " не знайдено." << endl;
		return false;
	}
	Order &o = node->data;
	if (o.status == Status::WAITING){
		cout << "Замовлення №" << id << " ще не передано майстру." << endl;
		return false;
	}
	if (o.status == Status::DONE){
		cout << "Замовлення №" << id << " уже завершено." << endl;
		return false;
	}

	Master *m = findMaster(nextMaster, o.master);
	o.status = Status::DONE;
	m->done++;
	m->revenue = m->revenue + o.price;

	cout << "Ремонт замовлення №" << id << " завершено. Майстер " << m->name
	     << ": виконано " << m->done << ", виручка " << m->revenue << " грн." << endl;
	return true;
}

// 5. Видалити замовлення
bool deleteOrder(OrderList &list, Queue &q, Action *&actions){
	int id;
	if (!readId(id)) return false;

	OrderNode *node = findById(list, id);
	if (node == nullptr){
		cout << "Замовлення №" << id << " не знайдено." << endl;
		return false;
	}
	if (node->data.status != Status::WAITING){
		cout << "Видалити можна лише замовлення, яке очікує в черзі." << endl;
		return false;
	}

	pushAction(actions, ActionType::REMOVE, node->data);   // копія до звільнення вузла
	queueRemove(q, &node->data);                           // спершу з черги, потім з журналу
	removeNode(list, node);

	cout << "Замовлення №" << id << " видалено. У журналі: " << list.size
	     << ", у черзі: " << q.size << "." << endl;
	return true;
}

// 6. Скасувати останню дію
void undoAction(OrderList &list, Queue &q, Action *&actions){
	Action a;
	if (!popAction(actions, a)){
		cout << "Немає дій для скасування." << endl;
		return;
	}

	if (a.kind == ActionType::REMOVE){
		OrderNode *node = pushBack(list, a.order);
		queueInsert(q, &node->data);
		cout << "Скасовано видалення замовлення №" << a.order.id
		     << ": його повернуто в кінець журналу і в чергу." << endl;
		return;
	}

	OrderNode *node = findById(list, a.order.id);
	if (node == nullptr){
		cout << "Замовлення №" << a.order.id << " уже немає в журналі." << endl;
	} else if (node->data.status != Status::WAITING){
		cout << "Додавання замовлення №" << a.order.id
		     << " скасувати неможливо: його вже передано майстру." << endl;
	} else {
		queueRemove(q, &node->data);
		removeNode(list, node);
		cout << "Скасовано додавання замовлення №" << a.order.id
		     << ": його вилучено з журналу і черги." << endl;
	}
}

// 7. Звіт
void report(const OrderList &list, Master *nextMaster){
	if (list.size == 0){
		cout << "Журнал порожній." << endl;
	} else {
		Order **arr = new Order*[list.size];
		int i = 0;
		for (OrderNode *p = list.head; p != nullptr; p = p->next){
			arr[i++] = &p->data;
		}
		sortOrders(arr, list.size);

		cout << "Замовлення за вартістю:" << endl;
		for (i = 0; i < list.size; i++){
			char price[16];
			snprintf(price, sizeof(price), "%d.%02d", arr[i]->price.hrn, arr[i]->price.kop);
			cout << "№" << left << setw(5) << arr[i]->id << right << setw(9) << price
			     << " грн  " << statusText(arr[i]->status) << endl;
		}

		cout << "Різниця між найдорожчим і найдешевшим: "
		     << (arr[0]->price - arr[list.size - 1]->price) << " грн" << endl;
		delete[] arr;
	}

	cout << "Виручка за завершеними ремонтами: " << revenue(list.head) << " грн" << endl;

	cout << "Майстри, починаючи з наступного в черзі:" << endl;
	Master *p = nextMaster;
	do {
		cout << left << setw(24) << p->name << right << "виконано: " << p->done
		     << ", виручка: " << p->revenue << " грн" << endl;
		p = p->next;
	} while (p != nextMaster);
}

// 8. Розвернути журнал
void reverseJournal(OrderList &list){
	if (list.head == nullptr){
		cout << "Журнал порожній." << endl;
		return;
	}
	reverseList(list);
	cout << "Журнал розвернуто: тепер першим іде замовлення №" << list.head->data.id
	     << ", останнім №" << list.tail->data.id << "." << endl;
}

int main(){
	OrderList list = {nullptr, nullptr, 0};
	Queue queue = {nullptr, 0};
	Master *nextMaster = nullptr;
	Action *actions = nullptr;

	// Ввід майстрів
	if (!readMasters(nextMaster)){
		return 1;
	}

	// Головне меню
	int choice = -1;
	do {
		printMenu();

		// Ввід пункту меню
		char line[32];
		bool ok = readLine(line, sizeof(line));
		if (inputEnded) break;
		if (!ok || !parseInt(line, choice)){
			cout << "Помилка: введіть номер пункту меню." << endl;
			choice = -1;
			continue;
		}

		switch (choice){
			case 1:
				addOrder(list, queue, actions);
				break;
			case 2:
				printJournal(list, queue);
				break;
			case 3:
				assignOrder(queue, nextMaster);
				break;
			case 4:
				finishRepair(list, nextMaster);
				break;
			case 5:
				deleteOrder(list, queue, actions);
				break;
			case 6:
				undoAction(list, queue, actions);
				break;
			case 7:
				report(list, nextMaster);
				break;
			case 8:
				reverseJournal(list);
				break;
			case 0:
				cout << "Вихід з програми." << endl;
				break;
			default:
				cout << "Помилка: пункту " << choice << " немає в меню." << endl;
				break;
		}
	} while (choice != 0 && !inputEnded);

	// Звільнення пам'яті
	freeList(list);
	freeQueue(queue);
	freeActions(actions);
	freeRing(nextMaster);
	return 0;
}