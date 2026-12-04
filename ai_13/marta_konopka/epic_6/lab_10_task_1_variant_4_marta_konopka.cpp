#include <iostream>
using namespace std;

struct Node{
    int data;
    Node* next;
};

void addToEnd(Node*& head, int value){
    Node* newNode = new Node;

    newNode->data = value;
    newNode->next = nullptr;

    if(head == nullptr){
        head = newNode;
        return;
    }
    Node* current = head;

    while(current->next != nullptr){
        current = current->next;
    }
    current->next = newNode;
}
Node* createList(){
    Node* head = nullptr;
    int n;

    cout << "Введіть кількість елементів: ";
    cin >> n;

    if(n < 0){
        cout << "Кількість не може бути від'ємною." << endl;
        return head;
    }
    for(int i = 0; i < n; i++){
        int value;
        
        cout << "Введіть елемент: ";
        cin >> value;

        addToEnd(head, value);
    }
    return head;
}

void printList(Node* head){
    if(head == nullptr){
        cout << "Список порожній" << endl;
        return;
    }

    Node* current = head;
    cout << "Список: ";

    while(current != nullptr){
        cout << current->data << " ";
        current = current->next;
    }
    cout << endl;
}

int countElements(Node* head){
    int count = 0;
    Node* current = head;
    
    while(current != nullptr){
        count++;
        current = current->next;
    }
    return count;
}

bool deleteElement(Node*& head, int position){
    if(head == nullptr || position < 1){
        return false;
    }
    if(position == 1){
        Node* t = head;
        head = head->next;
        delete t;
        return true;
    }
    Node* current = head;

    for(int i = 1; i < position - 1; i++){
        if(current->next == nullptr){
            return false;
        }
        current = current->next;
    }
    if(current->next == nullptr){
        return false;
    }
    Node* t = current->next;
    current->next = t->next;

    delete t;
    return true;
}

void insertElement(Node*& head, int position, int value){
    Node* newNode = new Node;

    newNode->data = value;

    if(position == 1){
        newNode->next = head;
        head = newNode;
        return;
    }
    Node* current = head;
    for(int i = 1; i < position - 1; i++){
        current = current->next;
    }

    newNode->next = current->next;
    current->next = newNode;
}

void insertKElements(Node*& head, int position, int k){
    int length = countElements(head);

    if(position < 1 || position > length + 1 || k < 0){
        cout << "Неправильна позиція або кількість елементів" << endl;
        return;
    }

    for(int i = 0; i < k; i++){
        int value;
        cout << "Введіть новий елемент: ";
        cin >> value;
        insertElement(head, position + i, value);
    }
}

void destroyList(Node*& head){
    while(head != nullptr){
        Node* t = head;
        head = head->next;
        delete t;
    }
}
int main(){
    Node* head = createList();

    cout << endl << "Початковий список: " << endl;
    printList(head);

    int position;

    cout << endl << "Введіть номер елемента для видалення: ";
    cin >> position;

    if(deleteElement(head, position)){
        cout << "Елемент видалено" << endl;
    }
    else{
        cout << "Елемента з таким номером немає" << endl;
    }
    printList(head);

    int k;

    cout << endl << "Введіть кількість елементів для додавання: " ;
    cin >> k;

    cout << "Введіть номер, починаючи з якого додавати елементи:  ";
    cin >> position;

    insertKElements(head, position, k);

    cout << "Список після додавання: " << endl;
    printList(head);

    destroyList(head);

    cout << endl << "Список після знищення: " << endl;
    printList(head);
    
    return 0;
}
