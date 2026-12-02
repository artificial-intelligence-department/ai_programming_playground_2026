#include <iostream>

using namespace std;

struct Node {
    int key;
    Node *prev, *next;
};
struct List{ Node *head = nullptr, *tail = nullptr; };

void printList(const List &list){
    if(list.head == nullptr){
        cout << "Список порожній" << endl;
    }
    else{
        for(Node *p = list.head; p != nullptr; p =  p->next){
             cout << p->key << " ";
        }
        cout << endl;
    }
}

void addToBack(List &list, int key){
    Node *newNode = new Node{key, list.tail, nullptr};
    if(list.tail != nullptr){
        list.tail->next = newNode;      // старий хвіст вказує на новий вузол
    }
    else{
        list.head = newNode;            // список був порожній: новий вузол стає головою
    }
    list.tail = newNode;
}

void destroyList(List &list){
    while(list.head != nullptr){
        Node *t = list.head;      // запам'ятати
        list.head = list.head->next;   // зсунути
        delete t;
    }
    list.tail = nullptr;
}

void removeNode(List &list, Node *delNode){
    if(delNode->prev != nullptr){
        delNode->prev->next = delNode->next;    // лівий сусід тепер вказує на правого
    }
    else{
        list.head = delNode->next;              // видаляємо голову: головою стає наступний
    }
    if(delNode->next != nullptr){
        delNode->next->prev = delNode->prev;    // правий сусід тепер вказує на лівого
    }
    else{
        list.tail = delNode->prev;              // видаляємо хвіст: хвостом стає попередній
    }
    delete delNode;
}

Node * getNth(const List &list, int num){
    if(num < 1){
        return nullptr;
    }
    Node *p = list.head;
    for(int i = 1; i < num && p != nullptr; i++){
        p = p->next;
    }
    return p;
}

void deleteBefore(List &list, int num, int k){
    Node *target = getNth(list, num);
    if(target == nullptr){
        cout << "Номера немає" << endl; 
        return;
    }
    else if(k < 1){
        cout << "К повинно бути не менше за 1" << endl;
        return;
    }
    else if(k > (num - 1)){
        cout << "Перед елементом лише " << num - 1 << " елементів" << endl;
        return;
    }
    for(int i = 0 ; i < k; i++){
        removeNode(list, target->prev);
    }
}

void addKToBack(List &list, int k){
    for(int i = 0; i < k; i++){
        int key;
        cout << "Введіть число" << endl;
        cin >> key;
        addToBack(list, key);
    }
}

int main(){
    List mainList;
    printList(mainList);

    int n = 0;
    cout << "Введіть кількість елементів " << endl;
    cin >> n;
    if(n < 1){
        cout << "К-сть елементів повинна бути не менше 1" << endl;
        return 1;
    }
    addKToBack(mainList, n);
    printList(mainList);

    int num = 0;
    cout << "Введіть номер " << endl;
    cin >> num;
    int k = 0;
    cout << "Введіть К " << endl;
    cin >> k;
    deleteBefore(mainList, num, k);
    printList(mainList);

    cout << "Введіть К для додавання " << endl;
    cin >> k;
    addKToBack(mainList, k);
    printList(mainList);

    destroyList(mainList);
    printList(mainList);

    return 0;
}
