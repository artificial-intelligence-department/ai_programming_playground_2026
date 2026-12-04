/*
    Алготестер. "Всеукраїнська олімпіада"
    Гончаренко Семен
    ШІ-11
*/
#include <iostream>
using namespace std;

struct Stack {
    struct Node {
        int value;
        Node* below;
    };

    Node* head = nullptr;

    bool isEmpty() {
        return head == nullptr;
    }

    void push(int x) {
        Node* n = new Node;
        n->value = x;
        n->below = head;
        head = n;
    }

    int pop() {
        Node* old = head;
        int x = old->value;
        head = old->below;
        delete old;
        return x;
    }

    ~Stack() {
        while (!isEmpty()) {
            pop();
        }
    }
};

struct Pair {
    int open;
    int close;
};

struct PairList {
    Pair* items;
    int length;
    int space;

    PairList() {
        length = 0;
        space = 2;
        items = new Pair[space];
    }

    void add(int open, int close) {
        if (length == space) {
            space = space * 2;
            Pair* bigger = new Pair[space];
            for (int i = 0; i < length; i++) {
                bigger[i] = items[i];
            }
            delete[] items;
            items = bigger;
        }
        items[length].open = open;
        items[length].close = close;
        length++;
    }

    void print() {
        cout << length << '\n';
        for (int i = 0; i < length; i++) {
            cout << items[i].open << ' ' << items[i].close << '\n';
        }
    }

    ~PairList() {
        delete[] items;
    }
};

int main() {
    Stack opened;
    PairList result;

    char ch;
    int position = 0;
    while (cin.get(ch) && ch != '\n' && ch != '\r') {
        position++;
        if (ch == '(') {
            opened.push(position);
        } else if (ch == ')') {
            result.add(opened.pop(), position);
        }
    }

    result.print();
}