#include <iostream>
using namespace std;

struct Node{
    int data;
    Node* next;
    Node* prev;
};

struct List{
    Node* head = nullptr;
    Node* tail = nullptr;
    int length = 0;
};

Node* getNode(List& list, int index){
    Node* current;

    if(index < list.length / 2){
        current = list.head;

        for(int i = 0; i < index; i++){
            current = current->next;
        }
    }
    else{
        current = list.tail;
        for(int i = list.length - 1; i > index; i--){
            current = current->prev;
        }
    }
    return current;
}

void insertChain(List &list, int index, Node* first, Node* last, int n){
    if(n == 0){
        return;
    }
    if(index == list.length){
        first->prev = list.tail;

        if(list.tail != nullptr){
            list.tail->next = first;
        }
        else{
            list.head = first;
        }
        list.tail = last;
        last->next = nullptr;
    }
    else{
        Node* current = getNode(list, index);
        Node* before = current->prev;

        first->prev = before;
        last->next = current;
        current->prev = last;

        if(before != nullptr){
            before->next = first;
        }
        else{
            list.head = first;
        }
    }
    list.length += n;
}
void erase(List& list, int index,int n){
    if(n == 0){
        return;
    }
    Node* current = getNode(list, index);
    Node* before = current->prev;

    for(int i = 0; i < n; i++){
        Node* t = current;
        current = current->next;
        delete t;
    }
    if(before != nullptr){
        before->next = current;
    }
    else{
        list.head = current;
    }
    if(current != nullptr){
        current->prev = before;
    }
    else{
        list.tail = before;
    }
    list.length -= n;
}
int get(List &list, int index){
    Node* current = getNode(list, index);
    return current->data;
}
void set(List &list, int index, int value){
    Node* current = getNode(list, index);
    current->data = value;
}

ostream& operator<<(ostream& os, const List& list){
    Node* current = list.head;

    while(current != nullptr){
        os << current->data;

        if(current->next != nullptr){
            os << " ";
        }
        current = current->next;
    }
    return os;
}

void destroylist(List& list){
    Node* current = list.head;

    while(current != nullptr){
        Node* t = current;
        current = current->next;
        delete t;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.length = 0;
}

int main(){
    List list;
    int Q;
    cin >> Q;

    for(int i = 0; i < Q; i++){
        char command[10];
        cin >> command;

        if(command[0] == 'i'){
            int index, N;
            cin >> index;
            cin >> N;

            Node* first = nullptr;
            Node* last = nullptr;
            for(int j = 0; j < N; j++){
                int value;
                cin >> value;

                Node* newNode = new Node;
                newNode->data = value;
                newNode->next = nullptr;
                newNode->prev = last;

                if(last != nullptr){
                    last->next = newNode;
                }
                else{
                    first = newNode;
                }
                last = newNode;
            }
            insertChain(list, index, first, last, N);
        }
        else if(command[0] == 'e'){
            int index, n;
            cin >> index >> n;
            erase(list, index,n);
        }
        else if(command[0] == 's' && command[1] == 'i'){
            cout << list.length << endl;
        }
        else if(command[0] == 'g'){
            int index;
            cin >> index;
            cout << get(list, index) << endl;
        }
        else if(command[0] == 's' && command[1] == 'e'){
            int index, value;
            cin >> index >> value;
            set(list, index, value);
        }
        else if(command[0] == 'p'){
            cout << list << endl;
        }
    }
    destroylist(list);
    
    return 0;
}