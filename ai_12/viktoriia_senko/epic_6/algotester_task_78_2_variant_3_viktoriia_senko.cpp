/*Algotester Task 78_2 Variant 3 
Автор:Сенько Вікторія
Група: ШІ-12 group3*/
#include <iostream>
#include <cstring>

using namespace std;
template <class T>
class Node{
public:
    Node<T> *left=nullptr;
    Node<T> *right=nullptr;
    T value;
};
template <class T>
class Tree{
    Node<T> *root=nullptr;
    int count=0;
    void destroy(Node<T> *n) {
        if (n == nullptr) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    void printNode(Node<T> *n, ostream &out, bool &first) const {
        if (n == nullptr) return;
        printNode(n->left, out, first);
        if (!first) out << " ";
        out << n->value;
        first = false;
        printNode(n->right, out, first);
    }
public:
    Tree() {}
    ~Tree() { destroy(root); }
    Tree(const Tree &) = delete;
    Tree &operator=(const Tree &) = delete;
    void insert(T a){
        if(root==nullptr){
            root = new Node<T>;
            root->value=a;
            count++;
            return;
        }
        Node<T> *current=root;
        while(true){
            if(a==current->value){
                return;
            }
            if(a<current->value){
                if(current->left==nullptr){
                    Node<T> *elem= new Node<T>;
                    elem->value=a;
                    current->left=elem;
                    count++;
                    return;
                }
                current=current->left;
            }
            else{
                if(current->right == nullptr){
                    Node<T> *elem = new Node<T>;
                    elem->value = a;
                    current->right = elem;
                    count++;
                    return;
                    }
            current = current->right;
            }
        }
    }
    bool contains(T a){
        Node<T> *current=root;
        while(current !=nullptr){
            if(a==current->value){
                return true;
            }
            if(a<current->value){
                current=current->left;
            }
            else current=current->right;
        }
        return false;
    }
    int size() const { 
        return count; 
    }

    void print(ostream &out) const {
        bool first = true;
        printNode(root, out, first);
    }
};
template <class T>
ostream& operator<<(ostream &out, const Tree<T> &t) {
    t.print(out);
    return out;

}
int main(){
    int Q;
    cin >> Q;
    Tree<int> t;
    for (int i=0; i<Q; i++) {
        char action[20];
        cin >> action;
        if (strcmp(action, "insert") == 0) {
            int v;
            cin >> v;
            t.insert(v);
        } else if (strcmp(action, "contains") == 0) {
            int v;
            cin >> v;
            if (t.contains(v)) {
                cout <<"Yes"<< endl;
            } else {
                cout <<"No"<< endl;
            }
        } else if(strcmp(action, "size") == 0) {
            cout << t.size() << endl;
        } else if(strcmp(action, "print") == 0) {
            cout << t << endl;
        }
    }
    return 0;
}