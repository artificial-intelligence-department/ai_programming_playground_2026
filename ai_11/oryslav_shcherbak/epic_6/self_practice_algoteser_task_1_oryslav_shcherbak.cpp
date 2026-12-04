#include <iostream>
#include <string>
using namespace std;

struct Node {
    int value;
    Node* next;
};

struct Stack {
    Node* top = nullptr;
    void push(int value) {
        Node* p = new Node;
        p->value = value;
        p->next = top;
        top = p;
    }
    int pop() {
        Node* p = top;
        int value = p->value;
        top = top->next;
        delete p;
        return value;
    }
    ~Stack() {
        while (top != nullptr) {
            pop();
        }
    }
};

int main() {
    string s;
    cin >> s;
    Stack stack;
    int count = 0;
    for (int i = 0; i < s.size(); i++) {
        if (s[i] == '(') {
            count++;
        }
    }
    cout << count << '\n';
    for (int i = 0; i < s.size(); i++) {
        if (s[i] == '(') {
            stack.push(i + 1);
        } else if (s[i] == ')') {
            cout << stack.pop() << ' ' << i + 1 << '\n';
        }
    }
    return 0;
}