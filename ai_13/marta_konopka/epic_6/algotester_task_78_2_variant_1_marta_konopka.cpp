#include <iostream>
using namespace std;

template <class T>
class Node{
    public: 
    T data;
    Node<T>* next;
    Node<T>* prev;
};
template <class T>
class List{
    public:
    Node<T>* head = nullptr;
    Node<T>* tail = nullptr;
    int length = 0;
};
template <class T>
Node<T>* getNode(List<T>& list, int index){
    Node<T>* current;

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
template <class T>
void insertChain(List<T>& list, int index, Node<T>* first, Node<T>* last, int n){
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
        Node<T>* current = getNode(list, index);
        Node<T>* before = current->prev;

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
template <class T>
void erase(List<T>& list, int index,int n){
    if(n == 0){
        return;
    }
    Node<T>* current = getNode(list, index);
    Node<T>* before = current->prev;

    for(int i = 0; i < n; i++){
        Node<T>* t = current;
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
template <class T>
T get(List<T> &list, int index){
    Node<T>* current = getNode(list, index);
    return current->data;
}
template <class T>
void set(List<T> &list, int index, T value){
    Node<T>* current = getNode(list, index);
    current->data = value;
}
template <class T>
ostream& operator<<(ostream& os, const List<T>& list){
    Node<T>* current = list.head;

    while(current != nullptr){
        os << current->data;

        if(current->next != nullptr){
            os << " ";
        }
        current = current->next;
    }
    return os;
}
template <class T>
void destroylist(List<T>& list){
    Node<T>* current = list.head;

    while(current != nullptr){
        Node<T>* t = current;
        current = current->next;
        delete t;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.length = 0;
}

int main(){
    List<int> list;
    int Q;
    cin >> Q;

    for(int i = 0; i < Q; i++){
        char command[10];
        cin >> command;

        if(command[0] == 'i'){
            int index, N;
            cin >> index;
            cin >> N;

            Node<int>* first = nullptr;
            Node<int>* last = nullptr;
            for(int j = 0; j < N; j++){
                int value;
                cin >> value;

                Node<int>* newNode = new Node<int>;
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