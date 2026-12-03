/*
Епік 6. Lab 10, variant 11
Авторка: Софія Ліс
Група: ші-11
*/

#include <cstdio>
#include <cstring>

using namespace std;

struct Node {
    char* key;
    Node* prev;
    Node* next;
};

struct List {
    Node* head;
    Node* tail;
    int size;
};

char* copyStr(const char* s) {
    char* p = new char[strlen(s) + 1];
    strcpy(p, s);
    return p;
}

// Створюю порожній список
List* createList() {
    return new List{nullptr, nullptr, 0};
}

// Додаю елемент в кінець (для початкового формування)
void pushBack(List* l, const char* key) {
    Node* n = new Node{copyStr(key), l->tail, nullptr};
    if (l->tail) {
        l->tail->next = n;
    } 
    else {
        l->head = n;
    }
    l->tail = n;
    l->size++;
}

// Додаю елемент так, щоб він отримав номер pos (нумерація з 1)
bool insertAt(List* l, int pos, const char* key) {
    if (pos < 1 || pos > l->size + 1) return false;
    if (pos == l->size + 1) { pushBack(l, key); return true; }

    Node* cur = l->head; // елемент, який зараз має номер pos
    for (int i = 1; i < pos; i++) cur = cur->next;

    Node* n = new Node{copyStr(key), cur->prev, cur};
    if (cur->prev) cur->prev->next = n; else l->head = n;
    cur->prev = n;
    l->size++;
    return true;
}

// Знищую перший елемент із заданим ключем
bool removeByKey(List* l, const char* key) {
    for (Node* p = l->head; p; p = p->next) {
        if (strcmp(p->key, key) != 0) continue;
        if (p->prev) p->prev->next = p->next; else l->head = p->next;
        if (p->next) p->next->prev = p->prev; else l->tail = p->prev;
        delete[] p->key;
        delete p;
        l->size--;
        return true;
    }
    return false;
}

// Друк списку
void printList(const List* l) {
    if (!l->head) { printf("Список порожній\n"); return; }
    for (Node* p = l->head; p; p = p->next)
        printf("\"%s\"%s", p->key, p->next ? "  " : "\n");
}

// Знищення списку
void destroyList(List*& l) {
    for (Node* p = l->head; p;) {
        Node* next = p->next;
        delete[] p->key;
        delete p;
        p = next;
    }
    delete l;
    l = nullptr;
}

int main() {
    List* list = createList();
    printf("Новий список:\n");
    printList(list);

    const char* init[] = {"apple", "banana", "cherry", "date", "elderberry"};
    for (const char* s : init) pushBack(list, s);
    printf("\nПочатковий список:\n");
    printList(list);

    char key[128];
    int pos;

    printf("\nВведіть ключ елемента для видалення: ");
    if (scanf("%127s", key) == 1) {
        if (removeByKey(list, key)) printf("Елемент видалено.\n");
        else printf("Елемента з ключем \"%s\" немає.\n", key);
        printList(list);
    }

    printf("\nВведіть номер (1..%d) і ключ нового елемента: ", list->size + 1);
    if (scanf("%d %127s", &pos, key) == 2) {
        if (insertAt(list, pos, key)) printf("Елемент додано.\n");
        else printf("Некоректний номер.\n");
        printList(list);
    }

    destroyList(list);
    printf("\nСписок знищено.\n");
    return 0;
}
