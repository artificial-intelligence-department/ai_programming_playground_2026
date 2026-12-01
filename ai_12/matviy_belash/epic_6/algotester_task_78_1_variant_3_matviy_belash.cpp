#include <iostream>
#include <string>

using namespace std;

struct BinarTree { int z; BinarTree* left; BinarTree* right; };

void insert(BinarTree* &root, int z, int &number_elements){

    BinarTree *p = new BinarTree;
    p->z = -1;
    p->left = nullptr;
    p->right = nullptr;
    if(root == nullptr){
        root = p;
        p->z = z;
        number_elements++;
        return;
    }
    BinarTree *t = root;
    while(p->z == -1){
        if(z == t->z){
            delete p;
            return;
        }
        if(z < t->z){
            if(t->left != nullptr){
                t = t->left;
            }else{
                t->left = p;
                p->z = z;
                number_elements++;
                return;
            }
        }else{
            if(t->right != nullptr){
                t = t->right;
            }else{
                t->right = p;
                p->z = z;
                number_elements++;
                return;
            }
        }
    }
}

void contains(BinarTree *root, int f){

    if(root == nullptr){
        cout << "No" << endl;
        return;
    }

    BinarTree *p = root;
    while(p->z != f){
        if(f < p->z){
            if(p->left != nullptr){
                p = p->left;
            }else{
                cout << "No" << endl;
                return;
            }
        }else if(f > p->z){
            if(p->right != nullptr){
                p = p->right;
            }else{
                cout << "No" << endl;
                return;
            }
        }
    }
    cout << "Yes" << endl;
}

void print(ostream& os, BinarTree* root) {
    if (root == nullptr) return; 
    print(os, root->left);  
    os << root->z << " ";       
    print(os, root->right);  
}

ostream& operator<<(ostream& os, BinarTree* root) {
    print(os, root);
    return os;
}

void clear(BinarTree* root) {
    if(root == nullptr) return;
    clear(root->left);
    clear(root->right);
    delete root;
}

int main(){

    int Q = 0;
    int number_elements = 0;
    cin >> Q;
    BinarTree *root = nullptr;


    for(int i = 0; i < Q; i++){

        string type;
        cin >> type;

        if(type == "size"){
            cout << number_elements << endl;
        }else if(type == "insert"){
            int v = 0;
            cin >> v;
            insert(root, v, number_elements);
        }else if(type == "contains"){
            int f = 0;
            cin >> f;
            contains(root, f);
        }else if(type == "print"){
            cout << root;
        }

    }


    clear(root);
    root = nullptr;

    return 0;
}