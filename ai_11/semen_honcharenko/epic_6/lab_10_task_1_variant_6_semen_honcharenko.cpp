/*
    Лабораторна робота 10. Завдання 1. Варіант 6.
    Гончаренко Семен
    ШІ-11
*/
#include <cstdio>
using namespace std;

struct Node {
    int key;
    struct Node *prev;
    struct Node *next;
};

struct List {
    int size;
    struct Node *head;
    struct Node *tail;
};

struct List* createList() {
    struct List *list = new struct List;
    list->size = 0;
    list->head = NULL;
    list->tail = NULL;
    return list;
}

void pushBack(struct List *list, int value) {
    struct Node *node = new struct Node;
    node->key = value;
    node->next = NULL;
    node->prev = list->tail;
    if (list->tail != NULL) {
        list->tail->next = node;
    }
    else {
        list->head = node;
    }
    list->tail = node;
    list->size++;
}

void pushFront(struct List *list, int value) {
    struct Node *node = new struct Node;
    node->key = value;
    node->prev = NULL;
    node->next = list->head;
    if (list->head != NULL) {
        list->head->prev = node;
    }
    else {
        list->tail = node;
    }
    list->head = node;
    list->size++;
}

void deleteByNumber(struct List *list, int number) {
    if (number < 1 || number > list->size) {
        printf("Element with number %d does not exist!\n", number);
        return;
    }

    struct Node *p = list->head;
    for (int i = 1; i < number; i++) {
        p = p->next;
    }

    if (p->prev != NULL) {
        p->prev->next = p->next;
    }
    else {
        list->head = p->next;
    }
    if (p->next != NULL) {
        p->next->prev = p->prev;
    }
    else {
        list->tail = p->prev;
    }

    delete p;
    list->size--;
}

void printList(struct List *list) {
    if (list->head == NULL) {
        printf("List empty!\n");
        return;
    }
    struct Node *p = list->head;
    while (p != NULL) {
        printf("%d ", p->key);
        p = p->next;
    }
    printf("\n");
}

void deleteList(struct List *list) {
    struct Node *p = list->head;
    while (p != NULL) {
        struct Node *next = p->next;
        delete p;
        p = next;
    }
    delete list;
}

int main() {
    struct List *list = createList();

    int n;
    printf("How many elements: ");
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        int x;
        scanf("%d", &x);
        pushBack(list, x);
    }
    printf("List: ");
    printList(list);

    int number;
    printf("Number of element to delete: ");
    scanf("%d", &number);
    deleteByNumber(list, number);
    printf("After delete: ");
    printList(list);

    int value;
    printf("Number to add to the start: ");
    scanf("%d", &value);
    pushFront(list, value);
    printf("List: ");
    printList(list);

    deleteList(list);
    list = NULL;
    return 0;
}