/*  AlgotesterLab 7&8v1(1)
    group: ShI-12,team 3
    Pylypiak Oleh*/
#include <iostream>
#include <string>
using namespace std;

struct Node {
    int data;
    Node *prev;
    Node *next;
};

struct List {
    Node *head = nullptr;
    Node *tail = nullptr;
    int listSize = 0;
};

Node *getNode(List &list, int index) {
    Node *curr = list.head;
    for (int i = 0; i < index; i++) {
        curr = curr->next;
    }
    return curr;
}

void insert(List &list, int index, int arr[], int n) {
    if(n <= 0) return;
    Node *subHead = new Node;
    subHead->data = arr[0];
    subHead->prev = nullptr;
    subHead->next = nullptr;
    Node *subTail = subHead;

    for (int i = 1; i < n; i++) {
        Node *newNode = new Node;
        newNode->data = arr[i];
        newNode->prev = subTail;
        newNode->next = nullptr;
        subTail->next = newNode;
        subTail = newNode;
    }
    if(list.listSize == 0){
        list.head = subHead;
        list.tail = subTail;
    } 
    else if(index == 0){
        subTail->next = list.head;
        list.head->prev = subTail;
        list.head = subHead;
    } 
    else if(index == list.listSize){
        list.tail->next = subHead;
        subHead->prev = list.tail;
        list.tail = subTail;
    }
    else{
        Node *curr = getNode(list, index);
        Node *before = curr->prev;
        before->next = subHead;
        subHead->prev = before;
        subTail->next = curr;
        curr->prev = subTail;
    }
    list.listSize += n;
}

void erase(List &list, int index, int n) {
    if (n <= 0 || list.listSize == 0) return;
    Node *first = getNode(list, index);
    Node *last = first;
    for (int i = 1; i < n; i++) {
        last = last->next;
    }

    Node *before = first->prev;
    Node *after = last->next;
    if (before != nullptr) {
        before->next = after;
    } else {
        list.head = after;
    }
    if (after != nullptr) {
        after->prev = before;
    } else {
        list.tail = before;
    }
    Node *curr = first;
    for (int i = 0; i < n; i++) {
        Node *nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    list.listSize -= n;
}

int size(List &list) {
    return list.listSize;
}

int get(List &list, int index) {
    return getNode(list, index)->data;
}

void set(List &list, int index, int val) {
    getNode(list, index)->data = val;
}

void clear(List &list) {
    Node *curr = list.head;
    while (curr != nullptr) {
        Node *nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.listSize = 0;
}

ostream& operator<<(ostream& os, const List &list) {
    Node *curr = list.head;
    while (curr != nullptr) {
        os << curr->data;
        if (curr->next != nullptr) {
            os << " ";
        }
        curr = curr->next;
    }
    return os;
}

int main(){
    int Q;
    cin >> Q;
    List list;
    string cmd;
    for (int i = 0; i < Q; i++) {
        cin >> cmd;
        if(cmd == "insert"){
            int index, n;
            cin >> index >> n;
            int *arr = new int[n];
            for (int j = 0; j < n; j++) {
                cin >> arr[j];
            }
            insert(list, index, arr, n);
            delete[] arr;
        } 
        else if(cmd == "erase"){
            int index, n;
            cin >> index >> n;
            erase(list, index, n);
        } 
        else if(cmd == "size"){
            cout << size(list) << "\n";
        } 
        else if (cmd == "get") {
            int index;
            cin >> index;
            cout << get(list, index) << "\n";
        } 
        else if (cmd == "set") {
            int index, val;
            cin >> index >> val;
            set(list, index, val);
        } 
        else if (cmd == "print") {
            cout << list << "\n";
        }
    }
    clear(list);
    return 0;
}