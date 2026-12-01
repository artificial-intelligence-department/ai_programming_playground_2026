#include <iostream>
#include <stdio.h>

struct Node
{
    int key;
    Node *next = nullptr;
};

struct DbLinkedList
{
    size_t size;
    Node *head;
    Node *tail;
};

DbLinkedList *createList()
{
    int n = 0;
    DbLinkedList *list = new DbLinkedList{0, nullptr, nullptr};

    std::cout << "Введіть кількість елементів: ";
    std::cin >> n;

    std::cout << "Введіть елементи: ";
    for (int i = 1; i <= n; i++)
    {
        Node *ptr = new Node;
        ptr->next = nullptr;
        std::cin >> ptr->key;
        if (i == 1)
        {
            list->head = ptr;
            list->tail = ptr;
        }
        else
        {
            list->tail->next = ptr;
            list->tail = ptr;
        }
    }
    n > 0? list->size = n : list->size = 0;
    return list;
}

void print(DbLinkedList *list)
{
    Node *ptr = list->head;

    if (ptr != nullptr)
    {
        printf("Список містить %zu елементів:\n", list->size);
        for (ptr; ptr != nullptr; ptr = ptr->next)
            printf("%d ", ptr->key);
        printf("\n");
    }
    else
        printf("Список пустий\n");
}

void add(DbLinkedList *list, int k, int v)
{
    Node *ptr = list->head;
    Node *prev = nullptr;

    while (ptr != nullptr)
    {
        if (ptr->key == k)
        {
            Node *tmp = new Node{v, ptr};
            if (prev == nullptr)
                list->head = tmp;
            else
                prev->next = tmp;
            printf("Додано елемент: %d\n", v);
            (list->size)++;
            print(list);
            return;
        }
        prev = ptr;
        ptr = ptr->next;
    }

    printf("Жодного елементу не додано.\n");
}

void remove(DbLinkedList *list, int k)
{
    Node *ptr = list->head;
    Node *prev = nullptr;

    while (ptr != nullptr)
    {
        if (ptr->key == k)
        {
            if (ptr == list->tail)
                list->tail = prev;
            if (prev == nullptr)
                list->head = ptr->next;
            else
                prev->next = ptr->next;
            delete ptr;
            printf("Видалено елемент: %d\n", k);
            (list->size)--;
            print(list);
            return;
        }
        prev = ptr;
        ptr = ptr->next;
    }

    printf("Елемента %d не знайдено\n", k);
}

void clearHeap(DbLinkedList *list)
{
    Node *ptr = list->head;
    Node *tmp = ptr;

    while (tmp != nullptr)
    {
        tmp = ptr->next;
        delete ptr;
        ptr = tmp;
    }

    list->head = nullptr;
    list->tail = nullptr;
    list->size = 0;
    
    delete list;

    printf("Пам’ять очищена, список знищено\n");
}

int main()
{
    DbLinkedList *list = createList();
    add(list, 5, 6);
    add(list, 4, 2);
    add(list, 7, 0);
    remove(list, 5);
    remove(list, 4);
    remove(list, 7);
    print(list);
    clearHeap(list);
    return 0;
}