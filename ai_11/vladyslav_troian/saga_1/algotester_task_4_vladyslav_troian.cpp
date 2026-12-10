// Стайня
#include <iostream>
#include <string>
using namespace std;

struct horse {
    int pos;
    char status;
    horse *next;
    horse *prev;
};

struct hlist {
    size_t size;
    horse *head;
    horse *tail;
};

hlist *createList()
{
    hlist *list = new hlist;
    list->head = nullptr;
    list->tail = nullptr;
    list->size = 0;
    return list;
}

horse *node_index[300005];

void change(int last, char status, hlist *list)
{
    while (list->tail != nullptr && list->tail->pos <= last){
        horse *toDelete = list->tail;
        list->tail = list->tail->prev;
        if (list->tail != nullptr){
            list->tail->next = nullptr;
        } else {
            list->head = nullptr;
        }
        delete toDelete;
        list->size--;
    }

    horse *Node = new horse;
    Node->pos = last;
    Node->status = status;
    Node->next = nullptr;
    Node->prev = list->tail;
    if (list->head == nullptr){
        list->head = Node;
        list->tail = Node;
    } else {
        list->tail->next = Node;
        list->tail = Node;
    }
    node_index[list->size] = Node;
    list->size++;
}

void print(int hor, hlist *list, const char *s)
{
    int l = 0;
    int r = (int)list->size - 1;
    horse *bestNode = nullptr;
    while (l <= r){
        int mid = l + (r-l)/2;
        if (node_index[mid]->pos >= hor){
            bestNode = node_index[mid];
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
    
    if (bestNode != nullptr){
        cout << bestNode->status << endl;
    } else {
        cout << s[hor-1] << endl;
    }
}

void clear(hlist *list)
{
    horse *element = list->head;
    while (element != nullptr){
        horse *next = element->next;
        delete element;
        element = next;
    }
    delete list;
}

int main()
{
    int n;
    int q;
    cin >> n >> q;
    char *s = new char[n];
    for (int i = 0; i < n; i++){
        cin >> s[i];
    }
    hlist *list = createList();
    for (int k = 0; k < q; k++){
        int option;
        int i;
        cin >> option >> i;
        if (option == 1){
            char status;
            cin >> status;
            change(i, status, list);
        } else if (option == 2){
            print(i, list, s);
        }
    }
    delete[] s;
    clear(list);
    return 0;
}