/*
lab 10
Варіант: 8
Автор: Петро Стецюк
Група: ШІ-12
*/
#include <iostream>
using namespace std;

struct Node{
    int key;
    Node *prev;
    Node *next;
    Node(int k){
        key=k;
        prev=nullptr;
        next=nullptr;
    }
};
void pushFront(Node *&head,Node *&tail,int x){
    Node *p=new Node(x);
    p->next=head;
    if(head!=nullptr) head->prev=p;
    head=p;
    if(tail==nullptr) tail=p;
}

void makeList(Node *&head,Node *&tail,int n){
    for(int i=n;i>0;i--)
        pushFront(head,tail,i);
}
Node* getNth(Node *head,int n){
    Node *f=head;
    int i=1;
    while(f!=nullptr&& i<n)
    {
        f=f->next;
        i++;
    }
    return f;
}
void deleteAfter(Node *&head,Node *&tail,int n){
    Node *a=getNth(head,n);
    if(a==nullptr || a->next==nullptr){
        cout<<"Немає що видаляти"<<endl;
        return;
    }
    Node *d=a->next;
    a->next=d->next;
    if(d->next!=nullptr) d->next->prev=a;
    else tail=a;
    delete d;
}
void addKFront(Node *&head,Node *&tail,int k){
    cout<<"Введіть елементи які додати у список: ";
    int term;
    for(int i=0;i<k;i++)
    {
        cin>>term;
        pushFront(head,tail,term);
    }
}

void printList(Node *head){
    if(head==nullptr){cout<<"Список пустий"<<endl;return;}
    for(Node *p=head;p!=nullptr;p=p->next) cout<<p->key<<" ";
    cout<<endl;
}

void deleteList(Node *&head,Node *&tail){
    Node *p=head;
    while(p!=nullptr){
        Node *nxt=p->next;  
        delete p;          
        p=nxt;               
    }
    head=nullptr;
    tail=nullptr;
}

int main(){
    Node *head=nullptr;
    Node *tail=nullptr;
    int count;
    cout<<"Скільки елементів у списку: ";
    cin>>count;
    makeList(head,tail,count);
    printList(head);

    int n;
    cout<<"Вкажіть номер елементу після якого видалити: ";
    cin>>n;
    deleteAfter(head,tail,n);
    printList(head);
    cout<<"Введіть скільки елементів додати на початку списку: ";
    int k;
    cin>>k;
    addKFront(head,tail,k);
    printList(head);
    deleteList(head,tail);
    printList(head);
    return 0;
}