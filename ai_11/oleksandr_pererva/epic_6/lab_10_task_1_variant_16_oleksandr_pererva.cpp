/*
Lab 10 task 1
Перерва Олександр
ШІ-11
*/
#include <iostream>
#include <cstring>

using namespace std;

struct Node{
    char *key;
    Node *prev;
    Node *next;
};

struct List{
    Node *head;
    Node *tail;
    int size;
};

void createList(List &list){
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

void addToEnd(List &list, const char *key){
    Node *node = new Node;
    node->key = new char[strlen(key) + 1];
    strcpy(node->key, key);
    node->prev = list.tail;
    node->next = nullptr;
    if(list.tail != nullptr){
        list.tail->next = node;
    } else{
        list.head = node;
    }
    list.tail = node;
    list.size++;
}

bool freeKey(List &list, const char *key){
    Node *p = list.head;
    while(p != nullptr && strcmp(p->key, key) != 0){
        p = p->next;
    }
    if(p == nullptr) return false;
    if(p->prev != nullptr){
        p->prev->next = p->next;
    } else{
        list.head = p->next;
    }
    if(p->next != nullptr){
        p->next->prev = p->prev;
    } else{
        list.tail = p->prev;
    }
    delete[] p->key;
    delete p;
    list.size--;
    return true;
}

void printList(const List &list){
    if(list.head == nullptr){
        cout<<"Список порожній"<<endl;
        return;
    }
    cout<<"Список "<<list.size<<":";
    for(Node *p = list.head; p != nullptr; p = p->next){
        cout<<" "<<p->key;
    }
    cout<<endl<<"Обернений: ";
    for(Node *p = list.tail; p != nullptr; p = p->prev){
        cout<<" "<<p->key;
    }
    cout<<endl;
}

void freeList(List &list){
    while(list.head != nullptr){
        Node *k = list.head->next;
        delete[] list.head->key;
        delete list.head;
        list.head = k;
    }
    list.tail = nullptr;
    list.size = 0;
}

int main(){
    List list;
    createList(list);
    char key[100];
    int n, k;
    cout<<"Кількість елементв:  ";
    if(!(cin>>n) || n < 0){
        cout<<"Помилка"<<endl;
        return 1;
    }
    cin.ignore(1000, '\n');
    cout<<"Почататок "<<endl;
    printList(list);
    for(int i = 0; i < n; i++){
        cout<<"Ключ "<<i + 1<<": ";
        cin.getline(key, sizeof(key));
        if(cin.fail() || key[0] == '\0'){
            cout<<"Помилка"<<endl;
            freeList(list);
            return 1;
        }
        addToEnd(list, key);
        printList(list);
    }
    cout<<"Ключ який треба видалити: ";
    cin.getline(key, sizeof(key));
    if(cin.fail() || key[0] == '\0'){
        cout<<"Помилка"<<endl;
        freeList(list);
        return 1;
    }
    if(freeKey(list, key)){
        cout<<"Елемент "<<key<<" видалено"<<endl;
    } else{
        cout<<"Елемент "<<key<<" не знайдено"<<endl;
    }
    printList(list);
    cout<<"Скільки елементів додати в кінець (K): ";
    if(!(cin>>k) || k < 0){
        cout<<"Помилка"<<endl;
        freeList(list);
        return 1;
    }
    cin.ignore(1000, '\n');
    for(int i = 0; i < k; i++){
        cout<<"Ключ "<<i + 1<<": ";
        cin.getline(key, sizeof(key));
        if(cin.fail() || key[0] == '\0'){
            cout<<"Помилка"<<endl;
            freeList(list);
            return 1;
        }
        addToEnd(list, key);
        printList(list);
    }
    freeList(list);
    cout<<"Список видалено"<<endl;
    printList(list);
}