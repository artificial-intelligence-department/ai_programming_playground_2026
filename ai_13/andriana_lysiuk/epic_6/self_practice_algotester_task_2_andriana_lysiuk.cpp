/*
Сусідні послідовні
*/

#include <iostream>
using namespace std;

struct Node {
    int val;
    Node *next;
};

struct Stack {
    Node *top;
    int size;
};

void init(Stack &st) {
    st.top = NULL;
    st.size = 0;
}

void push(Stack &st, int x) {
    Node *n = new Node;
    n->val = x;
    n->next = st.top;
    st.top = n;
    st.size++;
}

void pop(Stack &st) {
    if (!st.top) return;
    Node *n = st.top;
    st.top = n->next;
    st.size--;
    delete n;
}

void clear(Stack &st) {
    while (st.top) pop(st);
}

int main() {
    int n;
    if (!(cin >> n)) return 0;

    Stack st;
    init(st);

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;

        while (st.top && st.top->val < x) {
            int mid = st.top->val;
            while (st.top && st.top->val == mid) {
                pop(st);
            }
            int left = st.top ? st.top->val : -2;
            if (left != mid + 1 && x != mid + 1) {
                cout << "NI" << endl;
                clear(st);
                return 0;
            }
        }
        push(st, x);
    }

    while (st.size > 1) {
        int mid = st.top->val;
        while (st.top && st.top->val == mid) {
            pop(st);
        }
        if (!st.top || st.top->val != mid + 1) {
            cout << "NI" << endl;
            clear(st);
            return 0;
        }
    }

    cout << "TAK" << endl;
    clear(st);
    return 0;
}
