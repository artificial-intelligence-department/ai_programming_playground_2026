#include <iostream>
#include <cstring>
using namespace std;
struct Node{
    char* data;
    Node* prev;
    Node* next;
};
Node* createNode(const char* text){
    Node* node = new Node;
    node -> prev = nullptr;
    node -> next = nullptr;
    node->data = new char[strlen(text)+1];
    strcpy(node -> data, text);
    return node;
}
void addBack(Node*& head, Node*& tail, const char* text){
    Node* node = createNode(text);
    if ( head == nullptr) {
        head = node;
        tail = node;
    }
    else {
        tail -> next = node;
        node -> prev = tail;
        tail = node;
    }
}
void createList(Node*& head, Node*& tail){
    int n;
    cout<<"Enter number of elements: ";
    cin>>n;
    cin.ignore();
    for (int i = 0; i<n; i++){
        char text[256];
        cin.getline(text, 256);
        addBack(head,tail,text);

    }
}
void printList(Node* head){
    Node* current = head;
    if (head == nullptr){
        cout<<"List is empty"<<endl;
        return;
    }
    while (current != nullptr){
        cout<<current->data<<endl;
        current = current -> next;
    }
}
void deleteElement(Node*& head, Node*& tail, int number){
    Node* current = head;
    int i = 1;
    while ( current != nullptr && i < number){
        current = current -> next;
        i++;
    }
    if ( current == nullptr || number < 1){
        cout<<"Invalid number"<< endl;
        return;
    }
    if(current->prev != nullptr){
        current->prev->next = current->next;
    }
    else{
        head = current ->next;
    }
    if (current -> next != nullptr){
        current->next->prev = current->next;
    }
    else{
        tail = current->prev;
    }
    delete [] current -> data;
    delete current;
}
void addFront(Node*& head, Node*& tail, const char* text){
    Node* node = createNode(text);
    if ( head == nullptr) {
        head = node;
        tail = node;
    }
    else {
       node->next = head;
       head ->prev = node;
       head = node;
}
}
void addElements(Node*& head, Node*& tail){
    int k;
    cout<<"Enter number of new elements: ";
    cin>>k;
    cin.ignore();
    if (k<=0){
        return;
    }
    char** texts = new char*[k];
    for (int i = 0; i<k; i++){
        texts[i] = new char[256];
        cin.getline(texts[i],256);
    }
    for (int i = k-1; i>=0; i--){
        addFront (head,tail,texts[i]);
        delete []texts[i];
    }
    delete[] texts;
}
void deleteList(Node*& head, Node*& tail){
    Node* current = head;
    while (current !=nullptr){
        Node* next = current -> next;
        delete [] current -> data;
        delete current;
        current = next;
    }
    head = nullptr;
    tail = nullptr;
}
int main() {
    Node* head = nullptr;
    Node* tail = nullptr;
    createList(head,tail);
    printList(head);
    int number;
    cout<<"Enter element number to delete: "<< endl;
    cin>>number;
    deleteElement(head, tail,number);
    printList(head);
    addElements(head,tail);
    printList(head);
    deleteList(head,tail);
    printList(head);
    return 0;
}
