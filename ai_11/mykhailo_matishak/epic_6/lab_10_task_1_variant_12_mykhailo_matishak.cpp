/*Lab 10 - Task 1, варіант 12. Задача: двонаправлений список з ключем char*, знищення елементів з однаковими ключами і додавання елемента після заданого ключа
Автор: Матішак Михайло
Група: ШІ-11*/
#include <iostream>
#include <cstring>
using namespace std;

struct Node {
    char *key;
    Node *prev;
    Node *next;
};

struct List {
    Node *head;
    Node *tail;
    int size;
};

void createList(List &list) {
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

char *copyString(const char *s) {
    char *result = new char[strlen(s) + 1];
    strcpy(result, s);
    return result;
}

void pushBack(List &list, const char *key) {
    Node *p = new Node;
    p->key = copyString(key);
    p->next = nullptr;
    p->prev = list.tail;

    if (list.tail != nullptr) {
        list.tail->next = p;
    } else {
        list.head = p;
    }
    list.tail = p;
    list.size++;
}

void printList(const List &list) {
    if (list.head == nullptr) {
        cout << "Список порожній." << endl;
        return;
    }
    Node *p = list.head;
    while (p != nullptr) {
        cout << p->key << " ";
        p = p->next;
    }
    cout << "(елементів: " << list.size << ")" << endl;
}

Node *findByKey(const List &list, const char *key) {
    Node *p = list.head;
    while (p != nullptr) {
        if (strcmp(p->key, key) == 0) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

void insertAfter(List &list, Node *p, const char *key) {
    Node *q = new Node;
    q->key = copyString(key);
    q->prev = p;
    q->next = p->next;

    if (p->next != nullptr) {
        p->next->prev = q;
    } else {
        list.tail = q;
    }
    p->next = q;
    list.size++;
}

void deleteNode(List &list, Node *p) {
    if (p->prev != nullptr) {
        p->prev->next = p->next;
    } else {
        list.head = p->next;
    }

    if (p->next != nullptr) {
        p->next->prev = p->prev;
    } else {
        list.tail = p->prev;
    }

    delete[] p->key;
    delete p;
    list.size--;
}

void deleteDuplicates(List &list) {
    Node *p = list.head;
    while (p != nullptr) {
        Node *q = p->next;
        while (q != nullptr) {
            Node *nextQ = q->next;
            if (strcmp(p->key, q->key) == 0) {
                deleteNode(list, q);
            }
            q = nextQ;
        }
        p = p->next;
    }
}

void destroyList(List &list) {
    Node *p = list.head;
    while (p != nullptr) {
        Node *next = p->next;
        delete[] p->key;
        delete p;
        p = next;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

int main() {
    List list;
    createList(list);
    printList(list);

    int n;
    cout << "Кількість елементів: ";
    cin >> n;

    char word[100];
    cout << "Введіть " << n << " слів: ";
    for (int i = 0; i < n; i++) {
        cin >> word;
        pushBack(list, word);
    }

    cout << "Сформований список: ";
    printList(list);

    deleteDuplicates(list);
    cout << "Після знищення елементів з однаковими ключами: ";
    printList(list);

    char key[100], newWord[100];
    cout << "Після якого ключа додати елемент: ";
    cin >> key;
    cout << "Новий елемент: ";
    cin >> newWord;

    Node *p = findByKey(list, key);
    if (p == nullptr) {
        cout << "Елемента з ключем " << key << " немає." << endl;
    } else {
        insertAfter(list, p, newWord);
        cout << "Після додавання: ";
        printList(list);
    }

    destroyList(list);
    cout << "Після знищення списку: ";
    printList(list);

    return 0;
}
