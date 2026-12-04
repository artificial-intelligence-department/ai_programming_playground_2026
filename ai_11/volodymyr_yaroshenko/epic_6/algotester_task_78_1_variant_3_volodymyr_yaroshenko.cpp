/*  
Algotester 78(struct)
Варіант 3 
Ярошенко Володимир 
11 група 
*/
#include <iostream>
#include <string>
using namespace std;
struct Node {
    int key;
    Node* left;
    Node* right;
    Node(int k) : key(k), left(nullptr), right(nullptr) {} // конструктор
};
Node* insert(int value, Node* root) {
if (root == nullptr) return new Node(value);
if(value < root->key) root->left = insert(value, root->left);
else if(value > root->key) root->right = insert(value, root->right);
return root;
}
bool contains(int value, Node* root) {
    while (root != nullptr) {
    if(value == root->key) return true;
     root = (value < root->key) ? root->left : root->right; 
    }
 return false;
}
int size(Node* root) {
    if(root == nullptr) return 0;
    return 1+ size(root->left) + size(root->right);
}

ostream& operator<<(ostream& os, Node* root) {
    if (root == nullptr) return os;
    os << root->left;
    if (root->left != nullptr) os << ' ';
    os << root->key;
    if (root->right != nullptr) os << ' ';
    os << root->right;
    return os;
}

int main() {
int q =0;
string operation;
Node* root = nullptr;
cin >> q;
for(int i =0; i< q; i++) {
    int value =0;
    cin >> operation;
    if(operation == "size") {cout << size(root) << endl;}
    else if(operation == "insert") {cin >> value;  root = insert(value, root);}
    else if(operation == "contains") {cin >> value; cout << (contains(value, root) ? "Yes" : "No") << "\n";}
    else if(operation == "print") cout << root << endl;
}
    return 0;
}