/*  Lab 10v12
    group: ShI-12,team 3
    Pylypiak Oleh*/
#include <iostream>
#include <cstring>
using namespace std;

struct Node{
    char *key;
    Node *next;
    Node *prev;
};

void printList(Node *head){
    if(head==NULL){
        cout<<"Список порожній!\n";
        return;
    }
    Node *p=head;
    while(p!=NULL){
        cout<<p->key;
        if(p->next!=NULL){
            cout<<" <-> ";
        }
        p=p->next;
    }
    cout<<"\n";
}

Node *pushBack(Node *head,const char *word){
    Node *p=new Node;
    p->key=new char[strlen(word)+1];
    strcpy(p->key,word);
    p->next=NULL;
    p->prev=NULL;

    if(head==NULL){
        return p;
    }

    Node *temp=head;
    while(temp->next!=NULL){
        temp=temp->next;
    }
    temp->next=p;
    p->prev=temp;
    return head;
}

void removeDuplicates(Node *head){
    Node *a=head;
    while(a!=NULL){
        Node *b=a->next;
        while(b!=NULL){
            Node *next_b=b->next;
            if(strcmp(a->key,b->key)==0){
                if(b->prev!=NULL){
                    b->prev->next=b->next;
                }
                if(b->next!=NULL){
                    b->next->prev=b->prev;
                }
                delete[] b->key;
                delete b;
            }
            b=next_b;
        }
        a=a->next;
    }
}

void insertAfterKey(Node *head,const char *target,const char *word){
    Node *p=head;
    while(p!=NULL){
        if(strcmp(p->key,target)==0){
            Node *n=new Node;
            n->key=new char[strlen(word)+1];
            strcpy(n->key,word);
            n->prev=p;
            n->next=p->next;
            if(p->next!=NULL){
                p->next->prev=n;
            }
            p->next=n;
            return;
        }
        p=p->next;
    }
    cout<<"Слово не знайдено!\n";
}

Node *deleteList(Node *head){
    Node *p=head;
    while(p!=NULL){
        Node *next_p=p->next;
        delete[] p->key;
        delete p;
        p=next_p;
    }
    return NULL;
}

int main(){
    Node *head=NULL;
    int n;
    char word[100];
    char target[100];
    cout<<"Введіть кількість слів: ";
    cin>>n;
    for(int i=0;i<n;i++){
        cout<<"Введіть слово "<<i+1<<": ";
        cin>>word;
        head=pushBack(head,word);
    }
    cout<<"\nПочатковий список:\n";
    printList(head);
    removeDuplicates(head);
    cout<<"\nПісля видалення однакових:\n";
    printList(head);
    cout<<"\nПісля якого слова додати новий елемент? ";
    cin>>target;
    cout<<"Введіть нове слово: ";
    cin>>word;
    insertAfterKey(head,target,word);
    cout<<"\nПісля додавання:\n";
    printList(head);
    head=deleteList(head);
    cout<<"\nПісля знищення:\n";
    printList(head);
    return 0;
}