/*
Task: lab 10 task 1 option 9
Name: Vasyl Yakubovskyi
Group: ШІ-14(II)
*/




#include<iostream>

using namespace std;

struct DNode{
    int key;
    DNode *prev = nullptr, *next = nullptr;
};

struct List { DNode *head = nullptr, *tail = nullptr; };


//функція для додавання елементів
void pushBack(List &list, int value){
    DNode *newDNode = new DNode{value, list.tail, nullptr};

    if (list.tail) list.tail->next = newDNode; else list.head = newDNode;
    list.tail = newDNode;

}
//функція для друку елементів
void printList(const List &list){
    if (list.head == nullptr) { cout << "Список порожній! " << endl; return ;}
    DNode*p = list.head;
    while(p != nullptr) {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

//функція для пошуку N елемента
DNode* getNth(const List &list, int N) {
   if (N < 1) return nullptr; 
    
    DNode* curr = list.head;
    for (int i = 1; i < N && curr != nullptr; i++) {
        curr = curr->next;
    }
    return curr; 
}


//функція для видалення k елементів
void deleteElements(List &list, int k, DNode *nEl){
    for(DNode *p = nEl->prev; p && k > 0; k--){
        DNode *t = p;
        if(p->prev){ 
            p->prev->next = p->next;
            p->next->prev = p->prev;
        }else{
            list.head = p->next;
            list.head->prev = nullptr;
        }
        p = p->prev;  
        delete t;
    }
}   

//функція для видалення всього списку
void deleteList(List &list){
    DNode *p = list.head;
    while(p){
        DNode *tmp = p;
        p = p->next;
        delete tmp;
    }
    list.head = nullptr;
    list.tail = nullptr;
}

int main (){
    int n = 0;
    cout << "Скільки елементів бажаєте додати: ";
    if(!(cin >> n) || n < 1){cout << "Помилка вводу!"; return 1;};
    int val = 0;
    List list;

    cout << "Додайте " << n << " елементів (цілих чисел): ";
    for(int i = 0; i < n; i++){
        if(!(cin >> val)) {cout << "Помилка вводу!";  deleteList(list); return 1;}
        pushBack(list ,val);
    }
    cout << "Елементи списку: " << endl;
    printList(list);

    int k = 0;
    cout << "Введіть k: ";
    if(!(cin >> k))  {cout << "Помилка вводу!";  deleteList(list); return 1;};

    int N = 0;
    cout << "Введіть № елелемента до якого знищити елементи: ";
    if(!(cin >> N))  {cout << "Помилка вводу!";  deleteList(list); return 1;};

    DNode *nEl = getNth(list, N);
    if(!nEl) {cout << "Такого елемента не існує!";  deleteList(list); return 1;};

    deleteElements(list, k, nEl);
    cout << "Оновлений список: ";
    printList(list);

    cout << "Введіть " << k << " елементів які додати в кінець: ";
    for(int i = 0; i < k; i++){
        if(!(cin >> val)) {cout << "Помилка вводу!"; return 1;}
        pushBack(list ,val);
    }
    cout << "Оновлений список після додання елементів: ";
    printList(list);


    deleteList(list);

    cout << "Список після видалення елементів - ";
    printList(list);

    return 0;
}