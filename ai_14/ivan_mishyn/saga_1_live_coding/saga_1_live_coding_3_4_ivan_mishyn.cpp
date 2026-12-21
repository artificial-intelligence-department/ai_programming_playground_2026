#include <iostream>
using namespace std;

struct Order{
    string name;
    int qty;
};


struct Node{
    Order order;
    Node* next=nullptr;
};

struct que{
    Node* head;
    Node* tail;
    void add(Node* novi){
        if(head==nullptr){
            head=novi;
        }
        Node* tmp=tail;
        tail=novi;
        tmp->next=novi;
    }
    void done(){
        Node* tmp=head->next;
        delete head;
        head= tmp;
    }
    void count(int &count, int &countQTY){
        Node* cur=tail;
        
        if(cur==nullptr){
            return;
        }
        else if(cur == tail){
            count++;
            countQTY+=cur->order.qty;
        }
        while((cur!=nullptr)){
            countQTY+=cur->order.qty;
            cur=cur->next;
            count++;//недописав
        }
        
    }
    void dend(){
        if(head==nullptr){
            return;
        }
        else{
            while(head!=nullptr){
                Node* tmp=head->next;
                delete head;
                head=tmp;//недописав
            }
        }
    }
};


int main(){
    int n;
    while(!(cin>>n) || n<0 || n>1000){
        cin.clear();
        cin.ignore(10000, '\n');
        cout<<"Некоректний ввід\n";
    }
    que kr;
    for(int i=0;i<n;i++){
        string c;
        cin>>c;
        if(c=="ADD"){
            Node* n=  new Node;
            
            while(!(cin>>n->order.name) || (n->order.name).length()<1 || (n->order.name).length()>20){
                cin.clear();
                cin.ignore(10000, '\n');
                cout<<"Некоректний ввід\n";
            }
            while(!(cin>>n->order.qty) || (n->order.qty)<1 || (n->order.qty)>1000){
                cin.clear();
                cin.ignore(10000, '\n');
                cout<<"Некоректний ввід\n";
            }
            kr.add(n);
        }
        else if(c=="COUNT"){
            int count=0;
            int countQTY=0;
            kr.count(count, countQTY);
            cout<<count<<" "<<countQTY<<"\n";
        }
        else if(c=="DONE"){
            kr.done();
        }
        else if(c=="PRINT"){
            
        }

    }
    kr.dend();
    return 0;
}