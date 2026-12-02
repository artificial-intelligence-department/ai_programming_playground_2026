//гра в боулінг

#include <iostream>
using namespace std;

struct Node {
    int num;
    int points;
    Node* next;
    Node* prev;
};

void cinTeams(Node*& head, Node*& tail, int n) {
    for (int i = 0; i < n; i++) {
        int points;
        cin >> points;

        Node* team = new Node{i + 1, points, nullptr, tail};

        if (head == nullptr) {
            head = team;
        } else {
            tail->next = team;
        }

        tail = team;
    }
}

void sortTeams(Node* head) {
    for (Node* a = head; a != nullptr; a = a->next) {
        Node* smallest = a;

        for (Node* b = a->next; b != nullptr; b = b->next) {
            if (b->points < smallest->points) {
                smallest = b;
            }
        }

        int points = a->points;
        int num = a->num;

        a->points = smallest->points;
        a->num = smallest->num;
        smallest->points = points;
        smallest->num = num;
    }
}

long long checkFor(const Node* head) {
    long long count = 0;

    if (head == nullptr || head->next == nullptr) {
        return 0;
    }

    for (const Node* target = head->next->next; target != nullptr; target = target->next) {
        const Node* left = head;
        const Node* right = target->prev;

        
        while (left != right && left->prev != right) {
            long long x = left->points;
            long long y = right->points;

            if (x + y < target->points) {
                left = left->next;
            } else if (x + y > target->points) {
                right = right->prev;
            } else if (x == y) {
                
                long long k = 1;
                for (const Node* p = left; p != right; p = p->next) {
                    k++;
                }

                count += k * (k - 1) / 2;
                break;
            } else {
                long long leftCount = 0;
                long long rightCount = 0;

                while (left->points == x) {
                    leftCount++;
                    left = left->next;
                }

                while (right->points == y) {
                    rightCount++;
                    right = right->prev;
                }

                count += leftCount * rightCount;
            }
        }
    }

    return count;
}

int main() {
    
    Node* head = nullptr;
    Node* tail = nullptr;

    int n;
    if (!(cin >> n)) {
        return 0;
    }

    cinTeams(head, tail, n);
    sortTeams(head);
    cout << checkFor(head) << '\n';

    while (head != nullptr) {
        Node* next = head->next;
        delete head;
        head = next;
    }
}