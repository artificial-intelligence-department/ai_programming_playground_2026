#include <iostream>
#include <cstring>
using namespace std;
class List {
    private:
    struct Node{
        int value;
        Node* prev;
        Node* next;
    };
    Node* head;
    Node* tail;
    int count;
     Node* nodeAt(int index) const{
        Node* cur=head;
        for (int i=0; i<index; i++){
            cur=cur->next;
        }
        return cur;
    }
    void insert(Node* pos,int value){
        Node* node=new Node;
        node->value=value;
        node->next=pos;
        node->prev=(pos!=nullptr)? pos->prev: tail;
        if (node->prev!=nullptr){
            node->prev->next=node;
        }
        else{
            head=node;
        }
        if (pos!=nullptr){
            pos->prev=node;
        }
        else{
            tail=node;
        }
        count++;
    }
    void unlink(Node* node){
    if (node->prev!=nullptr){
        node->prev->next=node->next;
    }
    else{
        head=node->next;
    }
    if (node->next!=nullptr){
        node->next->prev=node->prev;
    }
    else{
        tail=node->prev;
    }
    delete node;
    count--;
}
    public:
    List() : head(nullptr), tail(nullptr), count(0) {}

    ~List() {
        clear();
    }

    List(const List&) = delete;
    List& operator=(const List&) = delete;

    void insert(int index, const int* values, int n) {
        Node* pos = nodeAt(index);
        for (int i = 0; i < n; i++) {
            insert(pos, values[i]);
        }
    }
    void erase(int index, int n) {
        Node* cur = nodeAt(index);
        for (int i = 0; i < n; i++) {
            Node* next = cur->next;
            unlink(cur);
            cur = next;
        }
    }
    int size() const {
        return count;
    }
    int get(int index) const {
        return nodeAt(index)->value;
    }
    void set(int index, int value) {
        nodeAt(index)->value = value;
    }
    void clear(){
        while (head!=nullptr){
            Node* next=head->next;
            delete head;
            head=next;
        }
        tail=nullptr;
        count=0;
    }
    friend std::ostream& operator<<(std::ostream& os, const List& list){
        for (Node* cur=list.head; cur!=nullptr; cur=cur->next) {
            if (cur!=list.head) {
                os<< ' ';
            }
            os<<cur->value;
        }
        return os;
    }
};
int main(){
    int q;
    cin>>q;
    List list;
    char c[16];
    for (int i=0; i<q; i++){
        cin>>c;
        if (strcmp(c,"insert")==0){
            int index,n;
            cin>>index>>n;
            int* values=new int[n];
            for (int j=0; j<n; j++){
                cin>>values[j];
            }
            list.insert(index,values,n);
            delete[] values;

        }
        else if (strcmp(c,"erase")==0){
            int index,n;
            cin>>index>>n;
            list.erase(index,n);
        }
        else if(strcmp(c,"size")==0){
            cout<<list.size()<<endl;
        }
        else if (strcmp(c,"get")==0){
            int index;
            cin>>index;
            cout<<list.get(index)<<endl;
        }
        else if (strcmp(c,"set")==0){
            int index,value;
            cin>>index>>value;
            list.set(index,value);
        }
        else if (strcmp(c,"print")==0){
            cout<<list<<endl;
        }
    }
    return 0;
}
