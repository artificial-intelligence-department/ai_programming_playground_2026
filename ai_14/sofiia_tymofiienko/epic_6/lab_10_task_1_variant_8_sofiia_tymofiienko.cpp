#include <iostream>
using namespace std;

struct Node {
    int data;       
    Node* prev;
    Node* next;
};
struct List {
    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;
};
Node* makeNode(int val) {
    Node* n = new Node;
    n->data = val;
    n->prev = nullptr;
    n->next = nullptr;
    return n;
}
bool readInt(int& x) {
    if (cin >> x) return true;
    if (cin.eof()) return false;
    cin.clear();
    cin.ignore(100000, '\n');
    return false;
}
void pushBack(List& l, int val) {
    Node* n = makeNode(val);
    n->prev = l.tail;
    if (l.tail != nullptr) l.tail->next = n;
    else l.head = n;                
    l.tail = n;
    l.size++;
}
void pushFront(List& l, int val) {
    Node* n = makeNode(val);
    n->next = l.head;
    if (l.head != nullptr) l.head->prev = n;
    else l.tail = n;                 
    l.head = n;
    l.size++;
}
void createList(List& l, int n) {
    for (int i = 0; i < n; i++) {
        int val;
        if (!readInt(val)) { cout << "Помилка: потрібне ціле число.\n"; return; }
        pushBack(l, val);
    }
}
void addKToFront(List& l, int k) {
    int* tmp = new int[k];
    for (int i = 0; i < k; i++) {
        if (!readInt(tmp[i])) {
            cout << "Помилка: потрібне ціле число. Нічого не додано.\n";
            delete[] tmp;
            return;
        }
    }
    for (int i = k - 1; i >= 0; i--)   
        pushFront(l, tmp[i]);
    delete[] tmp;
}
void deleteAfter(List& l, int pos) {
    if (pos < 1 || pos > l.size) {
        cout << "Елемента з таким номером немає.\n";
        return;
    }
    if (pos == l.size) {
        cout << "Після останнього елемента нічого видаляти.\n";
        return;
    }
    Node* curr = l.head;
    for (int i = 1; i < pos; i++) curr = curr->next;

    Node* toDelete = curr->next;
    curr->next = toDelete->next;
    if (toDelete->next != nullptr) toDelete->next->prev = curr;
    else l.tail = curr;              
    delete toDelete;
    l.size--;
}
void printList(const List& l) {
    if (l.head == nullptr) { cout << "Список порожній.\n"; return; }
    for (const Node* p = l.head; p != nullptr; p = p->next)
        cout << p->data << ' ';
    cout << '\n';
}
void clearList(List& l) {
    Node* p = l.head;
    while (p != nullptr) {
        Node* nxt = p->next;        
        delete p;
        p = nxt;
    }
    l.head = nullptr;
    l.tail = nullptr;
    l.size = 0;
}
int main(){
    List list;
    int choice;
    do {
        cout << "\n--- МЕНЮ ---\n"
             << "1. Створити список\n"
             << "2. Додати K елементів у початок\n"
             << "3. Видалити елемент після заданого номера\n"
             << "4. Надрукувати список\n"
             << "5. Знищити список\n"
             << "0. Вихід\n"
             << "Ваш вибір: ";
        if (!readInt(choice)) {
            if (cin.eof()) break;
            cout << "Помилка: введіть число.\n";
            choice = -1;
            continue;
        }
        if (choice == 1) {
            int n;
            cout << "Кількість елементів: ";
            if (!readInt(n) || n < 0) { cout << "Помилка: некоректна кількість.\n"; continue; }
            clearList(list);                     
            cout << "Введіть елементи: ";
            createList(list, n);
        } else if (choice == 2) {
            int k;
            cout << "K: ";
            if (!readInt(k) || k < 0) { cout << "Помилка: некоректне K.\n"; continue; }
            cout << "Введіть " << k << " елементів: ";
            addKToFront(list, k);
        } else if (choice == 3) {
            int pos;
            cout << "Номер елемента (з 1), після якого видалити: ";
            if (!readInt(pos)) { cout << "Помилка: потрібне ціле число.\n"; continue; }
            deleteAfter(list, pos);
        } else if (choice == 4) {
            printList(list);
        } else if (choice == 5) {
            clearList(list);
            cout << "Список знищено.\n";
        } else if (choice != 0) {
            cout << "Немає такого пункту.\n";
        }
    } while (choice != 0);

    clearList(list);   
    return 0;
}
