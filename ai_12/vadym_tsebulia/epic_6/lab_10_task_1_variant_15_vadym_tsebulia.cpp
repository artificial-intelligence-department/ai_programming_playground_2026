/*
Лабораторна робота №10, варіант 15
Записи в лінійному списку містять ключове поле типу char* (рядок символів).
Сформувати двонаправлений список. Знищити K елементів з кінця списку.
Додати елемент після елемента із заданим ключем.
Цебуля Вадим
ШІ-12
*/
#include <iostream>
#include <cstring>

using namespace std;

const int MAX_WORD = 64;   // максимальна довжина слова + '\0'

// Вузол двонаправленого списку
struct Node{
	char *key;
	Node *prev;
	Node *next;
};

// Список: вказівники на перший і останній елементи та кількість
struct List{
	Node *head;
	Node *tail;
	int size;
};

// Копія рядка в динамічній пам'яті
char *copyString(const char *s){
	char *res = new char[strlen(s) + 1];
	strcpy(res, s);
	return res;
}

// 1. Створення порожнього списку
void createList(List &list){
	list.head = nullptr;
	list.tail = nullptr;
	list.size = 0;
}

// Додавання в кінець (для формування списку)
void pushBack(List &list, const char *value){
	Node *node = new Node;
	node->key = copyString(value);
	node->next = nullptr;
	node->prev = list.tail;

	if (list.tail != nullptr) list.tail->next = node;
	else list.head = node;   // список був порожній
	list.tail = node;
	list.size++;
}

// Вилучення останнього елемента
void popBack(List &list){
	Node *node = list.tail;
	list.tail = node->prev;
	if (list.tail != nullptr) list.tail->next = nullptr;
	else list.head = nullptr;   // видалили єдиний
	delete[] node->key;
	delete node;
	list.size--;
}

// 3. Знищення K елементів з кінця списку
bool deleteFromEnd(List &list, int k){
	if (k > list.size){
		cout << "Помилка: у списку лише " << list.size << " елементів." << endl;
		return false;
	}
	for (int i = 0; i < k; i++){
		popBack(list);
	}
	return true;
}

// Пошук першого елемента з заданим ключем
Node *findByKey(const List &list, const char *key){
	for (Node *p = list.head; p != nullptr; p = p->next){
		if (strcmp(p->key, key) == 0) return p;
	}
	return nullptr;
}

// 2. Додавання елемента після елемента із заданим ключем
bool insertAfterKey(List &list, const char *key, const char *value){
	Node *target = findByKey(list, key);
	if (target == nullptr){
		cout << "Елемента з ключем \"" << key << "\" у списку немає." << endl;
		return false;
	}

	Node *node = new Node;
	node->key = copyString(value);
	node->prev = target;
	node->next = target->next;

	if (target->next != nullptr) target->next->prev = node;
	else list.tail = node;   // вставили після останнього
	target->next = node;
	list.size++;
	return true;
}

// 4. Друк списку
void printList(const List &list){
	if (list.head == nullptr){
		cout << "Список порожній." << endl;
		return;
	}
	cout << "Список (" << list.size << "):";
	for (Node *p = list.head; p != nullptr; p = p->next){
		cout << " " << p->key;
	}
	cout << endl;
}

// 5. Знищення списку
void destroyList(List &list){
	Node *p = list.head;
	while (p != nullptr){
		Node *next = p->next;   // зберігаємо до delete
		delete[] p->key;
		delete p;
		p = next;
	}
	createList(list);
}

// Зчитування цілого числа з перевіркою діапазону
bool readInt(const char *prompt, int minValue, int maxValue, int &value){
	cout << prompt;
	if (!(cin >> value)){
		cout << "Помилка: потрібно ввести ціле число." << endl;
		return false;
	}
	if (value < minValue || value > maxValue){
		cout << "Помилка: число має бути від " << minValue << " до " << maxValue << "." << endl;
		return false;
	}
	return true;
}

// Зчитування одного слова з перевіркою довжини
bool readWord(char *word){
	cin.width(MAX_WORD);   // не даємо cin >> вийти за межі буфера
	if (!(cin >> word)) return false;
	if (strlen(word) >= MAX_WORD - 1){
		cout << "Помилка: слово задовге (максимум " << MAX_WORD - 2 << " символи)." << endl;
		return false;
	}
	return true;
}

int main(){
	List list;
	createList(list);
	printList(list);

	// Формування списку
	int n;
	if (!readInt("Кількість елементів списку: ", 1, 100, n)) return 1;
	cout << "Введіть " << n << " слів через пробіл: ";
	char word[MAX_WORD];
	for (int i = 0; i < n; i++){
		if (!readWord(word)){
			destroyList(list);
			return 1;
		}
		pushBack(list, word);
	}
	printList(list);

	// Знищення K елементів з кінця
	int k;
	if (!readInt("Скільки елементів видалити з кінця (K): ", 0, 100, k)){
		destroyList(list);
		return 1;
	}
	if (deleteFromEnd(list, k)){
		cout << "Видалено елементів: " << k << endl;
	}
	printList(list);

	// Додавання елемента після елемента із заданим ключем
	char key[MAX_WORD], value[MAX_WORD];
	cout << "Після якого ключа додати: ";
	if (!readWord(key)){
		destroyList(list);
		return 1;
	}
	cout << "Новий елемент: ";
	if (!readWord(value)){
		destroyList(list);
		return 1;
	}
	if (insertAfterKey(list, key, value)){
		cout << "Додано \"" << value << "\" після \"" << key << "\"." << endl;
	}
	printList(list);

	// Знищення списку
	destroyList(list);
	cout << "Список знищено." << endl;
	printList(list);

	return 0;
}