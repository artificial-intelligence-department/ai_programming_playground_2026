#include <iostream>
using namespace std;
struct Node{
    int x;
    Node* next;
};
int main(){
    int n;
    cin>>n;
    Node* head = nullptr;
    Node* tail = nullptr;
    for(int i=0; i<n; i++){
        Node* node = new Node;
        cin>>node->x;
        node->next = nullptr;
        if(head == nullptr){
            head = node;
        }
        else{
            tail->next = node;
        }
        tail = node;
    }
    int p;
    cin>>p;
    int left = p;
    int right = p;
    int count = 0;
    Node* current = head;
    while(current != nullptr){
        int x = current->x;
        if(x <= right && x+1 >= left){
            count++;
            if(x < left){
                left = x;
            }
            if(x+1 > right){
                right = x+1;
            }
        }
        current = current->next;
    }
    cout<<count;
    while(head != nullptr){
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    return 0;
}
