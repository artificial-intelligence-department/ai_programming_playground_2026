#include <iostream>

using namespace std;

struct Node {
    int value;
    int gcd;
    Node* next = nullptr;
};

int getGcd(int larger, int lower) {
    while (lower != 0) {
        int t = larger % lower;
        larger = lower;
        lower = t;
    }
    return larger;
}

struct List {
    Node* head = nullptr;
    int gcd = 0;

    void pushFront(int valueSet) {
        Node* node = new Node;
        node->value = valueSet;
        node->gcd = getGcd(valueSet, gcd);
        gcd = node->gcd;
        node->next = head;
        head = node;
    } 

    void popFront() {
        if (head == nullptr) return;
        Node* headNext = head->next;
        delete head;
        head = headNext;
        if (head == nullptr) gcd = 0;
        else gcd = head->gcd;
    }

    ~List() {
        while (head != nullptr) {
            Node* headNext = head->next;
            delete head;
            head = headNext;
        }
    }
};

int main() {
    List list;
    int n; cin >> n;
    for (int i = 0; i < n; ++i) {
        char v; cin >> v;
        if (v == '+') {
            int num; cin >> num;
            list.pushFront(num);
        } else if (v == '-') {
            list.popFront();
        } else if (v == '?') {
            cout << list.gcd << '\n';
        }
    }
}