#include <iostream>
#include <cstring>
#include <cctype>

using namespace std;

struct Node {
    char *key;
    Node *next = nullptr;
    Node *prev = nullptr;
};

struct List {
    Node *head = nullptr;
    Node *tail = nullptr;
    int size = 0;
};
// додавання елемента в кінець списку
void push(List &list, const char* text) {
    Node *node = new Node;
    node->key = new char[strlen(text) + 1];
    strcpy(node->key, text);

    node->prev = list.tail;
    
    if (list.tail != nullptr) {
        list.tail->next = node;
        list.tail = node;
    } else {
        // якщо список порожній новий вузол стає і головою і хвостом
        list.tail = node;
        list.head = node;
    }
    list.size++;
}
// вивід списку від початку до кінця
void printList(const List &list) {
    if (list.size == 0) {
        cout << "Список порожній\n";
        return;
    }
    Node *cur = list.head;
    cout << "Список записів: ";
    while(cur != nullptr) {
        cout << cur->key << " ";
        cur = cur->next;
    }
    cout << endl;
}
// видалення K останніх елементів з хвоста списку
void deleteK(List &list, int K) {
    if (K <= 0) return;
    if (K > list.size) {
        cout << "Недостатньо елементів у списку\n";
        return;
    }

    for (int i = 0; i < K; i++) {
        Node *temp = list.tail;
        list.tail = list.tail->prev;
        
        if (list.tail != nullptr) {
            list.tail->next = nullptr;
        } else {
            list.head = nullptr;
        }
        delete[] temp->key;
        delete temp;
        list.size--;
    }
}
// пошук елемента за ключем (strcmp) і вставка нового вузла після нього
void insertAfter(List &list, const char* target, const char* newText) {
    Node *cur = list.head;
    while(cur != nullptr) {
        if (strcmp(cur->key, target) == 0) {
            break;
        }
        cur = cur->next;
    }

    if (cur == nullptr) {
        cout << "Такого елементу не знайдено\n";
        return;
    }
    Node *newNode = new Node;
    newNode->key = new char[strlen(newText) + 1];
    strcpy(newNode->key, newText);

    // переприв'язуємо 4 вказівники між cur newNode та наступним елементом
    newNode->prev = cur;
    newNode->next = cur->next;

    if (cur->next != nullptr) {
        cur->next->prev = newNode;
    } else {
        list.tail = newNode;
    }
    cur->next = newNode;
    list.size++;
}
// повне очищення списку та звільнення динамічної пам'яті
void clearList(List &list) {
    while (list.head != nullptr) {
        Node *temp = list.head;
        list.head = list.head->next;
        delete[] temp->key;
        delete temp;
    }
    list.tail = nullptr;
    list.size = 0;
}
// захист від некоректного вводу (якщо замість числа введуть букви)
int input() {
    int x;
    while (true) {
        cin >> x;
        if (cin.fail()) {
            cout << "Помилка! Введіть ціле число: ";
            cin.clear();
            cin.ignore(10000, '\n');
        } else {
            cin.ignore(10000, '\n');
            return x;
        }
    }
}
// формування початкового списку з n елементів
List createList(int n) {
    List list;
    char buffer[256];
    for (int i = 0; i < n; i++) {
        cout << "Введіть " << i + 1 << "-й елемент: ";
        cin >> buffer;
        push(list, buffer);
    }
    return list;
}

int main() {
    cout << "Введіть кількість елементів списку: ";
    int n = input();
    while (n <= 0 || n > 10) {
        cout << "Кількість має бути від 1 до 10: ";
        n = input();
    }

    List list = createList(n);
    printList(list);

    cout << "\nВведіть кількість елементів K для видалення з кінця: ";
    int K = input();
    while (K < 0 || K > 10) {
        cout << "Число К має бути цілим числом від 1 до 10: ";
        K = input();
    }
    deleteK(list, K);
    printList(list);

    char target[256], newText[256];
    cout << "\nВведіть ключ, після якого вставити елемент: ";
    cin >> target;

    cout << "Введіть новий елемент: ";
    cin >> newText;

    insertAfter(list, target, newText);
    printList(list);

    cout << endl;
    clearList(list);
    printList(list);

    return 0;
}