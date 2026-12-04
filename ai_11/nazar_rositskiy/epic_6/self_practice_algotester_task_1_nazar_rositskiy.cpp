#include <iostream>

using namespace std;

struct Node{
    int val;
    Node* next;
};

int main(){
    int n;
    cin >> n;

    Node* head = new Node{1, nullptr};
    Node* tail = head;

    for (int i = 2; i <= n; ++i) {
        tail->next = new Node{i, nullptr};
        tail = tail->next;
    }

    while (head != tail) {

        Node* upper = head;
        head = head->next;
        delete upper;

        if (head != tail) {
            tail->next = head;
            tail = head;
            head = head->next;
            tail->next = nullptr;
        }
    }

    cout << head->val;
    delete head;
}