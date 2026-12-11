#include <iostream>
using namespace std;

//Вимога 16: використана своя структура даних для створення вузла однозв'язного списку
struct Node{
    int value;
    Node* next;
};

int main(){
    int n;
    cin >> n;
    
    // Вимога 17: використано вказівники для створення, зв'язування, обходу та видалення вузлів динамічного списку в пам'яті
    Node* head = nullptr;
    Node* tail = nullptr;

    for(int i = 0; i < n; i++){
        int a;
        cin >> a;

        Node* newNode = new Node;
        newNode->value = a;
        newNode->next = nullptr;

        if(head == nullptr){
            head = newNode;
            tail = newNode;
        }
        else{
            tail->next = newNode;
            tail = newNode;
        }
    }

    int count = 0;
    Node* current = head;

    while(current != nullptr && current->next != nullptr){
        if(current->value % 2 != current->next->value % 2){
            count++;
        }
        current = current->next;
    }
    cout << count;

    while(head != nullptr){
        Node* t = head;
        head = head->next;
        delete t;
    }
    return 0;
}