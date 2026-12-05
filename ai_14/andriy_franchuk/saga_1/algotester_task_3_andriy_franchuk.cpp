#include <iostream>

using namespace std;

// Критерій 16: в коді використано свою структуру даних - однозв'язний список, для зберігання стану столу
struct Node{
    char key;
    Node* next;
    Node* prev;
};

int main() {
    char text[100001];
    cin >> text;
    // Критерій 17: в коді використано вказівники - вказівник вказує на один з вузлів списку
    Node* p = nullptr;
    for(char c : text){
        if(c == '\0'){
            break;
        }
        Node* temp = p;
        p = new Node{c, nullptr, p};
        if(temp){
            temp->next = p;
            p->prev = temp;
        }
    }

    int count = 0;
    Node* last = nullptr;
    for(; p; p = p->prev){
        if((!p->next || p->next->key == '_') && (!p->prev || p->prev->key == '_')&&(p->key!='#')){
            p->key = '#';
            count += 1;
        }
        last = p;
    }
    p = last;


    for(; p;){
        Node* t = p->next;
        delete p;
        p = t;
    }

    cout << count << endl;
}