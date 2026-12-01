/*
Задача: Lab 78 Task 2 (Variant - 3)
Виконав: Сукач Андрій (ШІ-14)
*/
#include <iostream>
#include <string>

using namespace std;

template <typename T>
class Tree {
private:
    struct Node {
        T data;
        Node* left;
        Node* right;
        Node(T v) : data(v), left(nullptr), right(nullptr) {} //для nullptr
    };

    Node* root;
    int tree_size;

    void printRec(ostream& out, Node* node) const {
        if (node == nullptr) return;
        printRec(out, node->left);
        out << node->data << " ";
        printRec(out, node->right);
    }

public:
    //  root = nullptr  tree_size = 0)
    Tree() : root(nullptr), tree_size(0) {}

    void insert(T v) {
        if (root == nullptr){
    root = new Node(v);
    tree_size++;
    } else {
    Node* curr = root;
    while (true){if (v == curr->data) return;
        else { if (v < curr->data){
            if (curr->left == nullptr){
                 curr -> left = new Node(v);
                 tree_size++;
                return;
            } else curr = curr->left;
        } else if (v > curr->data){
             if (curr->right == nullptr){
                 curr -> right = new Node(v);
                 tree_size++;
                return;
                } else curr = curr->right;
            }
          }
        }
    }    
    }

    void contains(T v) const {
        bool hasVal = false;
    Node* curr = root;
    
    while (curr != nullptr){
        if (curr->data == v){
            hasVal = true;
            break;
        }
         if (curr -> data > v){
        curr = curr->left;
    } else  curr = curr->right;
}
 
    if (!hasVal) cout << "No" << endl;
    else if (hasVal) cout <<  "Yes" << endl;
    }

    int size() const {
        return tree_size;
    }

    // Перевантаження оператора << для виводу дерева через cout << tree
    friend ostream& operator<<(ostream& out, const Tree<T>& tree) {
        tree.printRec(out, tree.root);
        return out;
    }
};


int main(){
    Tree<int> tree;


int q;
cin >> q;
for (int i = 0; i < q; i++){
    string request;
    int choice;
    cin >> request;
    if (request == "insert") choice = 1;
    else if(request == "contains") choice = 2;
    else if(request == "size") choice = 3;
    else if(request == "print") choice = 4;
    else return 0;
    switch(choice){
case 1:
    int value;
    cin >> value;
    tree.insert(value);
    break;
case 2:
        int number;
        cin >> number;
       tree.contains(number);
        break;
case 3:
   cout << tree.size() << endl;
    break;
case 4:
       cout << tree << endl;
        break;
    }
}

return 0;
}