#include <iostream>
#include <cstring>
using namespace std;

template <typename T>
struct Node {
    T key;
    Node<T> *next;
    Node<T> *prev; 
};

template <typename T>
class List {
private:
    size_t size;
    Node<T> *head;
    Node<T> *tail;

public:
    List(){
    size = 0;
    head = tail = nullptr;
    }
    ~List(){
        Node<T> *element = head;
        while (element != nullptr){
            Node<T> *next_elm = element->next;
            delete element;
            element = next_elm;
        }
    }
    void list_size(){
        cout << size << endl;
    }

    void insert()
    {
        size_t index;
        int n;
        cin >> index >> n;

        size_t old_size = size;
        Node<T> *insert_head = nullptr;
        Node<T> *insert_tail = nullptr;
        for (int i = 0; i < n; i++){
            Node<T> *newkey = new Node<T>;
            cin >> newkey->key;
            newkey->prev = insert_tail;
            newkey->next = nullptr;
            if (insert_head == nullptr){
                insert_head = insert_tail = newkey;
            } else {
                insert_tail->next = newkey;
                insert_tail = newkey;
            }
            size++;
        }

        if (head == nullptr){
            head = insert_head;
            tail = insert_tail;
        } else if (index >= old_size){
            tail->next = insert_head;
            insert_head->prev = tail;
            tail = insert_tail;
        } else if (index == 0){
            insert_tail->next = head;
            head->prev = insert_tail;
            head = insert_head;
        } else {
            Node<T> *element = head; 
            for (int i = 0; i < index; i++){
                if (element != nullptr){
                    element = element->next;
                }
            }
            Node<T> *before = element->prev;
            before->next = insert_head;
            insert_head->prev = before;
            insert_tail->next = element;
            element->prev = insert_tail;
        }
    }

    void erase()
    {
        int beg;
        int n;
        cin >> beg >> n;

        Node<T> *element = head;
        for (int i = 0; i < beg; i++){
            if (element != nullptr){
                element = element->next;
            }
        }
        Node<T> *before_elm = element->prev;
        for (int i = 0; i < n; i++){
            Node<T> *next_elm = element->next;
            delete element;
            size--;
            element = next_elm;
        }
        if (before_elm != nullptr){
            before_elm->next = element;
        } else {
            head = element;
        }
        if (element != nullptr){
            element->prev = before_elm;
        } else {
            tail = before_elm;
        }
    }

    void get()
    {
        int index;
        cin >> index;
        Node<T> *element = head;
        for (int i = 0; i < index; i++){
            element = element->next;
        }
        cout << element->key << endl;
    }

    void set()
    {
        int index;
        cin >> index;
        Node<T> *element = head;
        for (int i = 0; i < index; i++){
            element = element->next;
        }
        T newkey; 
        cin >> newkey;
        element->key = newkey;
    }
    template <typename U>
    friend ostream& operator<<(ostream &os, const List<U> &curr_list);
};

template <typename T>
ostream& operator<<(ostream &os, const List<T> &curr_list)
{
    Node<T> *curr = curr_list.head;
    while (curr != nullptr){
        os << curr->key;
        if (curr->next != nullptr){
            os << " ";
        }
        curr = curr->next;
    }
    return os;
}

int main()
{
    List<int> created_list;
    int N;
    cin >> N;
    for (int i = 0; i < N; i++){
        char action[50] = {0};
        cin >> action;
        if (strcmp(action, "insert") == 0){
            created_list.insert();
        } else if (strcmp(action, "print") == 0){
            cout << created_list << endl;
        } else if (strcmp(action, "erase") == 0){
            created_list.erase();
        } else if (strcmp(action, "get") == 0){
            created_list.get();
        } else if (strcmp(action, "set") == 0){
            created_list.set();
        } else if (strcmp(action, "size") == 0){
            created_list.list_size();
        }
    }
    return 0;
}