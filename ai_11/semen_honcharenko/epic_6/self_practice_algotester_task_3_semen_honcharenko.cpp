/*
    Алготестер. "Супер карти"
    Гончаренко Семен
    ШІ-11
*/
#include <iostream>
using namespace std;

struct Deck {
    struct Node {
        int card;
        Node* after;
    };

    Node* top = nullptr;
    Node* bottom = nullptr;
    int amount = 0;

    void putBottom(int c) {
        Node* n = new Node;
        n->card = c;
        n->after = nullptr;
        if (amount == 0) {
            top = n;
        } else {
            bottom->after = n;
        }
        bottom = n;
        amount++;
    }

    int takeTop() {
        Node* old = top;
        int c = old->card;
        top = old->after;
        if (top == nullptr) {
            bottom = nullptr;
        }
        delete old;
        amount--;
        return c;
    }

    ~Deck() {
        while (amount > 0) {
            takeTop();
        }
    }
};

int main() {
    int n;
    cin >> n;

    Deck deck;
    for (int i = 1; i <= n; i++) {
        deck.putBottom(i);
    }

    while (deck.amount >= 2) {
        deck.takeTop();
        int moved = deck.takeTop();
        deck.putBottom(moved);
    }

    cout << deck.takeTop() << endl;
}