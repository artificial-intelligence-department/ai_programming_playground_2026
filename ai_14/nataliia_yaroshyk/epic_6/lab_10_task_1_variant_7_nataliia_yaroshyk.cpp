#include <iostream>
using namespace std;

struct Node{
    int key;
    Node* next;
    Node* prev;
};

struct DblList{
    int size;
    Node* head;
    Node* tail;
};

// Створення порожнього списку
DblList* createList(){
    DblList* list = new DblList;
    list->size = 0;
    list->head = nullptr;
    list->tail = nullptr;
    return list;
}

// Друк списку
void printList(DblList* list){
    if(list == nullptr || list->head == nullptr){
        cout << "Список порожній" << endl;
        return;
    }

    Node* p = list->head;
    while(p != nullptr){
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

// Додавання в кінець
void pushBack(DblList* list, int val){
    Node* tmp = new Node;
    tmp->key = val;
    tmp->next = nullptr;
    tmp->prev = list->tail;

    if(list->tail != nullptr){
        list->tail->next = tmp;
    }
    list->tail = tmp;

    if(list->head == nullptr){
        list->head = tmp;
    }
    list->size++;
}

// Видалення першого елемента
void popFront(DblList* list){
    if (list->head == nullptr){
        cout << "Список порожній, видаляти нічого" << endl;
        return;
    }

    Node* tmp = list->head;
    list->head = list->head->next;

    if(list->head != nullptr){
        list->head->prev = nullptr;
    }
    if(tmp == list->tail){
        list->tail = nullptr;
    }

    delete tmp;
    list->size--;
}

// Знищення списку
void deleteList(DblList*& list){
    if (list == nullptr) return;

    Node* p = list->head;
    Node* nextNode = nullptr;
    while(p != nullptr){
        nextNode = p->next;
        delete p;
        p = nextNode;
    }
    delete list;
    list = nullptr;
}

int main(){
    DblList* list = createList();
    cout << "Початковий список: ";
    printList(list);

    int n, x;
    cout << "Скільки елементів додати: ";
    cin >> n;
    for(int i = 0; i < n; i++){
        cout << "Введіть елемент " << i + 1 << ": ";
        cin >> x;
        pushBack(list, x);
    }

    cout << "Сформований список: ";
    printList(list);

    cout << "\nВидаляємо перший елемент" << endl;
    popFront(list);
    cout << "Список після видалення: ";
    printList(list);

    cout << "\nВведіть елемент для додавання в кінець: ";
    cin >> x;
    pushBack(list, x);
    cout << "Список після додавання: ";
    printList(list);

    cout << "\nЗнищуємо список" << endl;
    deleteList(list);
    printList(list);

    return 0;
}