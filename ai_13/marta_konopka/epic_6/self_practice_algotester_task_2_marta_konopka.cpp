#include <iostream>
#include<cstdio>

using namespace std;

struct Node{
    int sum;
    Node* left;
    Node* right;

    Node(): sum(0), left(nullptr), right(nullptr){}
};

void add(Node*& node, int left, int right, int value){
    if(node == nullptr){
        node = new Node;
    }
    node->sum++;
    if(left == right){
        return;
    }
    int mid = (left + right) / 2;
    if(value <= mid){
        add(node->left, left, mid, value);
    }
    else{
        add(node->right, mid + 1, right, value);
    }
}
int query(Node* node, int left, int right, int x){
    if(node == nullptr || x < left){
        return 0;
    }
    if(right <= x){
        return node->sum;
    }
    int mid = (left + right) / 2;
    return query(node->left, left, mid, x) + query(node->right, mid + 1, right, x);
}
void destroyTree(Node* node){
    if(node == nullptr){
        return;
    }
    destroyTree(node->left);
    destroyTree(node->right);

    delete node;
}
int main(){
    Node* root = nullptr;

    int n;
    cin >> n;
    cin.ignore(1000, '\n');

    for(int i = 0; i < n; i++){
        char line[100];
        cin.getline(line, 100);

        int a, b;
        int count = sscanf(line, "%d %d", &a, &b);

        if(count == 1){
            add(root, 1, 1000000, a);
        }
        else if(count == 2){
            if(a >= b){
                cout << 0 << endl;
            }
            else{
                int answer = query(root, 1, 1000000, b - 1) - query(root, 1, 1000000, a);
                cout << answer << endl;
            }
        }
    }
    destroyTree(root);
    
    return 0;
}