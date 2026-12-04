/*
lab 10
variant 13
Лисюк Андріана
ШІ-13
*/
#include <iostream>
#include <cstring>

using namespace std;

struct Node {
    char* key;
    Node* prev;
    Node* next;
};
struct DoublyLinkedList {
    Node* head;
    Node* tail;
    int size;
};
DoublyLinkedList createList() {
    DoublyLinkedList list;
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
    return list;
}
Node* createNode(const char* str) {
    Node* newNode = new Node;
    newNode->key = new char[strlen(str)+1];
    strcpy(newNode->key, str);
    newNode->prev = nullptr;
    newNode->next = nullptr;
    return newNode;
}
void pushBack(DoublyLinkedList& list, const char* str){
    Node* newNode = createNode(str);
    if (list.tail == nullptr){
        list.head = list.tail = newNode;
    } else {
        newNode->prev = list.tail;
        list.tail->next = newNode;
        list.tail = newNode;
    }
    list.size++;
}
void printList(const DoublyLinkedList& list) {
    if (list.head == nullptr){
        cout << "Список порожній!" << endl;
        return;
    }
    Node* cur = list.head;
    while (cur != nullptr) {
        cout << cur->key;
        if (cur->next != nullptr){
            cout << " <-> ";
        }
        cur = cur->next;
    }
    cout << " (розмір: " << list.size << ")" << endl;
}
void deleteFirstK(DoublyLinkedList& list, int k){
    if (list.head == nullptr){
        cout << "Неможливо видалити елементи: список уже порожній." << endl;
        return;
    }
    if (k <= 0) {
        cout << "Кількість елементів для видаленння має бути більшою за 0." << endl;
        return;
    }
    int deletedCount = 0;
    while (deletedCount < k && list.head != nullptr) {
        Node* temp = list.head;
        list.head = list.head->next;
        if (list.head != nullptr) {
            list.head->prev = nullptr;
        } else {
            list.tail = nullptr;
        }
        delete []temp->key;
        delete temp;
        list.size--;
        deletedCount++;
    }
    cout << "Видалено елементів: " << deletedCount << endl;
}
bool insertAfterChar(DoublyLinkedList& list, char targetChar, const char* newStr) {
    Node* cur = list.head;
    while (cur != nullptr) {
        if (cur->key[0] == targetChar) {
            Node* newNode = createNode(newStr);
            newNode->prev = cur;
            newNode->next = cur->next;

            if (cur->next != nullptr) {
                cur->next->prev = newNode;
            } else {
                list.tail = newNode;
            }
            cur->next = newNode;
            list.size++;
            return true;
        }
        cur = cur->next;
    }
    return false;
}
void destroyList(DoublyLinkedList& list) {
    Node* cur = list.head;
    while (cur != nullptr) {
        Node* nextNode = cur->next;
        delete[] cur->key;
        delete cur;
        cur = nextNode;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}
int main() {
    DoublyLinkedList list = createList();

    int n;
    cout << "Введіть кількість елементів списку: ";
    cin >> n;

    char buffer[256];
    for (int i = 0; i < n; i++) {
        cout << "Елемент [" << i + 1 << "]: ";
        cin >> buffer;
        pushBack(list, buffer);
    }

    cout << "\nСформований список:" << endl;
    printList(list);

    int k;
    cout << "\nВведіть K (скільки перших елементів знищити): ";
    cin >> k;
    deleteFirstK(list, k);

    cout << "Список після видалення K перших елементів:" << endl;
    printList(list);

    char targetChar;
    cout << "\nВведіть початковий символ для пошуку елемента: ";
    cin >> targetChar;
    cout << "Введіть новий рядок для вставки: ";
    cin >> buffer;

    if (insertAfterChar(list, targetChar, buffer)) {
        cout << "Список після додавання елемента:" << endl;
        printList(list);
    } else {
        cout << "Елемент, що починається з '" << targetChar << "', не знайдено." << endl;
    }

    cout << "\nЗнищення списку..." << endl;
    destroyList(list);
    printList(list);

    return 0;
}