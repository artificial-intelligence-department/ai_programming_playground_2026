#include <iostream>
using namespace std;
struct Node{
    long long apples;
    int price;
    int minPrice;
    Node* next;
};
int main(){
    int n;
    cin>>n;
    Node* head = nullptr;
    Node* tail = nullptr;
    for(int i=0; i<n; i++){
        Node* node = new Node;
        cin>>node->apples;
        node->next = nullptr;
        if(head == nullptr){
            head = node;
        }
        else{
            tail->next = node;
        }
        tail = node;
    }
    tail->next = head;
    long long b;
    cin>>b;
    Node* current = head;
    for(int i=0; i<n; i++){
        cin>>current->price;
        current->minPrice = current->price;
        current = current->next;
    }
    long long best = 0;
    Node* start = head;
    for(int k=0; k<n; k++){
        long long cost = k*b;
        Node* basket = head;
        Node* prices = start;
        for(int i=0; i<n; i++){
            if(prices->price < basket->minPrice){
                basket->minPrice = prices->price;
            }
            cost += basket->apples*basket->minPrice;
            basket = basket->next;
            prices = prices->next;
        }
        if(k == 0 || cost < best){
            best = cost;
        }
        start = start->next;
    }
    cout<<best;
    tail->next = nullptr;
    while(head != nullptr){
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    return 0;
}
