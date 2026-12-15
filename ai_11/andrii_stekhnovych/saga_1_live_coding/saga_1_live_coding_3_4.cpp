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
// По час уне втигаю доробити. Викоритсання черги, методів enqueue/dequeue. Ввід команд через scanf("%s", s), у структурі збергіаємо масив чарів, Node - вузол однозв'язного списку з вказівником на наступний вузол і так дальше...