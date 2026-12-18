#include <iostream>
#include <cstring>
using namespace std;

struct Node{
    char* key;
    Node* prev;
    Node* next;
};

Node* createNode(const char* text){
    Node* p = new Node;
    p->key = new char[strlen(text) + 1];
    strcpy(p->key, text);
    p->prev = nullptr;
    p->next = nullptr;
    return p;
}

void addEnd(Node*& head, Node*& tail, const char* text){
    Node* p = createNode(text);
    p->prev = tail;
    if (tail != nullptr){
        tail->next = p;
    }
    else {
        head = p;
    }
    tail = p;
}

void addBeginning(Node*& head, Node*& tail, const char* text){
    Node* p = createNode(text);
    p->next = head;
    if (head != nullptr){
        head->prev = p;
    }
    else {
        tail = p;
    }
    head = p;
}

void printList(Node* head){
    if (head == nullptr){
        cout << "Список порожній.\n";
        return;
    }
    int number = 1;
    while (head != nullptr){
        cout << number << ". " << head->key << '\n';
        head = head->next;
        number++;
    }
}

void deleteNode(Node*& head, Node*& tail, Node* p){
    if (p->prev != nullptr){
        p->prev->next = p->next;
    }
    else {
        head = p->next;
    }

    if (p->next != nullptr){
        p->next->prev = p->prev;
    }
    else {
        tail = p->prev;
    }

    delete[] p->key;
    delete p;
}

void deleteList(Node*& head, Node*& tail){
    while (head != nullptr){
        deleteNode(head, tail, head);
    }
}

bool createList(Node*& head, Node*& tail, int n){
    char text[256];
    for (int i = 0; i < n; i++){
        cout << "Елемент " << i + 1 << ": ";
        if (!cin.getline(text, 256)){
            return false;
        }
        addEnd(head, tail, text);
    }
    return true;
}

int main(){
    Node* head = nullptr;
    Node* tail = nullptr;
    int n, k;
    char text[256];

    cout << "Введіть кількість елементів: ";
    if (!(cin >> n) || n < 0){
        return 0;
    }
    cin.ignore(10000, '\n');

    if (!createList(head, tail, n)){
        deleteList(head, tail);
        return 0;
    }
    cout << "\nПочатковий список:\n";
    printList(head);

    cout << "\nВведіть K: ";
    if (!(cin >> k) || k < 0 || k > n){
        deleteList(head, tail);
        return 0;
    }

    bool* marked = new bool[n + 1]{};
    for (int i = 0; i < k; i++){
        int number;
        cout << "Номер для видалення: ";
        if (!(cin >> number)){
            delete[] marked;
            deleteList(head, tail);
            return 0;
        }
        if (number < 1 || number > n || marked[number]){
            cout << "Недійсний або повторюваний номер. Спробуйте ще раз.\n";
            i--;
        } else {
            marked[number] = true;
        }
    }
    cin.ignore(10000, '\n');

    Node* p = head;
    for (int i = 1; p != nullptr; i++){
        Node* next = p->next;
        if (marked[i]){
            deleteNode(head, tail, p);
            cout << "\nСписок після видалення:\n";
            printList(head);
        }
        p = next;
    }
    delete[] marked;

    for (int i = 0; i < k; i++){
        cout << "\nНовий елемент " << i + 1 << ": ";
        if (!cin.getline(text, 256)){
            deleteList(head, tail);
            return 0;
        }
        addBeginning(head, tail, text);
        cout << "Список після вставлення:\n";
        printList(head);
    }

    deleteList(head, tail);
    cout << "\nСписок після очищення:\n";
    printList(head);
    return 0;
}