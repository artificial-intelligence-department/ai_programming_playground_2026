// Algotester Lab 78v3 (шаблон класу), Челяда Андрій, ШІ-13
// Двійкове дерево пошуку: insert, contains, size, print
#include <iostream>
#include <cstring>

using namespace std;

template <typename T>
class Tree {
private:
    // вузол дерева
    class Node {
    public:
        T value;
        Node *left, *right;
    };

    Node *root;     // корінь дерева
    int count;      // кількість чисел у дереві

    // друк за зростанням: ліворуч, сам вузол, праворуч
    void printNode(ostream &os, Node *node) const {
        if(node == nullptr){
            return;
        }
        printNode(os, node->left);
        os << node->value << " ";
        printNode(os, node->right);
    }

    // знищення: спочатку нащадки, потім сам вузол
    void destroyNode(Node *node){
        if(node == nullptr){
            return;
        }
        destroyNode(node->left);
        destroyNode(node->right);
        delete node;
    }

public:
    // конструктор: нове дерево порожнє
    Tree(){
        root = nullptr;
        count = 0;
    }

    // деструктор: викликається сам і звільняє всі вузли
    ~Tree(){
        destroyNode(root);
    }

    void insert(T value){
        if(root == nullptr){
            root = new Node{value, nullptr, nullptr};
            count++;
            return;
        }

        Node *p = root;
        while(true){
            if(value == p->value){
                return;
            }
            if(value < p->value){
                if(p->left == nullptr){
                    p->left = new Node{value, nullptr, nullptr};
                    count++;
                    return;
                }
                else{
                    p = p->left;
                }
            }
            else{
                if(p->right == nullptr){
                    p->right = new Node{value, nullptr, nullptr};
                    count++;
                    return;
                }
                else{
                    p = p->right;
                }
            }
        }
    }

    bool contains(T value) const {
        Node *p = root;
        while(p != nullptr){
            if(value == p->value){
                return true;
            }
            else if(value < p->value){
                p = p->left;
            }
            else{
                p = p->right;
            }
        }
        return false;
    }

    int size() const {
        return count;
    }

    // друк усього дерева, починаючи з кореня
    void print(ostream &os) const {
        printNode(os, root);
    }
};

template <typename T>
ostream& operator<<(ostream &os, const Tree<T> &tree){
    tree.print(os);
    return os;
}

int main(){
    Tree<int> mainTree;
    int Q;
    cin >> Q;
    char word[10];
    for(int i = 0; i < Q; i++){
        cin >> word;
        if(strcmp(word,"insert") == 0){
            int num;
            cin >> num;
            mainTree.insert(num);
        }
        else if(strcmp(word,"contains") == 0){
            int num;
            cin >> num;
            if(mainTree.contains(num) == true){
                cout << "Yes" << endl;
            }
            else{
                cout << "No" << endl;
            }
        }
        else if(strcmp(word,"size") == 0){
            cout << mainTree.size() << endl;
        }
        else if(strcmp(word, "print") == 0){
            cout << mainTree << endl;
        }
    }

    return 0;
}
