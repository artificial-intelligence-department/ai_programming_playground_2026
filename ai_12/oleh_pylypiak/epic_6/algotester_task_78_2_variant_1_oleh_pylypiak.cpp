/*  AlgotesterLab 7&8v1(2)
    group: ShI-12,team 3
    Pylypiak Oleh*/
#include <iostream>
#include <string>

using namespace std;

template <typename T>
class List{
public:
    struct Node{
        T data;
        Node *prev;
        Node *next;
    };
    Node *head=nullptr;
    Node *tail=nullptr;
    int listSize=0;
    Node *getNode(int index){
        Node *curr=head;
        for(int i=0;i<index;i++){
            curr=curr->next;
        }
        return curr;
    }

    void insert(int index,T arr[],int n){
        if(n<=0) return;
        Node *subHead=new Node;
        subHead->data=arr[0];
        subHead->prev=nullptr;
        subHead->next=nullptr;
        Node *subTail=subHead;

        for(int i=1;i<n;i++){
            Node *newNode=new Node;
            newNode->data=arr[i];
            newNode->prev=subTail;
            newNode->next=nullptr;
            subTail->next=newNode;
            subTail=newNode;
        }
        if(listSize==0){
            head=subHead;
            tail=subTail;
        } else if(index==0){
            subTail->next=head;
            head->prev=subTail;
            head=subHead;
        } else if(index==listSize){
            tail->next=subHead;
            subHead->prev=tail;
            tail=subTail;
        } else{
            Node *curr=getNode(index);
            Node *before=curr->prev;
            before->next=subHead;
            subHead->prev=before;
            subTail->next=curr;
            curr->prev=subTail;
        }
        listSize+=n;
    }

    void erase(int index,int n){
        if(n<=0 || listSize==0) return;
        Node *first=getNode(index);
        Node *last=first;
        for(int i=1;i<n;i++){
            last=last->next;
        }
        Node *before=first->prev;
        Node *after=last->next;
        if(before!=nullptr){
            before->next=after;
        } else{
            head=after;
        }
        if(after!=nullptr){
            after->prev=before;
        } else{
            tail=before;
        }
        Node *curr=first;
        for(int i=0;i<n;i++){
            Node *nextNode=curr->next;
            delete curr;
            curr=nextNode;
        }

        listSize-=n;
    }

    int size(){
        return listSize;
    }

    T get(int index){
        return getNode(index)->data;
    }

    void set(int index,T val){
        getNode(index)->data=val;
    }

    void clear(){
        Node *curr=head;
        while(curr!=nullptr){
            Node *nextNode=curr->next;
            delete curr;
            curr=nextNode;
        }
        head=nullptr;
        tail=nullptr;
        listSize=0;
    }

    friend ostream &operator<<(ostream &os,const List<T> &list){
        Node *curr=list.head;
        while(curr!=nullptr){
            os<<curr->data;
            if(curr->next!=nullptr){
                os<<" ";
            }
            curr=curr->next;
        }
        return os;
    }
};

int main(){
    int Q;
    cin>>Q;

    List<int> list;
    string cmd;

    for(int i=0;i<Q;i++){
        cin>>cmd;
        if(cmd=="insert"){
            int index,n;
            cin>>index>>n;
            int *arr=new int[n];
            for(int j=0;j<n;j++){
                cin>>arr[j];
            }
            list.insert(index,arr,n);
            delete[] arr;
        } else if(cmd=="erase"){
            int index,n;
            cin>>index>>n;
            list.erase(index,n);
        } else if(cmd=="size"){
            cout<<list.size()<<"\n";
        } else if(cmd=="get"){
            int index;
            cin>>index;
            cout<<list.get(index)<<"\n";
        } else if(cmd=="set"){
            int index,val;
            cin>>index>>val;
            list.set(index,val);
        } else if(cmd=="print"){
            cout<<list<<"\n";
        }
    }
    list.clear();
    return 0;
}