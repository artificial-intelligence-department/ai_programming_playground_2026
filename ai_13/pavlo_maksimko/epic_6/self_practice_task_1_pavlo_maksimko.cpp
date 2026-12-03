/*Задача 1856 - "Сусідні послідовні"
Максімко Павло - СШІ-13*/
 
#include <iostream>
 
using namespace std;
 
struct Node
{
    long long key;
    Node *prev;
    Node *next;
    bool alive; //чи вузол ще є у списку
};
 
struct DoubleList
{
    int size;
    Node *head;
    Node *tail;
};
 
DoubleList *createList();
Node *pushBack(DoubleList *list, long long key);
void removeNode(DoubleList *list, Node *node);
void merge(Node **A, int left, int right, int mid, Node **t);
void mergeSort(Node **A, int left, int right, Node **t);
bool canLeaveOne(DoubleList *list, Node **order, int n);
void deleteList(DoubleList *&list, Node **order, int n);
 
int main()
{
    int n;
    cin >> n;
 
    DoubleList *list = createList();
    Node **order = new Node*[n];
    for(int i = 0; i < n; i++)
    {
        long long key;
        cin >> key;
        order[i] = pushBack(list, key);
    }
 
    Node **temp = new Node*[n];
    mergeSort(order, 0, n - 1, temp);
    delete[] temp;
 
    if(canLeaveOne(list, order, n)) cout << "TAK" << endl;
    else cout << "NI" << endl;
 
    deleteList(list, order, n);
    delete[] order;
    return 0;
}
 
DoubleList *createList()
{
    DoubleList *list = new DoubleList;
    list->size = 0;
    list->head = nullptr;
    list->tail = nullptr;
    return list;
}
 
Node *pushBack(DoubleList *list, long long key)
{
    Node *node = new Node;
    node->key = key;
    node->alive = true;
    node->next = nullptr;
    node->prev = list->tail;
 
    if(list->tail != nullptr) list->tail->next = node;
    else list->head = node; 
 
    list->tail = node;
    list->size++;
    return node;
}
 
void removeNode(DoubleList *list, Node *node)
{
    if(node->prev != nullptr) node->prev->next = node->next;
    else list->head = node->next; 
 
    if(node->next != nullptr) node->next->prev = node->prev;
    else list->tail = node->prev; 
 
    node->alive = false;
    list->size--;
}
 
void merge(Node **A, int left, int right, int mid, Node **t)
{
    int i = left;
    int j = mid + 1;
    int k = 0;
 
    while(i <= mid && j <= right)
    {
        if(A[i]->key <= A[j]->key)
        {
            t[k] = A[i];
            i++; k++;
        }
        else
        {
            t[k] = A[j];
            j++; k++;
        }
    }
 
    while(i <= mid)
    {
        t[k] = A[i];
        i++; k++;
    }
 
    while(j <= right)
    {
        t[k] = A[j];
        j++; k++;
    }
 
    for(int p = 0; p < k; p++)
    {
        A[left + p] = t[p];
    }
}
 
void mergeSort(Node **A, int left, int right, Node **t)
{
    if(left >= right) return;
 
    int mid = left + (right - left) / 2;
 
    mergeSort(A, left, mid, t);
    mergeSort(A, mid + 1, right, t);
    merge(A, left, right, mid, t);
}
 
bool canLeaveOne(DoubleList *list, Node **order, int n)
{
    for(int i = 0; i < n; i++)
    {
        Node *current = order[i];
        if(!current->alive) continue;
 
        long long m = current->key; 
 
        Node *first = current;
        while(first->prev != nullptr && first->prev->key == m) first = first->prev;
        Node *last = current;
        while(last->next != nullptr && last->next->key == m) last = last->next;
 
        if(first == list->head && last == list->tail) return first == last;
 
        bool leftOk = (first->prev != nullptr && first->prev->key == m + 1);
        bool rightOk = (last->next != nullptr && last->next->key == m + 1);
        if(!leftOk && !rightOk) return false;
 
        Node *node = first;
        while(true)
        {
            Node *next = node->next;
            bool stop = (node == last);
            removeNode(list, node);
            if(stop) break;
            node = next;
        }
    }
    return list->size == 1;
}
 
void deleteList(DoubleList *&list, Node **order, int n)
{
    if(list == nullptr) return;
    for(int i = 0; i < n; i++)
    {
        delete order[i];
    }
    delete list;
    list = nullptr;
}
 