//Колобок 0631
#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;
struct Node{
    char w[10000];
    Node* next;
};
int main()
{
    Node* head=nullptr;
    int count=0;
    char q[1005];
    while (cin>>q){
        for (int i=0; q[i]!='\0'; i++){
            q[i]=tolower(q[i]);
        }
        bool found=false;
        for (Node* p=head; p!=nullptr; p=p->next){
            if (strcmp(p->w, q)==0){
                found=true;
                break;
            }
        }
        if (!found){
            Node* nw=new Node;
            strcpy(nw->w,q);
            nw->next=head;
            head=nw;
            count++;
        }
    }
    cout<<count<<endl;
    while (head!=nullptr){
        Node* d=head;
        head=head->next;
        delete d;
    }
}