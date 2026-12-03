//Якийсь дивний порядок...
#include <iostream>
using namespace std;

struct Node{
    int value;
    Node *next;
};

Node *nodes[200001];     

int main()
{
    int n;
    cin>>n;
    Node *head=nullptr;
    for(int i=1;i<=n;i++){
        int x;
        cin>>x;
        Node *p=new Node;
        p->value=i;
        nodes[i]=p;
        if(x==0){                  
            p->next=head;
            head=p;
        }
        else{                      
            p->next=nodes[x]->next;
            nodes[x]->next=p;
        }
    }
    Node *p=head;
    while(p!=nullptr){
        cout<<p->value<<" ";
        p=p->next;
    }
    cout<<endl;
    p=head;
    while(p!=nullptr){             
        Node *nxt=p->next;
        delete p;
        p=nxt;
    }
    return 0;
}