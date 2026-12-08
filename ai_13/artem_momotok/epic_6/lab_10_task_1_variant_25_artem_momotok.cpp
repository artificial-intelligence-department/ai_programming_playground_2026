/*  
    Lab 10v25, Момоток Артем, ШІ-13
*/
#include <iostream>
#include <cstring>
using namespace std;

const int LEN = 256;

// Вузол двозв’язного списку: key зберігає рядок, prev і next — сусідів
struct Node {
    char* key;      
    Node* prev;
    Node* next;
};

// Початок, кінець і поточна кількість вузлів списку
struct List {
    Node* head;
    Node* tail;
    int size;
};

// Створює вузол і копіює ключ у власну динамічну пам’ять
Node* newNode(const char* s) {
    Node* p = new Node;
    p->key = new char[strlen(s) + 1];
    strcpy(p->key, s);
    p->prev = p->next = nullptr;
    return p;
}

// Додає новий вузол у кінець, оновлюючи зв’язки та розмір списку
void pushBack(List& l, const char* s) {
    Node* p = newNode(s);
    if (l.tail == nullptr) {
        l.head = l.tail = p;
    } else {
        p->prev = l.tail;
        l.tail->next = p;
        l.tail = p;
    }
    l.size++;
}

// Вставляє вузол перед заданим 
void insertBefore(List& l, Node* target, const char* s) {
    Node* p = newNode(s);
    p->next = target;
    p->prev = target->prev;
    if (target->prev != nullptr) target->prev->next = p;
    else                         l.head = p;    
    target->prev = p;
    l.size++;
}

// Зчитує n ключів і формує список послідовним додаванням у кінець
List createList(int n) {
    List l;
    l.head = l.tail = nullptr;
    l.size = 0;
    char buf[LEN];
    for (int i = 1; i <= n; i++) {
        cout << "Ключ елемента " << i << ": ";
        cin.getline(buf, LEN);
        pushBack(l, buf);
    }
    return l;
}

// Додає K нових вузлів перед елементом 
bool addKBefore(List& l, int pos, int K) {
    if (pos < 1 || pos > l.size || K < 1) return false;

    Node* target = l.head;
    for (int i = 1; i < pos; i++) target = target->next;

    char buf[LEN];
    for (int i = 1; i <= K; i++) {
        cout << "Ключ нового елемента " << i << ": ";
        cin.getline(buf, LEN);
        insertBefore(l, target, buf);
    }
    return true;
}

// Видаляє перший вузол із ключем 
bool deleteByKey(List& l, const char* s) {
    for (Node* p = l.head; p != nullptr; p = p->next) {
        if (strcmp(p->key, s) == 0) {
            if (p->prev != nullptr) p->prev->next = p->next;
            else                    l.head = p->next;  
            if (p->next != nullptr) p->next->prev = p->prev;
            else                    l.tail = p->prev;  
            delete[] p->key;
            delete p;
            l.size--;
            return true;
        }
    }
    return false;
}

// Виводить ключі списку з їхніми порядковими номерами
void printList(const List& l) {
    if (l.head == nullptr) {
        cout << "Список порожній\n";
        return;
    }
    int i = 1;
    for (Node* p = l.head; p != nullptr; p = p->next)
        cout << i++ << ") " << p->key << "\n";
}


// Звільняє пам’ять усіх вузлів і скидає стан списку
void destroyList(List& l) {
    while (l.head != nullptr) {
        Node* t = l.head;
        l.head = l.head->next;
        delete[] t->key;
        delete t;
    }
    l.tail = nullptr;
    l.size = 0;
}

int main() {
    int n;
    cout << "Кількість елементів: ";
    cin >> n;
    cin.ignore();

    // Створення початкового списку та показ його вмісту
    List list = createList(n);
    cout << "\nПочатковий список:\n";
    printList(list);

    char buf[LEN];
    cout << "\nКлюч для видалення: ";
    cin.getline(buf, LEN);
    // Спочатку видаляється перший елемент із введеним ключем
    if (deleteByKey(list, buf)) cout << "Елемент видалено.\n";
    else                        cout << "Елемента з таким ключем немає.\n";
    printList(list);

    int pos, K;
    cout << "\nНомер елемента, перед яким додавати: ";
    cin >> pos;
    cout << "Скільки елементів додати (K): ";
    cin >> K;
    cin.ignore();

    // Після видалення додаємо K елементів перед вказаною позицією
    if (addKBefore(list, pos, K)) {
        cout << "\nСписок після додавання:\n";
        printList(list);
    } else {
        cout << "Некоректний номер елемента або K.\n";
    }

    // Звільняємо динамічну пам’ять 
    destroyList(list);
    return 0;
}