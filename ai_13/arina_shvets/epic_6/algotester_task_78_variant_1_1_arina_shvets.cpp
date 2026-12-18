#include <iostream>
#include <cstring>
using namespace std;

struct Node{
    int data;
    Node* prev;
    Node* next;
};

struct List{
    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;
};

Node* getNode(const List& list, int index){
    if (index < list.size / 2){
        Node* p = list.head;
        for (int i = 0; i < index; i++){ 
            p = p->next;
        }
        return p;
    }
    Node* p = list.tail;
    for (int i = list.size - 1; i > index; i--){ 
        p = p->prev;
    }
    return p;
}

void insert(List& list, int index, int n){
    if (n == 0){
    return;
    }

    Node* right = (index == list.size) ? nullptr : getNode(list, index);
    Node* left = (right == nullptr) ? list.tail : right->prev;

    for (int i = 0; i < n; i++){
        int value;
        cin >> value;
        Node* p = new Node{value, left, right};
        if (left != nullptr){ 
            left->next = p;
        }
        else {
            list.head = p;
        }
        if (right != nullptr){
            right->prev = p;
        } 
        else {
            list.tail = p;
        }
        left = p;
        list.size++;
    }
}

void erase(List& list, int index, int n) {
    if (n == 0){ 
        return;
    }

    Node* p = getNode(list, index);
    Node* left = p->prev;
    for (int i = 0; i < n; i++){
        Node* next = p->next;
        delete p;
        p = next;
    }
    if (left != nullptr){ 
        left->next = p;
    }
    else {
        list.head = p;
    }
    if (p != nullptr){ 
        p->prev = left;
    }
    else {
        list.tail = left;
    }
    list.size -= n;
}

int get(const List& list, int index){
    return getNode(list, index)->data;
}

void set(List& list, int index, int value){
    getNode(list, index)->data = value;
}

ostream& operator<<(ostream& out, const List& list) {
    Node* p = list.head;
    while (p != nullptr){
        out << p->data;
        if (p->next != nullptr){ 
            out << ' ';
        }
        p = p->next;
    }
    return out;
}

void clear(List& list){
    Node* p = list.head;
    while (p != nullptr){
        Node* next = p->next;
        delete p;
        p = next;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    List list;
    int Q;
    cin >> Q;

    for (int i = 0; i < Q; i++){
        char command[16];
        cin.width(16);
        cin >> command;
        int index, n, value;

        if (strcmp(command, "insert") == 0){
            cin >> index >> n;
            insert(list, index, n);
        } 
        else if (strcmp(command, "erase") == 0){
            cin >> index >> n;
            erase(list, index, n);
        } 
        else if (strcmp(command, "size") == 0){
            cout << list.size << '\n';
        } 
        else if (strcmp(command, "get") == 0){
            cin >> index;
            cout << get(list, index) << '\n';
        } 
        else if (strcmp(command, "set") == 0){
            cin >> index >> value;
            set(list, index, value);
        } 
        else if (strcmp(command, "print") == 0){
            cout << list << '\n';
        }
    }
    clear(list);
    return 0;
}