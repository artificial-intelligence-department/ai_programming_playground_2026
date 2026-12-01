/*lab 10 V 24
Sofiia Chovhan*/

#include <iostream>
#include <cstring>
#include <cstdio>
using namespace std;

struct Node {
    char* key;
    Node* prev;
    Node* next;
};
int main() {
    int n;
printf("Enter the number of elements: ");
    scanf("%d", &n);

    Node* head = nullptr;
    Node* tail = nullptr;
    for (int i = 0; i < n; i++){
Node* p = new Node;
p ->key = new char[100];
printf("Enter your word: ");
scanf("%99s", p->key);
p-> prev = nullptr;
p ->next = nullptr;
if( head == nullptr){
    head = p;
    tail = p;
}
else {

    p -> prev = tail;
    tail-> next = p;
    tail = p;
}
    }
Node* p = head;
while( p!= nullptr){
printf("%s ", p->key);
p = p-> next;

}
printf("\n");

int dnumber;
printf("Enter number of elements to delete: ");
scanf("%d", &dnumber);

p = head;
for( int i = 1; i <= (dnumber - 1); i++){
p = p -> next;
}

if(p-> prev != nullptr){
    p-> prev -> next = p-> next;
}
else{ head = p-> next;
}

if(p-> next != nullptr){

    p-> next -> prev = p-> prev;

}
else{

    tail = p-> prev;
}

delete[] p-> key;
delete p;
p = nullptr;

char search[100];
printf("Enter the key: ");
scanf("%99s", search);
p = head;

while( p!= nullptr){
if(strcmp(p->key, search) == 0){
    break;
}
p = p->next;

}
if (p == nullptr) {
    printf("Key not found!\n");
}
else {
int k;
printf("Enter K: ");
scanf("%d", &k);
for( int i = 0; i < k; i++){
Node* q = new Node;
q-> key = new char[100];

printf("Enter your word: ");
scanf("%99s", q->key);
q-> next = p;
q-> prev = p-> prev; 
if(p->prev != nullptr){
    p->prev ->next = q;
}
else{
    head = q;
}
p-> prev = q;
}
for(int i = 0; i < k; i++){
    Node* q = new Node;
    q-> key = new char[100];
    printf("Enter your word: ");
scanf("%99s", q->key);
q-> prev = p;
q-> next = p-> next;
if(p-> next != nullptr){
    p->next->prev = q;

}
else{
    tail = q;
}
p-> next = q;
p = q;
}
}
printf("Final list: ");

p = head;

while (p != nullptr) {
    printf("%s ", p->key);
    p = p->next;
}

printf("\n");

// Виведення у зворотному напрямку
printf("Reversed list: ");

p = tail;

while (p != nullptr) {
    printf("%s ", p->key);
    p = p->prev;
}

printf("\n");

// Звільнення пам'яті
while (head != nullptr) {
    p = head;
    head = head->next;

    delete[] p->key;
    delete p;
}

tail = nullptr;
p = nullptr;
    return 0;
}