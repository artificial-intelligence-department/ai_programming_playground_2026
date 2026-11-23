#include <iostream>
using namespace std;

struct Node {
    int key;
    Node *next;
};

struct Queue {
    Node *head = nullptr;
    Node *tail = nullptr;
};

// Додати карту в низ колоди (в хвіст) за O(1)
void enqueue(Queue &q, int x) {
    Node *n = new Node{x, nullptr};
    if (q.tail) q.tail->next = n;
    else        q.head = n;
    q.tail = n;
}

// Забрати верхню карту (з голови) за O(1)
int dequeue(Queue &q) {
    Node *t = q.head;
    int x = t->key;
    q.head = t->next;
    if (!q.head) q.tail = nullptr; // якщо колода спорожніла, обнуляємо хвіст
    delete t;
    return x;
}

int main() {
    int n;
    cin >> n;

    Queue q;
    for (int i = 1; i <= n; i++) {
        enqueue(q, i); // заповнюємо колоду від 1 до n
    }

    // Поки в колоді є хоча б дві карти (тобто у першої карти є наступна)
    while (q.head != nullptr && q.head->next != nullptr) {
        dequeue(q);                 // 1. Викидаємо верхню карту
        int nextCard = dequeue(q);  // 2. Беремо наступну карту...
        enqueue(q, nextCard);       // ...і ставимо її вниз колоди
    }

    // Виводимо номер останньої карти, що залишилась, і звільняємо її пам'ять
    cout << dequeue(q) << endl;

    return 0;
}