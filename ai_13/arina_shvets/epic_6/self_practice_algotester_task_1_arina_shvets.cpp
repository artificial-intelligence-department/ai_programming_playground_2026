#include <iostream>
using namespace std;

struct Node{
    int value;
    Node* next;
};

void push(Node*& top, Node* node){
    node->next = top;
    top = node;
}

Node* pop(Node*& top){
    Node* node = top;
    top = top->next;
    node->next = nullptr;
    return node;
}

Node* readList(int n){
    Node* head = nullptr;
    Node* tail = nullptr;
    for (int i = 0; i < n; i++){
        int value;
        cin >> value;
        Node* node = new Node{value, nullptr};
        if (head == nullptr){
            head = node;
        }
        else {
            tail->next = node;
        }
        tail = node;
    }
    return head;
}

long long removeFours(Node*& head){
    Node* top = nullptr;
    long long score = 0;

    while (head != nullptr){
        Node* current = pop(head);
        while (top != nullptr && top->next != nullptr && top->value == 4 && (top->next->value == 7 || current->value == 7)){
            score += top->next->value + current->value;
            delete pop(top);
        }
        push(top, current);
    }

    while (top != nullptr){
        push(head, pop(top));
    }

    return score;
}

long long removeRemaining(Node* head){
    long long score = 0;
    if (head == nullptr){ 
        return score;
    }

    Node* left = head;
    while (left->next != nullptr && left->next->next != nullptr){
        Node* middle = left->next;
        Node* right = middle->next;
        if (left->value == 7 && middle->value == 7 && right->value == 7){
            score += left->value + right->value;
            left->next = right;
            delete middle;
        } 
        else {
            left = middle;
        }
    }

    while (head->next != nullptr && head->next->next != nullptr){
        Node* middle = head->next;
        Node* right = middle->next;
        score += head->value + right->value;
        head->next = right;
        delete middle;
    }
    return score;
}

void deleteList(Node*& head){
    while (head != nullptr){
        delete pop(head);
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)){ 
        return 0;
    }
    Node* head = readList(n);

    long long score = removeFours(head);
    score += removeRemaining(head);
    cout << score << '\n';

    deleteList(head);
    return 0;
}