/*
Задача: Lab 10 Task 1 (Variant - 17)
Виконав: Сукач Андрій (ШІ-14)
*/
#include <iostream>
#include <cstring>
using namespace std;

struct Node{
    char* key;
    Node* prev;
    Node* next; 
    
};
    Node* head = nullptr; 
    Node* tail = nullptr;

// Додавання нового слова в КІНЕЦЬ списку (для початкового заповнення).
    void pushBack(Node*& head, Node*& tail, const char* word) {
    Node* newNode = new Node;
    newNode -> key = new char[strlen(word) + 1];
    strcpy(newNode->key, word);
    newNode -> next = nullptr;
    newNode -> prev = nullptr;
    if (head == nullptr){
        head = newNode;
        tail = newNode;
    } else {tail -> next = newNode;
            newNode -> prev = tail;
            tail = newNode;
    }
}

void pushFront(Node*& head, Node*& tail, const char* word){
    Node* newNode = new Node;
    newNode -> key = new char[strlen(word) + 1];
    strcpy(newNode->key, word);
    newNode -> next = nullptr;
    newNode -> prev = nullptr;
    if (head == nullptr){
        head = newNode;
        tail = newNode;
} else {head -> prev = newNode;
        newNode -> next = head;
        head = newNode;
    }
}
void delElement(Node*& head, Node*& tail, int pos){
    Node* element = head;
    for (int i = 1; i < pos; i++){
    element = element -> next;
    }
    if (element->prev != nullptr){
        element->prev->next = element->next; // лівий тепер вказує на правого
    } else {
        head = element -> next;
    }

    if(element->next != nullptr){
        element->next->prev = element->prev; // правий тепер вказує на лівого
    } else {
        tail = element -> prev;
    }

    delete[] element->key;
    delete element;
}

void printList(Node* head) {
   if (head == nullptr) {
    cout << "Список порожній";
   } else {
    Node* curr = head;
    while(curr != nullptr){
        cout << curr -> key << " ";
        curr = curr -> next;
    }
   }
   cout << endl;
}

void deleteList(Node*& head, Node*& tail){
    while (head != nullptr){
        Node* temp = head;
        head = head->next;
        delete[] temp->key;
        delete temp;
        tail = nullptr;
    }
}

int main(){
int n;
cout << "Введіть кількість слів: ";
cin >> n;


char buffer[100];

cout << "введіть слова:";
for (int i = 0; i < n; i++) {
    cin >> buffer;                
    pushBack(head, tail, buffer);  // передали його у функцію
}

printList(head);

int pos;
cout << "Введіть номер елемента який буде знищений: ";
cin >> pos;
if (pos < 1 || pos > n) {
    cout << "помилка заданого номера нема в списку"; 
    return 0;
}

delElement(head, tail, pos);

printList(head);


int k;
cout << "Введіть кількість елементів які будуть додані у початок списку:";
cin >> k;

char buf[100];
for (int i = 0; i < k; i++){
cin >> buf;
pushFront(head, tail, buf);
}

printList(head);

deleteList(head,tail);

return 0;
}