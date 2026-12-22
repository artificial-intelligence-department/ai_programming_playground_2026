#include <iostream>
#include <cstring>
using namespace std;
class List{
private:
    struct Node{
        int data;
        Node* prev;
        Node* next;
    };
    Node* head;
    Node* tail;
    int count;
    Node* findNode(int index){
        Node* current = head;
        for(int i=0; i<index; i++){
            current = current->next;
        }
        return current;
    }
    void insertOne(int index, int value){
        Node* node = new Node;
        node->data = value;
        node->prev = nullptr;
        node->next = nullptr;
        if(head == nullptr){
            head = node;
            tail = node;
        }
        else if(index == 0){
            node->next = head;
            head->prev = node;
            head = node;
        }
        else if(index == count){
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
        else{
            Node* current = findNode(index);
            node->next = current;
            node->prev = current->prev;
            current->prev->next = node;
            current->prev = node;
        }
        count++;
    }
    void eraseOne(int index){
        Node* current = findNode(index);
        if(current->prev != nullptr){
            current->prev->next = current->next;
        }
        else{
            head = current->next;
        }
        if(current->next != nullptr){
            current->next->prev = current->prev;
        }
        else{
            tail = current->prev;
        }
        delete current;
        count--;
    }
public:
    List(){
        head = nullptr;
        tail = nullptr;
        count = 0;
    }
    void insert(int index, int n, const int* values){
        for(int i=0; i<n; i++){
            insertOne(index+i, values[i]);
        }
    }
    void erase(int index, int n){
        for(int i=0; i<n; i++){
            eraseOne(index);
        }
    }
    int size(){
        return count;
    }
    int get(int index){
        Node* current = findNode(index);
        return current->data;
    }
    void set(int index, int value){
        Node* current = findNode(index);
        current->data = value;
    }
    ~List(){
        while(head != nullptr){
            eraseOne(0);
        }
    }
    friend ostream& operator<<(ostream& out, const List& list){
        Node* current = list.head;
        while(current != nullptr){
            out<<current->data;
            if(current->next != nullptr){
                out<<" ";
            }
            current = current->next;
        }
        return out;
    }
};
int main(){
    List list;
    int q;
    cin>>q;
    for(int i=0; i<q; i++){
        char command[10];
        cin>>command;
        if(strcmp(command,"insert")==0){
            int index,n;
            cin>>index>>n;
            int* values = new int[n];
            for(int j=0; j<n; j++){
                cin>>values[j];
            }
            list.insert(index,n,values);
            delete[] values;
        }
        else if(strcmp(command,"erase")==0){
            int index,n;
            cin>>index>>n;
            list.erase(index,n);
        }
        else if(strcmp(command,"size")==0){
            cout<<list.size()<<endl;
        }
        else if(strcmp(command,"get")==0){
            int index;
            cin>>index;
            cout<<list.get(index)<<endl;
        }
        else if(strcmp(command,"set")==0){
            int index,value;
            cin>>index>>value;
            list.set(index,value);
        }
        else if(strcmp(command,"print")==0){
            cout<<list<<endl;
        }
    }
    return 0;
}