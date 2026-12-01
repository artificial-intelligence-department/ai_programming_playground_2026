/*
Задача: Lab 78 Task 1 (Variant - 3)
Виконав: Сукач Андрій (ШІ-14)
*/
#include <iostream>

using namespace std;

struct Tree{
    int index;
    Tree* left;
    Tree* right; 
    Tree(int v) : index(v), left(nullptr), right(nullptr) {}
};

Tree* root = nullptr; 

int tree_size = 0;

void Insert(Tree*& root, int v){
    if (root == nullptr){
    root = new Tree(v);
    tree_size++;
    } else {
    Tree* curr = root;
    while (true){if (v == curr->index) return;
        else { if (v < curr->index){ //перевіряєм куда ставити число
            if (curr->left == nullptr){
                 curr -> left = new Tree(v);
                 tree_size++;
                return;
            } else curr = curr->left;
        } else if (v > curr->index){
             if (curr->right == nullptr){
                 curr -> right = new Tree(v);
                 tree_size++;
                return;
                } else curr = curr->right;
            }
        }
    }    
}    
}


void contains(Tree*& root, int v){
    bool hasVal = false;
    Tree* curr = root;
    
    while (curr != nullptr){
        if (curr->index == v){
            hasVal = true;
            break;
        }
         if (curr -> index > v){
        curr = curr->left;
    } else  curr = curr->right;
}
 
    if (!hasVal) cout << "No" << endl;
    else if (hasVal) cout <<  "Yes" << endl;
}

void printRec(Tree* tree) {
if (tree == nullptr) return;
printRec(tree->left);
cout << tree->index << " "; 
printRec(tree->right);
}

void print(Tree* root){
    printRec(root);
    cout << endl;
}

int main(){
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
    Insert(root, value);
    break;
case 2:
        int number;
        cin >> number;
        contains(root, number);
        break;
case 3:
    cout << tree_size << endl;
    break;
case 4:
        print(root);
        break;
    }
}

return 0;
}