/*  
Лабораторна 10 завдання 1
Варіант 8
Ярошенко Володимир 
11 група 
*/
#include <iostream>
using namespace std;

struct DNode {
int key;
DNode *prev, *next;
};
struct List {DNode *head = nullptr; DNode *tail = nullptr;};

void pushback(List& l, int key) {
    DNode* n = new DNode{key, l.tail, nullptr}; 
    if (l.tail) l.tail->next = n; else l.head = n;
    l.tail = n;
}

void printList(const List& l) {
if(l.head == nullptr && l.tail == nullptr) {
    cout << "Список порожній!";
    return;
}
for(DNode *p = l.head; p !=nullptr; p = p->next) 
    cout << p->key << ' ';
cout << endl;
}
void erase(List& l, DNode* cur) {
    DNode * p  = cur ? cur->next : l.head;
    if(!p) return;
    DNode* nxt = p->next;
    if(cur) cur->next = nxt; else l.head = nxt;
    if(nxt) nxt->prev = cur; else l.tail = cur;
    delete p;
}
void eraseNum(List& l, int k) {
    DNode* cur = l.head;
    for (int i = 1; i < k && cur; i++) cur = cur->next;
    if (cur) erase(l, cur);
}
void addToHead(List& l, int key ) {
DNode *n = new DNode{key, nullptr, l.head};
    if(l.head) l.head->prev = n; else l.tail = n;
    l.head =  n;
}
void addToHead_k(List& l, int k) {
    for(int i =0; i<k; i++) {
    int x;
    cout << "Введіть число: ";
    cin >> x;
    addToHead(l, x);
}
}
void deleteList(List& l) {
    while(l.head) {
        DNode *t = l.head;
        l.head = l.head->next;
        delete t;
    }
    l.tail = nullptr;
}
int main() {
List lst;
int k =0, n=0, count =0;
cout << "Введіть кількість чисел для списку: " << endl;
cin >> n;
for(int i =0; i < n; i++) {
    int x =0;
cout << "Введіть число: ";
cin >> x;
    pushback(lst, x);
}
printList(lst);
cout << "Введіть номер числа після якого буде знищено список: " << endl;
cin >> k;
eraseNum(lst, k);
printList(lst);
cout << "Введіть кількість доданих елементів до списку: ";
cin >>count;
addToHead_k(lst, count);
printList(lst);
deleteList(lst);
    return 0;
}