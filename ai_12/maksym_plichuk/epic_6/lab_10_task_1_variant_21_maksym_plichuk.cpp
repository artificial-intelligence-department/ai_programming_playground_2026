#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>

using namespace std;

struct DNode{
    char *val;
    DNode *next, *prev;
};

struct DBList {
    int size;
    DNode *head;
    DNode *tail;
};

DBList* createDbList(){
    DBList *tmp = new DBList;
    tmp->size = 0;
    tmp->head = nullptr;
    tmp->tail = nullptr;
    return tmp;
}

char* copyStr(const char* c){
    char *newChar = new char[strlen(c) + 1];
    strcpy(newChar, c);
    return newChar;
}

void deleteList(DBList &list){
    DNode *p = list.head;
    while (p != nullptr) {
        DNode *next = p->next;
        delete[] p->val;
        delete p;
        p = next;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

void pushFront(DBList &list,const char *data) {
    DNode *node = new DNode{copyStr(data), list.head, nullptr};

    if(list.head !=nullptr){
        list.head->prev = node;
    }else{
        list.tail = node;
    }
    list.head = node;
    list.size++;
}
void pushBack(DBList &list,const  char* data){
    DNode *node = new DNode{copyStr(data), nullptr, list.tail};

    if (list.tail != nullptr) {
        list.tail->next = node;
    } else{
        list.head = node;
    }

    list.tail = node;
    list.size++;
}

void printDbList(DBList &list){
    cout << "Number of elements: " << list.size << endl;

    DNode *p = list.head;
    if (p == nullptr) {
        printf("List is empty!\n");
    }
    while (p != nullptr)
    {
        cout << p->val << " ";  
        p = p->next;
    }
    cout << endl;
}

void addKFront(DBList& list, int k){
    for (int i = 0; i < k; i++)
    {
        cout << "Enter char: ";
        char *c = new char[2];
        cin >> c;
        pushFront(list, c);
    }
}
void addKTail(DBList& list, int k){
    for (int i = 0; i < k; i++)
    {
        cout << "Enter char: ";
        char *c = new char[2];
        cin >> c;
        pushBack(list, c);
    }
}

void deleteBefore(DBList&list, DNode *node){
    DNode *victim = node->prev;
    if (victim==nullptr) {
        cout << "No elements before " << node->val << endl;
        return;
    }

    DNode *pp = victim->prev;
    node->prev = victim->prev;

    if (pp != nullptr){
        pp->next = node;
    } else{
        list.head = node;
    }

    delete[] victim->val;
    delete victim;
    list.size--;
}
void deleteAfter(DBList&list, DNode *node){
    DNode *victim = node->next;
    if (victim==nullptr) {
        cout << "No elements after " << node->val << endl;
        return;
    }

    DNode *nn = victim->next;
    node->next = victim->next;

    if (nn !=nullptr){
        nn->prev = node;
    }
    else {
        list.tail = node;
    }

    delete[] victim->val;
    delete victim;
    list.size--;
}

void deleteBeforeI(DBList&list,const char* c){
    DNode* p = list.head;
    for (int i = 0; i < list.size; i++)
    {
        if (strcmp(p->val, c) == 0) {
            deleteBefore(list, p);
            break;
        } 
        p = p->next;
    }
}
void deleteAfterI(DBList&list,const char* c){
    DNode* p = list.head;
    for (int i = 0; i < list.size; i++)
    {
        if (strcmp(p->val, c) == 0) {
            deleteAfter(list, p);
            break;
        }
        p = p->next;
    }
}

int main()
{
    DBList *list = createDbList();

    pushBack(*list, "d");
    pushBack(*list, "k");
    pushBack(*list, "q");
    pushBack(*list, "s");

    printDbList(*list);

    addKFront(*list, 3);
    printDbList(*list); 
    deleteBeforeI(*list, "q");
    printDbList(*list);
    deleteAfterI(*list, "k");
    printDbList(*list);

    addKFront(*list, 3);
    addKTail(*list, 3);
    printDbList(*list);

    deleteList(*list);
    return 0;
}