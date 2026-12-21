#include <iostream>

using namespace std;

struct Node {
    char name[100];
    int quant;
    Node *next;
};

struct Queue {
    Node *head = nullptr;
    Node *tail = nullptr;
    int size = 0;
};

int main() {
    Queue *queue = new Queue;
    // тут мала бути логіка але не хватило часу



    delete queue;
}