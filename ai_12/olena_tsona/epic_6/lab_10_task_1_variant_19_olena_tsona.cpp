#include <iostream>
#include <cstring>

using namespace std;

struct Node {
    char* key;   
    Node* prev;  
    Node* next;  
};


char* copyString(const char* src) {
    char* dest = new char[strlen(src) + 1]; 
    strcpy(dest, src);
    return dest;
}


void createList(Node*& head, Node*& tail) {
    head = nullptr;
    tail = nullptr;
}

void pushBack(Node*& head, Node*& tail, const char* value) {
    Node* newNode = new Node;
    newNode->key = copyString(value);
    newNode->next = nullptr;
    newNode->prev = tail;

    if (tail != nullptr) {
        tail->next = newNode;
    } else {
        head = newNode; 
    }
    tail = newNode;
}

void addKToFront(Node*& head, Node*& tail, int k) {
    for (int i = 0; i < k; i++) {
        char buffer[256];
        cout << "Введіть ключ для нового елемента " << (i + 1) << ": ";
        cin >> buffer;

        Node* newNode = new Node;
        newNode->key = copyString(buffer);
        newNode->prev = nullptr;
        newNode->next = head;

        if (head != nullptr) {
            head->prev = newNode;
        } else {
            tail = newNode; 
        }
        head = newNode;
    }
}

void deleteNode(Node*& head, Node*& tail, Node* target) {
    if (target == nullptr) return;

    if (target->prev != nullptr) {
        target->prev->next = target->next;
    } else {
        head = target->next; 
    }

    if (target->next != nullptr) {
        target->next->prev = target->prev;
    } else {
        tail = target->prev; 
    }

    delete[] target->key; 
    delete target;        
}

void deleteKByPositions(Node*& head, Node*& tail, int k) {
    if (head == nullptr) {
        cout << "Список порожній, видаляти нічого.\n";
        return;
    }

    for (int i = 0; i < k; i++) {
        if (head == nullptr) {
            cout << "Список став порожнім, решту номерів пропущено.\n";
            break;
        }

        int pos;
        cout << "Введіть номер елемента для видалення (починаючи з 1): ";
        cin >> pos;

        if (pos < 1) {
            cout << "Некоректний номер! Пропускаємо.\n";
            continue;
        }

        
        Node* current = head;
        int index = 1;
        while (current != nullptr && index < pos) {
            current = current->next;
            index++;
        }

        if (current != nullptr) {
            cout << "Видаляємо елемент " << pos << " зі значенням \"" << current->key << "\"\n";
            deleteNode(head, tail, current);
        } else {
            cout << "Елемента з номером " << pos << " не існує.\n";
        }
    }
}


void printList(Node* head) {
    if (head == nullptr) {
        cout << "Список порожній\n";
        return;
    }

    cout << "Список: ";
    Node* current = head;
    int num = 1;
    while (current != nullptr) {
        cout << "(" << num << ") " << current->key;
        if (current->next != nullptr) {
            cout << " <-> ";
        }
        current = current->next;
        num++;
    }
    cout << "\n";
}

void destroyList(Node*& head, Node*& tail) {
    Node* current = head;
    while (current != nullptr) {
        Node* nextNode = current->next; 
        delete[] current->key;          
        delete current;                 
        current = nextNode;             
    }
    head = nullptr;
    tail = nullptr;
}

int main() {
    Node* head;
    Node* tail;

    createList(head, tail);
    cout << "1. Створено порожній список:\n";
    printList(head);

    pushBack(head, tail, "alpha");
    pushBack(head, tail, "beta");
    pushBack(head, tail, "gamma");
    pushBack(head, tail, "delta");
    cout << "\nСформовано початковий список:\n";
    printList(head);

    
    int kDelete;
    cout << "\nСкільки елементів хочете видалити за номерами (K)? ";
    cin >> kDelete;
    deleteKByPositions(head, tail, kDelete);
    cout << "Після видалення:\n";
    printList(head);

    
    int kAdd;
    cout << "\nСкільки елементів хочете додати у початок списку (K)? ";
    cin >> kAdd;
    addKToFront(head, tail, kAdd);
    cout << "Після додавання у початок:\n";
    printList(head);

    
    destroyList(head, tail);
    cout << "\nПісля повного знищення списку:\n";
    printList(head);

    return 0;
}