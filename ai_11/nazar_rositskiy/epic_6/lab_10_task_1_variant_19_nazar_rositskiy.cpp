#include <iostream>
#include <cstring>

using namespace std;

struct Node{
    char* key;
    Node* prev;
    Node* next;
};

struct List{
    Node* head;
    Node* tail;
    int size;
};

List* createList(){
    List* list = new List;
    list->head = nullptr;
    list->tail = nullptr;
    list->size = 0;
    return list;
}

void addToFront(List* list, char* word){

    Node* newNode = new Node;
    newNode->key = new char[256];
    strcpy(newNode->key, word);

    newNode->prev = nullptr;
    newNode->next = list->head;

    if (list->head != nullptr) {
        list->head->prev = newNode;
    } else {
        list->tail = newNode;
    }

    list->head = newNode;
    list->size++;

}

void addToBack(List* list, char* word){

    Node* newNode = new Node;
    newNode->key = new char[256];
    strcpy(newNode->key, word);

    newNode->prev = list->tail;
    newNode->next = nullptr;

    if (list->tail != nullptr) {
        list->tail->next = newNode;
    } else {
        list->head = newNode;     
    }

    list->tail = newNode;
    list->size++;

}

void printList(List* list){

    if(list->size == 0){
        cout << "Cписок порожній";
        return;
    }
    Node* curr = list->head;
    for(int i = 1; i <= list->size; i++){
        cout << i << " " << curr->key << endl;
        curr = curr->next;
    }

}

void deleteByN(List* list, int N){
    
    if (list == nullptr || N < 1 || N > list->size) {
        cout << "Некоректний номер елемента!" << endl;
        return;
    }

    Node* curr = list->head;
    for(int i = 1; i < N; i++){
        curr = curr->next;
    }

    if (curr->prev != nullptr) {
        curr->prev->next = curr->next; 
    } else {
        list->head = curr->next;      
    }

    if (curr->next != nullptr) {
        curr->next->prev = curr->prev; 
    } else {
        list->tail = curr->prev;       
    }


    delete[] curr->key; 
    delete curr;        
    list->size--;
}

void deleteList(List*& list) {
    if (list == nullptr) return;

    Node* curr = list->head;
    while (curr != nullptr) {
        Node* nextNode = curr->next; 
        delete[] curr->key;         
        delete curr;                
        curr = nextNode;            
    }

    delete list;    
    list = nullptr; 
}

int main(){

    List* myList = createList();

    int n;
    cout << "Скільки елементів додати в початковий список (char)";
    cin >> n;

    char word[256];
    cout << "Ведіть слова(до 255 символів)";
    for(int i = 0; i < n; i++){
        cin >> word;
        addToBack(myList, word);
    }

    int k, N;
    cout << "Скільки елементів видалити ";
    cin >> k;
    for(int i = 0; i < k; i++){
        cout << "Введіть номер елемента ";
        cin >> N;
        deleteByN(myList, N);
        printList(myList); 
    }


    cout << "Скільки елементів додати в початок ";
    cin >> k;
    for(int i = 0; i < k; i++){
        cout << "Введіть слово ";
        cin >> word;
        addToFront(myList, word);
        printList(myList);
    }
    
    deleteList(myList);
    
}