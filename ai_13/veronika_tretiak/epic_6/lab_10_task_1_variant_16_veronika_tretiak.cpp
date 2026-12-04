/*
Задача: Лабораторна робота №10 
Автор: Вероніка Третяк
Варіант: №16
*/
#include <iostream>
#include <cstring>

using namespace std;

struct Node {
    char* key;
    Node* prev;
    Node* next;
};
struct List {
    Node* head;
    Node* tail;
};
void createList(List& list);
void addToEnd(List& list, const char* word);
void printList(const List& list);
bool deletekey(List& list, const char* key);
void addK(List& list, int k);
void destroyList(List& list);

int main(){
List list;
createList(list);

int n;
cout << "Скільки слів додати до списку?: ";
cin >> n;
for(int i = 0; i < n; i++){
    char word[100];
    cout << "Введіть слово: ";
    cin.width(sizeof(word));
    cin >> word;
    addToEnd(list, word);
    printList(list);
}
char key[100];
cout << "Введіть ключ для видалення: " << endl;
cin >> key;
if(deletekey(list, key)){
    cout << "Ключ видалено.";
}else{
    cout << "Не знайдено елементу." << endl;
}
int k;
cout << "Кількість елементів яку додати:";
cin >> k;
if(k > 0){
    addK(list, k);
}
cout << "Фінальний список:" << endl;
printList(list);
destroyList(list);
cout << "Список знищено." << endl;
printList(list);
return 0;
}
void createList(List& list){
    list.head = nullptr;
    list.tail = nullptr;
}
void addToEnd(List& list, const char* word){
    Node* newNode = new Node;
    newNode->key = new char[strlen(word) + 1];
    strcpy(newNode->key, word);
    newNode->prev = nullptr;
    newNode->next = nullptr;
    if(list.head == nullptr){
        list.head = newNode;
        list.tail = newNode;
    }
    else{
        list.tail->next = newNode;
        newNode->prev = list.tail;
        list.tail = newNode;
    }
}
void printList(const List& list){
    if(list.head == nullptr){
        cout << "Список порожній." << endl;
        return;
    }
    Node* current = list.head;
    cout << "Список: ";
    while(current != nullptr){
        cout << current->key << " ";
        current = current->next;
    }
    cout << endl;
}
bool deletekey(List& list, const char* key){
    Node* current = list.head;
    while(current != nullptr && strcmp(current->key, key) != 0){
        current = current->next;
    }
    if(current == nullptr){
        return false;
    }
    if(current->prev != nullptr){
        current->prev->next = current->next;
    }else{
        list.head = current->next;
    }
    if(current->next != nullptr){
        current->next->prev = current->prev;
    }else{
        list.tail = current->prev;
    }
    delete[] current->key;
    delete current;
    return true;
}
void addK(List& list, int k){
    char word[100];
    for(int i = 0; i < k; i++){
        cout << "Введіть слово:";
        cin >> word;
        addToEnd(list, word);
        printList(list);
    }
}
void destroyList(List& list){
    Node* current = list.head;
    while(current != nullptr){
        Node* nextNode = current->next;
        delete[] current->key;
        delete current;
        current = nextNode;
    }
    list.head = nullptr;
    list.tail = nullptr;
}