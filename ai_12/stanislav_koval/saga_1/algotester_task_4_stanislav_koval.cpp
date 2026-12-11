#include <iostream>
using namespace std;

// Власна структура даних: вузол стека з НСД усіх чисел від дна до цього вузла.
struct Node {
    int gcdValue;
    Node* next;  // Вказівник на вузол під поточним.
};

int findGcd(int a, int b) {
    while (b != 0) {
        int remainder = a % b;
        a = b;
        b = remainder;
    }

    return a;
}

void pop(Node*& top) {
    Node* oldTop = top;
    top = top->next;
    delete oldTop;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    Node* top = nullptr;  // Вказівник на вершину стека.

    // Цикл do while обробляє всі команди, бо за умовою є хоча б одна.
    do {
        char command;
        cin >> command;

        if (command == '+') {
            int x;
            cin >> x;

            int gcdValue = x;
            if (top != nullptr) {
                gcdValue = findGcd(x, top->gcdValue);
            }

            top = new Node{gcdValue, top};
        } else if (command == '-') {
            pop(top);
        } else {
            cout << top->gcdValue << '\n';
        }

        n--;
    } while (n > 0);

    while (top != nullptr) {
        pop(top);
    }

    return 0;
}