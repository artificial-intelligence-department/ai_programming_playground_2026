#include <iostream>
#include <cstring>
using namespace std;

template <typename T>
class List{
private:
    class Node{
    public:
        T data;
        Node* prev;
        Node* next;

        Node(const T& value, Node* left, Node* right)
            : data(value), prev(left), next(right) {}
    };

    Node* head;
    Node* tail;
    int count;

    Node* getNode(int index) const{
        if (index < count / 2){
            Node* p = head;
            for (int i = 0; i < index; i++){ 
                p = p->next;
            }
            return p;
        }
        Node* p = tail;
        for (int i = count - 1; i > index; i--){ 
            p = p->prev;
        }
        return p;
    }

public:
    List() : head(nullptr), tail(nullptr), count(0) {}
    List(const List&) = delete;
    List& operator=(const List&) = delete;

    ~List(){
        clear();
    }

    void insert(int index, int n){
        if (n == 0){
            return;
        } 

        Node* right = (index == count) ? nullptr : getNode(index);
        Node* left = (right == nullptr) ? tail : right->prev;

        for (int i = 0; i < n; i++){
            T value;
            cin >> value;
            Node* p = new Node(value, left, right);
            if (left != nullptr){ 
                left->next = p;
            }
            else { 
                head = p;
            }
            if (right != nullptr){ 
                right->prev = p;
            }
            else { 
                tail = p;
            }
            left = p;
            count++;
        }
    }

    void erase(int index, int n){
        if (n == 0){ 
            return;
        }

        Node* p = getNode(index);
        Node* left = p->prev;
        for (int i = 0; i < n; i++){
            Node* next = p->next;
            delete p;
            p = next;
        }
        if (left != nullptr){ 
            left->next = p;
        }
        else {
            head = p;
        }
        if (p != nullptr){ 
            p->prev = left;
        }
        else {
            tail = left;
        }
        count -= n;
    }

    int size() const{
        return count;
    }

    T get(int index) const{
        return getNode(index)->data;
    }

    void set(int index, const T& value){
        getNode(index)->data = value;
    }

    void clear(){
        Node* p = head;
        while (p != nullptr){
            Node* next = p->next;
            delete p;
            p = next;
        }
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

    friend ostream& operator<<(ostream& out, const List& list){
        Node* p = list.head;
        while (p != nullptr){
            out << p->data;
            if (p->next != nullptr){ 
                out << ' ';
            }
            p = p->next;
        }
        return out;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    List<int> list;
    int Q;
    cin >> Q;

    for (int i = 0; i < Q; i++){
        char command[16];
        cin.width(16);
        cin >> command;
        int index, n, value;

        if (strcmp(command, "insert") == 0){
            cin >> index >> n;
            list.insert(index, n);
        } 
        else if (strcmp(command, "erase") == 0){
            cin >> index >> n;
            list.erase(index, n);
        } 
        else if (strcmp(command, "size") == 0){
            cout << list.size() << '\n';
        } 
        else if (strcmp(command, "get") == 0){
            cin >> index;
            cout << list.get(index) << '\n';
        } 
        else if (strcmp(command, "set") == 0){
            cin >> index >> value;
            list.set(index, value);
        } 
        else if (strcmp(command, "print") == 0){
            cout << list << '\n';
        }
    }
    return 0;
}