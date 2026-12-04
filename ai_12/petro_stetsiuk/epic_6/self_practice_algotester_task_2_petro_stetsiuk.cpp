//Спільне у змінного
#include <iostream>
using namespace std;

struct Node{
    int value;    
    int NZD;       
    Node *next;    
};

int gcd(int a,int b)
{
    while(b!=0){
        int t=a%b;
        a=b;
        b=t;
    }
    return a;
}

int main()
{
    int n;
    cin>>n;
    Node *top=nullptr;           
    for(int i=0;i<n;i++){
        char c;
        cin>>c;
        if(c=='+'){
            int x;
            cin>>x;
            Node *p=new Node;
            p->value=x;
            if(top==nullptr) p->NZD=x;           
            else p->NZD=gcd(x,top->NZD);          
            p->next=top;
            top=p;
        }
        else if(c=='-'){
            Node *p=top;
            top=top->next;
            delete p;
        }
        else{
            cout<<top->NZD<<"\n";
        }
    }
    while(top!=nullptr){          
        Node *p=top;
        top=top->next;
        delete p;
    }
    return 0;
}