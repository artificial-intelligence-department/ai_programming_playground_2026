/*Self Practice Work. Задача: Якийсь дивний порядок... (Algotester 2662)
Автор: Матішак Михайло
Група: ШІ-11*/
#include <iostream>
using namespace std;

struct Node {
    int value;
    Node *next;
};

Node *where[200001];

int main() {
    int n;
    cin >> n;

    Node *head = nullptr;

    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;

        Node *p = new Node;
        p->value = i;

        if (x == 0) {
            p->next = head;
            head = p;
        } else {
            Node *q = where[x];
            p->next = q->next;
            q->next = p;
        }

        where[i] = p;
    }

    Node *p = head;
    while (p != nullptr) {
        cout << p->value;
        if (p->next != nullptr) {
            cout << " ";
        }
        p = p->next;
    }
    cout << "\n";

    p = head;
    while (p != nullptr) {
        Node *next = p->next;
        delete p;
        p = next;
    }

    return 0;
}
