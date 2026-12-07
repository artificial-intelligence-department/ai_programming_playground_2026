#include <iostream>
#include <cstring>

using namespace std;

struct Node{
    int key;
    Node *next = nullptr, *prev = nullptr;
};

void insertElements(Node*&head, Node*&tail, int index, int N){
    Node *cur = head;                        
    for(int i=0;i<index && cur != nullptr;i++){   
        cur = cur->next;
    }
    Node *left = (cur != nullptr) ? cur->prev : tail;   
    for(int i=0;i<N;i++){
        int t = 0;
        cin >> t;
        Node *added_i = new Node;
        added_i->key = t;
        added_i->prev = left;                
        added_i->next = cur;
        if(left != nullptr) left->next = added_i; else head = added_i;
        if(cur != nullptr) cur->prev = added_i; else tail = added_i;
        left = added_i;                      
    }
}

void eraseElements(Node*&head, Node*&tail, int index, int n){   
    Node *cur = head;
    for(int i=0;i<index && cur != nullptr;i++){   
        cur = cur->next;
    }
    for(int i=0;i<n && cur != nullptr;i++){      
        Node* del = cur;
        cur = cur->next;                        
        if (del->prev) del->prev->next = del->next; else head = del->next;
        if (del->next) del->next->prev = del->prev; else tail = del->prev;
        delete del;
    }
}

int sizeOfList(Node *head){
    int count = 0;
    Node *cur = head;
    while(cur != nullptr){
        cur = cur->next;
        count++;
    }
    return count;
}

int getElement(Node *head, int index){
    Node *cur = head;
    for(int i=0;i<index && cur != nullptr;i++){   
        cur = cur->next;
    }
    if(cur == nullptr) return 0;                 
    return cur->key;
}

void setElement(Node *head, int index, int value){
    Node *cur = head;
    for(int i=0;i<index && cur != nullptr;i++){  
        cur = cur->next;
    }
    if(cur == nullptr) return;                  
    cur->key = value;
}

ostream& operator<<(ostream& out, Node *head){    
    Node *cur = head;
    while(cur != nullptr){
        out << cur->key;
        if(cur->next != nullptr) out << ' ';
        cur = cur->next;
    }
    return out;
}

void freeList(Node*&head, Node*&tail){          
    while(head != nullptr){
        Node *del = head;
        head = head->next;
        delete del;
    }
    tail = nullptr;
}

int main(){
    Node *head = nullptr, *tail = nullptr;        
    int Q;
    cin >> Q;
    for(int j=0;j<Q;j++){
        char t[10];                              
        cin >> t;
        if(strcmp(t, "insert") == 0){             
            int index, N;
            cin >> index >> N;
            insertElements(head, tail, index, N);
        }
        else if(strcmp(t, "erase") == 0){
            int index, n;
            cin >> index >> n;
            eraseElements(head, tail, index, n);
        }
        else if(strcmp(t, "size") == 0){
            cout << sizeOfList(head) << '\n';
        }
        else if(strcmp(t, "get") == 0){
            int index;
            cin >> index;
            cout << getElement(head, index) << '\n';
        }
        else if(strcmp(t, "set") == 0){
            int index, value;
            cin >> index >> value;
            setElement(head, index, value);
        }
        else if(strcmp(t, "print") == 0){
            cout << head << '\n';
        }
    }
    freeList(head, tail);
    return 0;
}