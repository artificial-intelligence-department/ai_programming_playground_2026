#include <iostream>
#include <cstring>

struct Customer {
    char name[21];
    int items;
};

struct QNode {
    Customer v;
    QNode* next = nullptr;
};

struct Queue {
    QNode* tail = nullptr;
    QNode* head = nullptr;
    int c[1000];
};

struct Shop {
    Queue r;
    Queue express;
};

int main() {
    Shop s;
    Customer cu;

    return 0;
}
