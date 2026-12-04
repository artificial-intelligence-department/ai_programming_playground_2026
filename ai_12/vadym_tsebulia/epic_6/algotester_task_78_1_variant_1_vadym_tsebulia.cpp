/*
Algotester Lab 78v1: двозв'язний список (структура)
Цебуля Вадим
ШІ-12
*/
#include <iostream>
#include <cstring>

using namespace std;

// == Структури ==

struct ListNode{
	int value;
	ListNode *prev;
	ListNode *next;
};

struct List{
	ListNode *head;
	ListNode *tail;
	int size;
};

// == Операції над списком ==

// Вузол з заданим індексом (прохід від head)
ListNode *nodeAt(const List &list, int index){
	ListNode *p = list.head;
	for (int i = 0; i < index; i++){
		p = p->next;
	}
	return p;
}

// Вставка n значень так, щоб перше отримало індекс index (index == size — у кінець)
void insertAt(List &list, int index, const int *values, int n){
	if (n <= 0) return;

	ListNode *after = (index == list.size) ? nullptr : nodeAt(list, index);   // перед ним вставляємо
	ListNode *before = (after == nullptr) ? list.tail : after->prev;

	for (int i = 0; i < n; i++){
		ListNode *node = new ListNode;
		node->value = values[i];
		node->prev = before;
		node->next = after;

		if (before != nullptr) before->next = node;
		else list.head = node;   // вставили на самий початок
		before = node;           // наступний ставимо після щойно вставленого
	}

	if (after != nullptr) after->prev = before;
	else list.tail = before;     // вставляли в кінець
	list.size += n;
}

// Видалення n вузлів, починаючи з index
void eraseAt(List &list, int index, int n){
	if (n <= 0) return;

	ListNode *first = nodeAt(list, index);
	ListNode *before = first->prev;
	ListNode *p = first;
	for (int i = 0; i < n; i++){
		ListNode *next = p->next;
		delete p;
		p = next;
	}
	// p — перший вузол після видаленого шматка (або nullptr)
	if (before != nullptr) before->next = p;
	else list.head = p;
	if (p != nullptr) p->prev = before;
	else list.tail = before;
	list.size -= n;
}

int getValue(const List &list, int index){
	return nodeAt(list, index)->value;
}

void setValue(List &list, int index, int value){
	nodeAt(list, index)->value = value;
}

// Елементи через пробіл; перенос рядка — у main
ostream &operator<<(ostream &os, const List &list){
	for (ListNode *p = list.head; p != nullptr; p = p->next){
		os << p->value;
		if (p->next != nullptr) os << ' ';
	}
	return os;
}

void freeList(List &list){
	ListNode *p = list.head;
	while (p != nullptr){
		ListNode *next = p->next;
		delete p;
		p = next;
	}
	list.head = list.tail = nullptr;
	list.size = 0;
}

int main(){
	List list = {nullptr, nullptr, 0};
	int q;
	cin >> q;

	char cmd[16];
	for (int i = 0; i < q; i++){
		cin >> cmd;

		if (strcmp(cmd, "insert") == 0){
			int index, n;
			cin >> index >> n;
			int *values = new int[n > 0 ? n : 1];
			for (int j = 0; j < n; j++) cin >> values[j];
			insertAt(list, index, values, n);
			delete[] values;
		} else if (strcmp(cmd, "erase") == 0){
			int index, n;
			cin >> index >> n;
			eraseAt(list, index, n);
		} else if (strcmp(cmd, "size") == 0){
			cout << list.size << '\n';
		} else if (strcmp(cmd, "get") == 0){
			int index;
			cin >> index;
			cout << getValue(list, index) << '\n';
		} else if (strcmp(cmd, "set") == 0){
			int index, value;
			cin >> index >> value;
			setValue(list, index, value);
		} else if (strcmp(cmd, "print") == 0){
			cout << list << '\n';
		}
	}

	freeList(list);
	return 0;
}