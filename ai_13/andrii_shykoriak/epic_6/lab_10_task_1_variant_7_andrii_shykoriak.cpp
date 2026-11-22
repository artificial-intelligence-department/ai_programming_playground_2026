#include <stdio.h>
#include <stdlib.h>

typedef struct _Node {
    char* pc;
    struct _Node *next;
    struct _Node *prev;
} Node;


typedef struct _DblLinkedList {
    size_t size;
    Node *head;
    Node *tail;
} DblLinkedList;


DblLinkedList* createDblLinkedList() {
    DblLinkedList *tmp = (DblLinkedList*)malloc(sizeof(DblLinkedList));
    if (tmp == NULL) {
        exit(1);
    }
    tmp->size = 0;
    tmp->head = tmp->tail = NULL;
    return tmp;
}

void deleteDblLinkedList(DblLinkedList **list) {
    Node *tmp = (*list)->head;
    Node *next = NULL;
    while (tmp) {
        next = tmp->next;
        free(tmp);
        tmp = next;
    }
    free(*list);
    (*list) = NULL;
}

char* popFront(DblLinkedList *list) {
    Node *prev;
    char *tmp;
    if (list->head == NULL) {
        exit(2);
    }
    prev = list->head;
    list->head = list->head->next;
    if (list->head) {
        list->head->prev = NULL;
    }
    if (prev == list->tail) {
        list->tail = NULL;
    }
    tmp = prev->pc;
    free(prev);
    list->size--;
    return tmp;
}


void pushBack(DblLinkedList *list, char *value) {
    Node *tmp = (Node*)malloc(sizeof(Node));
    if (tmp == NULL) {
        exit(3);
    }
    tmp->pc = value;
    tmp->next = NULL;
    tmp->prev = list->tail;
    if (list->tail) {
        list->tail->next = tmp;
    }
    list->tail = tmp;

    if (list->head == NULL) {
        list->head = tmp;
    }
    list->size++;
}

void printDblLinkedList(DblLinkedList *list) {
    Node *tmp = list->head;
    while (tmp) {
        printf("%s -> ", tmp->pc);
        tmp = tmp->next;
    }
    printf("NULL (Розмір: %zu)\n", list->size);
}

int main() {
    DblLinkedList *list = createDblLinkedList();
    pushBack(list, "1");
    pushBack(list, "2");
    pushBack(list, "3");

    printf("Початковий список: ");
    printDblLinkedList(list);


    char *deletedValue = popFront(list);
    printf("Видалено перший елемент: %s ", deletedValue);
    printDblLinkedList(list);

    pushBack(list, "4 (новий)");
    printf("Після додавання елемента в кінець: ");
    printDblLinkedList(list);

    deleteDblLinkedList(&list);

    return 0;
}
