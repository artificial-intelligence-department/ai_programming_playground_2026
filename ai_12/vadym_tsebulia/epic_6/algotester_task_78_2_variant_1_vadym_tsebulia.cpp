/*
Algotester Lab 78v1: двозв'язний список (шаблон класу)
Цебуля Вадим
ШІ-12
*/
#include <iostream>
#include <cstring>

using namespace std;

// == Шаблон класу ==

template <typename T>
class DoublyLinkedList{
private:
	struct Node{
		T value;
		Node *prev;
		Node *next;
	};

	Node *head;
	Node *tail;
	int count;

	// Вузол з заданим індексом (прохід від head)
	Node *nodeAt(int index) const{
		Node *p = head;
		for (int i = 0; i < index; i++){
			p = p->next;
		}
		return p;
	}

public:
	DoublyLinkedList(){
		head = nullptr;
		tail = nullptr;
		count = 0;
	}

	~DoublyLinkedList(){
		Node *p = head;
		while (p != nullptr){
			Node *next = p->next;
			delete p;
			p = next;
		}
	}

	DoublyLinkedList(const DoublyLinkedList &) = delete;
	DoublyLinkedList &operator=(const DoublyLinkedList &) = delete;

	// Вставка n значень так, щоб перше отримало індекс index (index == size — у кінець)
	void insert(int index, const T *values, int n){
		if (n <= 0) return;

		Node *after = (index == count) ? nullptr : nodeAt(index);   // перед ним вставляємо
		Node *before = (after == nullptr) ? tail : after->prev;

		for (int i = 0; i < n; i++){
			Node *node = new Node;
			node->value = values[i];
			node->prev = before;
			node->next = after;

			if (before != nullptr) before->next = node;
			else head = node;   // вставили на самий початок
			before = node;      // наступний ставимо після щойно вставленого
		}

		if (after != nullptr) after->prev = before;
		else tail = before;     // вставляли в кінець
		count += n;
	}

	// Видалення n вузлів, починаючи з index
	void erase(int index, int n){
		if (n <= 0) return;

		Node *first = nodeAt(index);
		Node *before = first->prev;
		Node *p = first;
		for (int i = 0; i < n; i++){
			Node *next = p->next;
			delete p;
			p = next;
		}
		// p — перший вузол після видаленого шматка (або nullptr)
		if (before != nullptr) before->next = p;
		else head = p;
		if (p != nullptr) p->prev = before;
		else tail = before;
		count -= n;
	}

	int size() const{
		return count;
	}

	T get(int index) const{
		return nodeAt(index)->value;
	}

	void set(int index, const T &value){
		nodeAt(index)->value = value;
	}

	// Елементи через пробіл; перенос рядка — у main
	friend ostream &operator<<(ostream &os, const DoublyLinkedList &list){
		for (Node *p = list.head; p != nullptr; p = p->next){
			os << p->value;
			if (p->next != nullptr) os << ' ';
		}
		return os;
	}
};

int main(){
	DoublyLinkedList<int> list;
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
			list.insert(index, values, n);
			delete[] values;
		} else if (strcmp(cmd, "erase") == 0){
			int index, n;
			cin >> index >> n;
			list.erase(index, n);
		} else if (strcmp(cmd, "size") == 0){
			cout << list.size() << '\n';
		} else if (strcmp(cmd, "get") == 0){
			int index;
			cin >> index;
			cout << list.get(index) << '\n';
		} else if (strcmp(cmd, "set") == 0){
			int index, value;
			cin >> index >> value;
			list.set(index, value);
		} else if (strcmp(cmd, "print") == 0){
			cout << list << '\n';
		}
	}

	return 0;
}