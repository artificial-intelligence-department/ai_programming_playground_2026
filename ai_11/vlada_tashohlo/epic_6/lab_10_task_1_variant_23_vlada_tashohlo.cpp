
#include <iostream>
#include <cstring>
using namespace std;

struct Node {
    char* key;
    Node* next;
    Node* prev;
};

// Створення порожнього списку
Node* createList() {
    return nullptr;
}

// Створення нового елемента
Node* createNode(char* key) {
    Node* node = new Node;
    
    node->key = new char[strlen(key) + 1];
    strcpy(node->key, key);
    
    node->next = nullptr;
    node->prev = nullptr;
    
    return node;
}

// Додавання елемента в кінець списку
void addToEnd(Node*& head, char* key) {
    Node* node = createNode(key);
    
    if (head == nullptr) {
        head = node;
        return;
    }
    
    Node* current = head;
    
    while (current->next != nullptr) {
        current = current->next;
    }
    
    current->next = node;
    node->prev = current;
}

// Друк списку
void printList(Node* head) {
    if (head == nullptr) {
        cout << "Список порожній" << endl;
        return;
    }
    
    Node* current = head;
    
    cout << "Список: ";
    
    while (current != nullptr) {
        cout << current->key << " ";
        current = current->next;
    }
    
    cout << endl;
}

// Пошук елемента за ключем
Node* findKey(Node* head, char* key) {
    Node* current = head;
    
    while (current != nullptr) {
        if (strcmp(current->key, key) == 0) {
            return current;
        }
        
        current = current->next;
    }
    
    return nullptr;
}

// Знищення елемента із заданим ключем
void deleteByKey(Node*& head, char* key) {
    Node* current = findKey(head, key);
    
    if (current == nullptr) {
        cout << "Елемент не знайдено" << endl;
        return;
    }
    
    if (current->prev != nullptr) {
        current->prev->next = current->next;
    }
    else {
        head = current->next;
    }
    
    if (current->next != nullptr) {
        current->next->prev = current->prev;
    }
    
    delete[] current->key;
    delete current;
    
    cout << "Елемент знищено" << endl;
}

// Додавання K елементів після заданого ключа
void addKAfterKey(Node* head, char* key, int k) {
    Node* target = findKey(head, key);
    
    if (target == nullptr) {
        cout << "Елемент не знайдено" << endl;
        return;
    }
    
    Node* current = target;
    
    for (int i = 0; i < k; i++) {
        char value[100];
        
        cout << "Введіть ключ нового елемента: ";
        cin >> value;
        
        Node* node = createNode(value);
        
        node->next = current->next;
        node->prev = current;
        
        if (current->next != nullptr) {
            current->next->prev = node;
        }
        
        current->next = node;
        current = node;
    }
}

// Знищення всього списку
void destroyList(Node*& head) {
    Node* current = head;
    
    while (current != nullptr) {
        Node* nextNode = current->next;
        
        delete[] current->key;
        delete current;
        
        current = nextNode;
    }
    
    head = nullptr;
}

// Головна функція
int main() {
    Node* head = createList();
    
    int n;
    cout << "Введіть кількість початкових елементів: ";
    cin >> n;
    
    for (int i = 0; i < n; i++) {
        char value[100];
        
        cout << "Введіть ключ: ";
        cin >> value;
        
        addToEnd(head, value);
    }
    
    printList(head);
    
    char key[100];
    
    cout << "Введіть ключ елемента для знищення: ";
    cin >> key;
    
    deleteByKey(head, key);
    printList(head);
    
    cout << "Введіть ключ, після якого додати елементи: ";
    cin >> key;
    
    int k;
    cout << "Введіть K: ";
    cin >> k;
    
    addKAfterKey(head, key, k);
    printList(head);
    
    destroyList(head);
    
    cout << "Список знищено" << endl;
    
    return 0;
}