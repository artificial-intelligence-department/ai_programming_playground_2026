/*
Algotester lab 78_2 (з шаблону)
Варіант: 3
Автор: Петро Стецюк
Група: ШІ-12
*/
#include <iostream>
#include <cstring>
using namespace std;

template <typename T>
class BST;

template <typename T>
class Node{
private:
    T value;
    Node *left;
    Node *right;
public:
    Node(T v){
        value=v;
        left=nullptr;
        right=nullptr;
    }
    friend class BST<T>;
};

template <typename T>
class BST{
private:
    Node<T> *root;
    int count;

    void printNode(ostream &os,Node<T> *n,bool &first) const{
        if(n==nullptr) return;
        printNode(os,n->left,first);
        if(!first) os<<" ";
        os<<n->value;
        first=false;
        printNode(os,n->right,first);
    }

    void clear(Node<T> *n){
        if(n==nullptr) return;
        clear(n->left);
        clear(n->right);
        delete n;
    }

public:
    BST(){
        root=nullptr;
        count=0;
    }

    ~BST(){
        clear(root);
    }

    void insert(T x){
        if(root==nullptr){
            root=new Node<T>(x);
            count++;
            return;
        }
        Node<T> *cur=root;
        while(true){
            if(x==cur->value) return;
            if(x<cur->value){
                if(cur->left==nullptr){cur->left=new Node<T>(x);count++;return;}
                cur=cur->left;
            }else{
                if(cur->right==nullptr){cur->right=new Node<T>(x);count++;return;}
                cur=cur->right;
            }
        }
    }

    bool contains(T x) const{
        Node<T> *p=root;
        while(p!=nullptr){
            if(x==p->value) return true;
            if(x<p->value) p=p->left;
            else p=p->right;
        }
        return false;
    }

    int size() const{
        return count;
    }

    friend ostream& operator<<(ostream &os,const BST &t){
        bool first=true;
        t.printNode(os,t.root,first);
        return os;
    }
};

int main(){
    int q;
    cin>>q;
    BST<int> tree;
    char cmd[20];
    for(int i=0;i<q;i++){
        cin>>cmd;
        if(strcmp(cmd,"insert")==0){int x;cin>>x;tree.insert(x);}
        else if(strcmp(cmd,"contains")==0){int x;cin>>x;cout<<(tree.contains(x)?"Yes":"No")<<endl;}
        else if(strcmp(cmd,"size")==0) cout<<tree.size()<<endl;
        else if(strcmp(cmd,"print")==0) cout<<tree<<endl;
    }
    return 0;
}