/*
Algotester lab 78_1 (Без шаблону)
Варіант: 3
Автор: Петро Стецюк
Група: ШІ-12
*/
#include <iostream>
#include <cstring>
using namespace std;

struct Node{
    int value;
    Node *left;
    Node *right;
    Node(int v) {
        value = v;
        left = nullptr;
        right = nullptr;
    }
};

bool insert(Node *&root,int x){
    if(root==nullptr){root=new Node(x);return true;}
    Node *cur=root;
    while(true){
        if(x==cur->value) return false;
        if(x<cur->value){
            if(cur->left==nullptr){cur->left=new Node(x);return true;}
            cur=cur->left;
        }else{
            if(cur->right==nullptr){cur->right=new Node(x);return true;}
            cur=cur->right;
        }
    }
}

bool contains(Node *root,int x){
    for(Node *p=root;p!=nullptr;){
        if(x==p->value) return true;
        if(x<p->value) p=p->left;
        else p=p->right;
    }
    return false;
}

void printNode(ostream &os,Node *n,bool &first){
    if(n==nullptr) return;
    printNode(os,n->left,first);
    if(!first) os<<" ";
    os<<n->value;
    first=false;
    printNode(os,n->right,first);
}

ostream& operator<<(ostream &os,Node *root){
    bool first=true;
    printNode(os,root,first);
    return os;
}

int main(){
    int q;
    cin>>q;
    Node *root=nullptr;
    int count=0;
    char cmd[20];
    for(int i=0;i<q;i++){
        cin>>cmd;
        if(strcmp(cmd,"insert")==0){int x;cin>>x;if(insert(root,x)) count++;}
        else if(strcmp(cmd,"contains")==0){int x;cin>>x;cout<<(contains(root,x)?"Yes":"No")<<endl;}
        else if(strcmp(cmd,"size")==0) cout<<count<<endl;
        else if(strcmp(cmd,"print")==0) cout<<root<<endl;
    }
    return 0;
}