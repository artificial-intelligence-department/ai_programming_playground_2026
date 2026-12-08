#include <iostream>
#include <cstring>

using namespace std;

template <typename T>                       
struct Node{
    T key;                                 
    Node *next = nullptr, *prev = nullptr;
};

template <typename T>                       
class List{
private:
    Node<T> *head = nullptr;                
    Node<T> *tail = nullptr;

public:
    List(){}                               
    ~List(){                               
        clear();
    }
    List(const List&) = delete;             
    List& operator=(const List&) = delete;

    void insertElements(int index, int N){  
        Node<T> *cur = head;
        for(int i=0;i<index && cur != nullptr;i++){
            cur = cur->next;
        }
        Node<T> *left = (cur != nullptr) ? cur->prev : tail;
        for(int i=0;i<N;i++){
            T t = T();                      
            cin >> t;
            Node<T> *added_i = new Node<T>; 
            added_i->key = t;
            added_i->prev = left;
            added_i->next = cur;
            if(left != nullptr) left->next = added_i; else head = added_i;
            if(cur != nullptr) cur->prev = added_i; else tail = added_i;
            left = added_i;
        }
    }

    void eraseElements(int index, int n){
        Node<T> *cur = head;
        for(int i=0;i<index && cur != nullptr;i++){
            cur = cur->next;
        }
        for(int i=0;i<n && cur != nullptr;i++){
            Node<T> *del = cur;
            cur = cur->next;
            if (del->prev) del->prev->next = del->next; else head = del->next;
            if (del->next) del->next->prev = del->prev; else tail = del->prev;
            delete del;
        }
    }

    int sizeOfList() const{                 
        int count = 0;
        Node<T> *cur = head;
        while(cur != nullptr){
            cur = cur->next;
            count++;
        }
        return count;
    }

    T getElement(int index) const{         
        Node<T> *cur = head;
        for(int i=0;i<index && cur != nullptr;i++){
            cur = cur->next;
        }
        if(cur == nullptr) return T();     
        return cur->key;
    }

    void setElement(int index, T value){    
        Node<T> *cur = head;
        for(int i=0;i<index && cur != nullptr;i++){
            cur = cur->next;
        }
        if(cur == nullptr) return;
        cur->key = value;
    }

    void clear(){                           
        while(head != nullptr){
            Node<T> *del = head;
            head = head->next;
            delete del;
        }
        tail = nullptr;
    }

    friend ostream& operator<<(ostream& out, const List& list){   
        Node<T> *cur = list.head;
        while(cur != nullptr){
            out << cur->key;
            if(cur->next != nullptr) out << ' ';
            cur = cur->next;
        }
        return out;
    }
};

int main(){
    List<int> list;                        
    int Q;
    cin >> Q;
    for(int j=0;j<Q;j++){
        char t[10];
        cin >> t;
        if(strcmp(t, "insert") == 0){
            int index, N;
            cin >> index >> N;
            list.insertElements(index, N); 
        }
        else if(strcmp(t, "erase") == 0){
            int index, n;
            cin >> index >> n;
            list.eraseElements(index, n);
        }
        else if(strcmp(t, "size") == 0){
            cout << list.sizeOfList() << '\n';
        }
        else if(strcmp(t, "get") == 0){
            int index;
            cin >> index;
            cout << list.getElement(index) << '\n';
        }
        else if(strcmp(t, "set") == 0){
            int index, value;
            cin >> index >> value;
            list.setElement(index, value);
        }
        else if(strcmp(t, "print") == 0){
            cout << list << '\n';
        }
    }
    return 0;                              
}