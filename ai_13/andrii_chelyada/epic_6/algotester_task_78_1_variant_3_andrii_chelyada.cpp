#include <iostream>
#include <cstring>

using namespace std;

struct NodeTree {
    int num;
    NodeTree *left, *right;
};
struct Tree{ NodeTree *root = nullptr; int size = 0;};

void insert(Tree &tree, int value){
    if(tree.root == nullptr){
        NodeTree *newNodeTree = new NodeTree{value, nullptr, nullptr};
       tree.root = newNodeTree;
       tree.size++;
       return;
    }

    NodeTree *p = tree.root;
    while(true){
        if(value == p->num){
            return;
        }
        if(value < p->num){
            if(p->left == nullptr){
                NodeTree *newNodeTree = new NodeTree{value, nullptr, nullptr};
                p->left = newNodeTree;
                tree.size++;
                return;
            }
            else{
                p = p->left;
            }
        }
        else{
            if (p->right == nullptr){
            NodeTree *newNodeTree = new NodeTree{value, nullptr, nullptr};
                p->right = newNodeTree;
                tree.size++;
                return;  
            }
            else{
                p = p->right;
            }
        }
    }
}

bool contains(Tree const &tree, int value){
    NodeTree *p = tree.root;
    while(p != nullptr){
        if(value == p->num){
            return true;
        }
        else if(value < p->num){
                p = p->left;
        }
        else{
            p = p->right;
        }
    }
    return false;
}

void printNode(ostream &os, NodeTree *node){
    if(node == nullptr){
        return;
    }
    printNode(os, node->left);
    os << node->num << " ";
    printNode(os, node->right);
}

ostream& operator<<(ostream &os, const Tree& tree){
    printNode(os, tree.root);
    return os;
}

// знищення дерева: спочатку нащадки, потім сам вузол
void destroyTree(NodeTree *node){
    if(node == nullptr){        // вузла немає, видаляти нічого
        return;
    }
    destroyTree(node->left);    // знищити все ліворуч
    destroyTree(node->right);   // знищити все праворуч
    delete node;                // видалити вузол останнім, бо після delete не прочитати left і right
}

int main(){
    Tree mainTree;
    int Q;
    cin >> Q;
    char word[10];
    for(int i = 0; i < Q; i++){
        cin >> word;
        if(strcmp(word,"insert") == 0){
            int num;
            cin >> num;
            insert(mainTree, num);
        }
        else if(strcmp(word,"contains") == 0){
            int num;
            cin >> num;
            if(contains(mainTree, num) == true){
                cout << "Yes" << endl;
            }
            else{
                cout << "No" << endl;
            }
        }
        else if(strcmp(word,"size") == 0){
            cout << mainTree.size << endl;
        }
        else if(strcmp(word, "print") == 0){
            cout << mainTree << endl;
        }
    }
    
    destroyTree(mainTree.root);   // звільнити пам'ять усіх вузлів
    mainTree.root = nullptr;      // дерево тепер порожнє
    mainTree.size = 0;

    return 0;
}