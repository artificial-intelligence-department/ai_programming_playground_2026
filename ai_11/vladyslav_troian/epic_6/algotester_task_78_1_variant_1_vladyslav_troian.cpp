#include <iostream>
#include <cstring>
using namespace std;

struct Node {
    int key;
    Node *next;
    Node *prev; 
};

struct list {
    size_t size;
    Node *head;
    Node *tail;
};

list *createList()
{
    list *curr_list = new list;
    curr_list->size = 0;
    curr_list->head = curr_list->tail = nullptr;
    return curr_list;
}

void insert(list *curr_list)
{
    size_t index;
    int n;
    cin >> index >> n;

    size_t old_size = curr_list->size;
    Node *insert_head = nullptr;
    Node *insert_tail = nullptr;
    for (int i = 0; i < n; i++){
        Node *newkey = new Node;
        cin >> newkey->key;
        newkey->prev = insert_tail;
        newkey->next = nullptr;
        if (insert_head == nullptr){
            insert_head = insert_tail = newkey;
        } else {
            insert_tail->next = newkey;
            insert_tail = newkey;
        }
        curr_list->size++;
    }

    if (curr_list->head == nullptr){
        curr_list->head = insert_head;
        curr_list->tail = insert_tail;
    } else if (index >= old_size){
        curr_list->tail->next = insert_head;
        insert_head->prev = curr_list->tail;
        curr_list->tail = insert_tail;
    } else if (index == 0){
        insert_tail->next = curr_list->head;
        curr_list->head->prev = insert_tail;
        curr_list->head = insert_head;
    } else {
        Node *element = curr_list->head; 
        for (int i = 0; i < index; i++){
            if (element != nullptr){
                element = element->next;
            }
        }
        Node *before = element->prev;
        before->next = insert_head;
        insert_head->prev = before;
        insert_tail->next = element;
        element->prev = insert_tail;
    }
}

void erase(list *curr_list)
{
    int beg;
    int n;
    cin >> beg >> n;

    Node *element = curr_list->head;
    for (int i = 0; i < beg; i++){
        if (element != nullptr){
            element = element->next;
        }
    }
    Node *before_elm = element->prev;
    for (int i = 0; i < n; i++){
        Node *next_elm = element->next;
        delete element;
        curr_list->size--;
        element = next_elm;
    }
    if (before_elm != nullptr){
        before_elm->next = element;
    } else {
        curr_list->head = element;
    }
    if (element != nullptr){
        element->prev = before_elm;
    } else {
        curr_list->tail = before_elm;
    }
}

void get(list *curr_list)
{
    int index;
    cin >> index;
    Node *element = curr_list->head;
    for (int i = 0; i < index; i++){
        element = element->next;
    }
    cout << element->key << endl;
}

void set(list *curr_list)
{
    int index;
    cin >> index;
    Node *element = curr_list->head;
    for (int i = 0; i < index; i++){
        element = element->next;
    }
    int newkey; 
    cin >> newkey;
    element->key = newkey;
}

ostream& operator<<(ostream &os, const list &curr_list)
{
    Node *curr = curr_list.head;
    while (curr != nullptr){
        os << curr->key;
        if (curr->next != nullptr){
            os << " ";
        }
        curr = curr->next;
    }
    return os;
}

void clear(list *curr_list)
{
    Node *element = curr_list->head;
    while (element != nullptr){
        Node *next_elm = element->next;
        delete element;
        element = next_elm;
    }
    delete curr_list;
}

int main()
{
    list *created_list = createList();
    int N;
    cin >> N;
    for (int i = 0; i < N; i++){
        char action[50] = {0};
        cin >> action;
        if (strcmp(action, "insert") == 0){
            insert(created_list);
        } else if (strcmp(action, "print") == 0){
            cout << *created_list << endl;
        } else if (strcmp(action, "erase") == 0){
            erase(created_list);
        } else if (strcmp(action, "get") == 0){
            get(created_list);
        } else if (strcmp(action, "set") == 0){
            set(created_list);
        } else if (strcmp(action, "size") == 0){
            cout << created_list->size << endl;
        }
    }
    clear(created_list);
    return 0;
}