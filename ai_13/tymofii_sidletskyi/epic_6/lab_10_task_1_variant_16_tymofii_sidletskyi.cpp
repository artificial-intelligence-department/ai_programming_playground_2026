#include <iostream>
#include <cstring>
using namespace::std;
/* Лаб 10 варіант 16
   Сідлецький Тимофій
*/

struct Node {
    char* key;
    Node *next;
    Node *prev;
};
struct List {
    size_t size;
    Node *head;
    Node *tail;
};
List* createList () {
    List *temp = new List;
    temp-> size = 0;
    temp-> head = nullptr;
    temp-> tail = nullptr;
    return temp;
}
void printList (List *list) {
    Node *p;
    p = list->head;
    if(p==nullptr) cout << "List is empty";
    else {
        do {
        cout << p-> key << " ";
        p = p->next;
        } while (p != nullptr);
    }
    cout << endl;
}
void pushBack (List *list, char *value) {
    Node *temp = new Node{value, nullptr, list->tail};
    if (list->tail) list->tail->next = temp;
    else list->head = temp;
    list->tail = temp;
}
bool deleteKElement (List *list,char *value) {
    Node *temp = list->head;
    while (temp && strcmp(temp->key,value) != 0) {
        temp = temp->next;        
    }
    if (temp == nullptr) {
        return false;
    }
    if (temp->prev) temp->prev->next = temp->next; 
    else list->head = temp->next;
    if (temp->next) temp->next->prev = temp->prev;
    else list->tail = temp->prev;
    delete temp;

    return true;
}

int main () {
    char key[3];
    int K;
    char a[] = "10";
    char b[] = "20";
    char c[] = "30";
    char d[] = "40";
    char e[] = "50";
    char f[] = "60";
    char g[] = "70";
    List *list = createList();
    pushBack(list, a);
    pushBack(list, b);
    pushBack(list, c);
    pushBack(list, d);
    pushBack(list, e);
    pushBack(list, f);
    printList(list);
    cout << "Введіть елемент для знищення: ";
    cin >> key;
    deleteKElement(list, key);
    printList(list);
    cout << "Скільки елементів додати в кінець: ";
    cin >> K;
    for (int i = 0; i < K; i++) {
        pushBack(list, g);
    }
    printList(list);
    return 0;
}