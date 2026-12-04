//№2662 Якийсь дивний порядок...
#include <iostream>
using namespace std;

struct Node {
    int value;
    Node* next;
};

int main() {
    int n;
    cin >> n;
    Node* nodes = new Node[n + 1];
    nodes[0].next = nullptr;  
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        nodes[i].value = i;
        nodes[i].next = nodes[x].next;  
        nodes[x].next = &nodes[i];      
    }
    Node* current = nodes[0].next;
    while (current != nullptr) {
        cout << current->value;
        current = current->next;
        if (current != nullptr) cout << ' ';
    }
    cout << endl;
    delete[] nodes;
    return 0;
}