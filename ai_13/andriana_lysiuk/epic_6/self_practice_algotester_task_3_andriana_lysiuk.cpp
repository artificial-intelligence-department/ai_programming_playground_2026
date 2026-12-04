/*
Яблука
*/

#include <iostream>

using namespace std;

struct CircularBasketList {
    struct Node {
        long long price;
        Node* next;

        Node(long long p) : price(p), next(nullptr) {}
    };

    Node* head = nullptr;
    Node* tail = nullptr;

    void pushBack(long long p) {
        Node* node = new Node(p);
        if (head == nullptr) {
            head = tail = node;
            node->next = head;
        } else {
            tail->next = node;
            tail = node;
            tail->next = head;
        }
    }

    ~CircularBasketList() {
        if (head == nullptr) return;
        tail->next = nullptr;
        Node* cur = head;
        while (cur != nullptr) {
            Node* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
    }
};

int main() {
    int n;
    if (!(cin >> n)) return 0;

    long long* a = new long long[n];
    long long* minPrice = new long long[n];

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    long long b;
    cin >> b;

    CircularBasketList ring;
    for (int i = 0; i < n; i++) {
        long long c;
        cin >> c;
        ring.pushBack(c);
        minPrice[i] = c;
    }

    long long bestTotal = -1;
    CircularBasketList::Node* shiftStart = ring.head;

    for (int s = 0; s < n; s++) {
        long long applesCost = 0;
        CircularBasketList::Node* cur = shiftStart;

        for (int i = 0; i < n; i++) {
            if (cur->price < minPrice[i]) {
                minPrice[i] = cur->price;
            }
            applesCost += a[i] * minPrice[i];
            cur = cur->next;
        }

        long long total = (long long)s * b + applesCost;
        if (bestTotal == -1 || total < bestTotal) {
            bestTotal = total;
        }

        shiftStart = shiftStart->next;
    }

    cout << bestTotal << "\n";

    delete[] a;
    delete[] minPrice;

    return 0;
}