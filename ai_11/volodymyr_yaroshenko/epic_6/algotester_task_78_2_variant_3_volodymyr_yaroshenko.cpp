/*  
Algotester 78(class)
Варіант 3 
Ярошенко Володимир 
11 група 
*/
#include <iostream>
using namespace std;
template <typename T>
class Node {
    T key;
    Node* left;
    Node* right;
public: 
Node(const T& k) : key(k), left(nullptr), right(nullptr) {} // конструктор
const T& getKey() const { return key;}
void setKey(T new_key) {key = new_key;}

Node* getRight() const {return right;}
void setRight(Node* new_right) {right = new_right;}

Node* getLeft() const {return left;}
void setLeft(Node* new_left) {left = new_left;}
};

template <typename T>
Node<T>* insert(const T& value, Node<T>* root) {
if(root == nullptr) return new Node<T>(value);
else if(value > root->getKey()) {root->setRight(insert(value, root->getRight()));}
else if(value < root->getKey()) {root->setLeft(insert(value, root->getLeft()));}
return root;
}

template <typename T>
bool contains(const T& value, Node<T>* root) {
    while (root != nullptr) {
    if(value == root->getKey()) return true;
     root = (value < root->getKey()) ? root->getLeft() : root->getRight(); 
    }
 return false;
}

template <typename T>
T size(Node<T>* root) {
    if(root == nullptr) return 0;
    return 1 + size(root->getLeft()) + size(root->getRight());
}

template <typename T>
ostream& operator<<(ostream& os, Node<T>* root) {
    if (root == nullptr) return os;
    os << root->getLeft();
    if (root->getLeft() != nullptr) os << ' ';
    os << root->getKey();
    if (root->getRight() != nullptr) os << ' ';
    os << root->getRight();
    return os;
}

int main() {
int q =0;
using T = int;
int value = 0;
string operation;
Node<int>* root = nullptr;
cin >> q;
for(int i =0; i< q; i++) {
    T value =0;
    cin >> operation;
    if(operation == "size") {cout << size(root) << endl;}
    else if(operation == "insert") {cin >> value;  root = insert(value, root);}
    else if(operation == "contains") {cin >> value; cout << (contains(value, root) ? "Yes" : "No") << "\n";}
    else if(operation == "print") cout << root << endl;
}


}