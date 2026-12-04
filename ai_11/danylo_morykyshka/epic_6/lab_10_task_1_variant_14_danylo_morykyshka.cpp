#include <iostream>
#include <cstring>
using namespace std;
struct Node
{
    char* key;
    Node* prev;
    Node* next;
};
struct List
{
    Node* head;
    Node* tail;
    int size;

};
void printForward(const List& list){
    for (Node* p = list.head; p != nullptr; p = p->next)
    {
        cout << p->key << ' ';
    }
    cout << '\n';
}
void printBackward(const List& list)
{
    for (Node* p = list.tail; p != nullptr; p = p->prev)
    {
        cout << p->key << ' ';
    }
    cout << '\n';
}
Node* makeNode(const char* s)
{
    Node* n = new Node;
    n->key = new char[strlen(s) + 1];
    strcpy(n->key, s);
    n->prev = nullptr;
    n->next = nullptr;
    return n;
}
Node* nodeAt(const List& list, int pos)
{
    Node* p = list.head;
    for (int i = 1; i < pos; i++)
    {
        p = p->next;
    }
    return p;   
}
void pushBack(List& list, const char* s)
{
    Node* n = makeNode(s);
    n->prev = list.tail;
    if(list.tail != nullptr)
    {
        list.tail->next = n;
    }
    else
    {
        list.head = n;
    }
    list.tail =n;
    list.size++;
}
void removeAt(List& list, int pos)
{
    Node* p = nodeAt(list, pos);
    if(p->prev != nullptr)
    {
        p->prev->next = p->next;
    }
    else
    {
        list.head = p->next;
    }
    if(p->next != nullptr)
    {
        p->next->prev = p->prev;    
    }
    else
    {
        list.tail = p->prev;
    }
    delete[] p->key;
    delete p;
    list.size--;
}
void insertAt(List& list, int pos, const char* s)
{
    if(pos == list.size + 1)
    {
        pushBack(list, s);
        return;
    }
    Node* q = nodeAt(list, pos);
    Node* n =  makeNode(s);
    n->prev = q->prev;
    n->next = q;
    if(q->prev != nullptr)
    {
        q->prev->next = n;
    }
    else
    {
        list.head = n;
    }
    q->prev = n;
    list.size++;
}
void sortDesc(int* a, int k)
{
    for (int i = 1; i < k; i++)
    {
        int x = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] < x)
        {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = x;
    }
}
void sortPairsAsc(int* pos, char words[][256], int k)
{
    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j + 1 < k - i; j++)
        {
            if(pos[j] > pos[j + 1])
            {
                int t = pos[j];
                pos[j] = pos[j + 1];
                pos[j + 1] =  t;
                char tmp[256];
                strcpy(tmp, words[j]);
                strcpy(words[j], words[j + 1]);
                strcpy(words[j + 1], tmp);
            }
        }
    }
    
}
bool hasRepeats(const int* a, int k)
{
    for (int i = 0; i < k; i++)
        for (int j = i + 1; j < k; j++)
            if (a[i] == a[j]) return true;
    return false;
}
bool okDelete(const int* a, int k, int size)
{
    if (hasRepeats(a, k)) return false;
    for (int i = 0; i < k; i++)
        if (a[i] < 1 || a[i] > size) return false;
    return true;
}
bool okInsert(const int* pos, int k, int size)
{
    if (hasRepeats(pos, k)) return false;
    for (int i = 0; i < k; i++)
        if (pos[i] < 1 || pos[i] > size + i + 1) return false;
    return true;
}
void clear(List& list)
{
    Node* p = list.head;
    while (p != nullptr)
    {
        Node* nx = p->next;
        delete[] p->key;
        delete p;
        p =nx;
    }
    list.head =  nullptr;
    list.tail = nullptr;
    list.size = 0;
}
const int MAXK = 100;
int main()
{
    List list = {nullptr, nullptr, 0};
    char buf[256];
    int n;
    cin >> n;
    cin.ignore();
    for (int i = 0; i < n; i++)
    {
        cin.getline(buf, 256);
        pushBack(list, buf);
    }
    cout << "Список:\n";
    printForward(list);
    printBackward(list);
    int k;
    cin >> k;
    if(k < 0 || k > MAXK)
    {
        cout << "Помилка: Неправильне значення k.\n";
        clear(list);
        return 1;
    }
    int del[MAXK];
    for (int i = 0; i < k; i++)
    {
        cin >> del[i];
    }
    if(okDelete(del, k, list.size))
    {
        sortDesc(del, k);
        for (int i = 0; i < k; i++)
        {
            removeAt(list, del[i]);
        }
        cout << "Після видалення:\n";
        printForward(list);
        printBackward(list);
    }
    else
    {
        cout << "Помилка: введено неправильні числа для видалення\n";
    }
    cin >> k;
    if (k < 0 || k > MAXK)
    {
        cout << "Помилка: неправильне число K\n";
        clear(list);
        return 1;
    }
    int pos[MAXK];
    char words[MAXK][256];
    for (int i = 0; i < k; i++)
    {
        cin >> pos[i];
        cin.get();                  
        cin.getline(words[i], 256);
    }
    sortPairsAsc(pos, words, k);
    if (okInsert(pos, k, list.size))
    {
        for (int i = 0; i < k; i++)
        {
            insertAt(list, pos[i], words[i]);
        }
        cout << "Піля вставки:\n";
        printForward(list);
        printBackward(list);
    }
    else
    {
        cout << "Помилка: неправильні числа для вставки\n";
    }

    clear(list);   
}