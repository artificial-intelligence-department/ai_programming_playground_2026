/*
Saga 1. Програмний Код №6
Algotester, задача "Спільне у змінного"
Автор: Кучер Дмитро
Група: ШІ-11
*/

#include <iostream>
using namespace std;

struct Node { // вимога №16. використовуємо для створення стеку
    int key;
    int currentGCD;
    Node* next;
};

int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b); // вимога №12. використовуємо для знаходження НСД
}

int main() {
    
    int n;
    cin >> n;

    Node* head = nullptr;

    for (int i = 0; i < n; i++) {
        char operation;
        cin >> operation;

        if (operation == '+') {
            int number;
            cin >> number;

            Node* node = new Node;
            node->key = number;
            node->next = head;

            if (head == nullptr) node->currentGCD = number;
            else node->currentGCD = gcd(number, head->currentGCD);

            head = node;
        }

        else if (operation == '-') {
            if (head != nullptr) {
                Node* temp = head;
                head = head->next;
                delete temp;
            }
        }

        else if (operation == '?') {
            if (head != nullptr) {
                cout << head->currentGCD << '\n';
            }
        }
    }

    while (head != nullptr) {
        Node* t = head;
        head = head->next;
        delete t;
    }

    return 0;
}