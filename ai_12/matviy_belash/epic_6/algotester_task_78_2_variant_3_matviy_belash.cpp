#include <iostream>
#include <string>

using namespace std;

template <typename T>
class BinaryTree{

    private:
    class Node{
    public:
    T z;
    Node* left;
    Node* right;
    };

    Node* root = nullptr;
    int number_elements = 0;

    void print_tree(ostream& os, Node* node)const{
        if(node == nullptr){
            return;
        }
        print_tree(os, node->left);
        os << node->z << " ";
        print_tree(os, node->right);
    }

   
    void clear(Node* node){
        if(node == nullptr){
            return;
        }
        clear(node->left);
        clear(node->right);
        delete node;
    }

    public:
    
    ~BinaryTree(){
        clear(root);
    }

    int size() const {
        return number_elements;
    }

    void insert(T z) {
        Node* p = new Node;
        p->z = z;
        p->left = nullptr;
        p->right = nullptr;

        if (root == nullptr) {
            root = p;
            number_elements++;
            return;
        }

        Node* t = root;
        while(true){
            if(z == t->z) {
                delete p; 
                return;
            }
            if(z < t->z){
                if(t->left != nullptr){
                    t = t->left;
                }else{
                    t->left = p;
                    number_elements++;
                    return;
                }
            }else{
                if(t->right != nullptr){
                    t = t->right;
                }else{
                    t->right = p;
                    number_elements++;
                    return;
                }
            }
        }
    }

    void contains(T f) const {
        if (root == nullptr) {
            cout << "No" << endl;
            return;
        }

        Node* p = root;
        while (p != nullptr) {
            if (f == p->z) {
                cout << "Yes" << endl;
                return;
            } else if (f < p->z) {
                p = p->left;
            } else {
                p = p->right;
            }
        }
        cout << "No" << endl;
    }

    friend ostream& operator<<(ostream& os, const BinaryTree<T>& tree) {
        tree.print_tree(os, tree.root);
        return os;
    }
};

int main(){

    int Q = 0;

    cin >> Q;
    BinaryTree<int> tree;



    for(int i = 0; i < Q; i++){

        string type;
        cin >> type;

        if(type == "size"){
            cout << tree.size() << endl;
        }else if(type == "insert"){
            int v = 0;
            cin >> v;
            tree.insert(v);
        }else if(type == "contains"){
            int f = 0;
            cin >> f;
            tree.contains(f);
        }else if(type == "print"){
            cout << tree << endl;
        }

    }




    return 0;
}