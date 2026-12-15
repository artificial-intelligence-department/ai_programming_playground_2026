#include <iostream>
using namespace std;
struct Queue {
    struct Node {
        char name[1001];
        Node* next;
    };
    Node* head = nullptr;
    Node* next = nullptr;

}