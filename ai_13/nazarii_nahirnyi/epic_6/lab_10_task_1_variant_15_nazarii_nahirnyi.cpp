#include <iostream>
#include <cstring>
using namespace std;
struct Node {
    char *key;
    Node *previous;
    Node *next;
};
struct List {
    Node *head;
    Node *tail;
    int size;
};
List *createList() {
    List *list = new List;
    list->head = nullptr;
    list->tail = nullptr;
    list->size = 0;
    return list;
}
char *copyText(const char *text) {
    int length = (int)strlen(text);
    char *copy = new char[length + 1];
    strcpy(copy, text);
    return copy;
}
void pushBack(List *list, const char *key) {
    Node *node = new Node;
    node->key = copyText(key);
    node->next = nullptr;
    node->previous = list->tail;
    if (list->tail) list->tail->next = node;
    else list->head = node;
    list->tail = node;
    list->size++;
}
void printList(const List *list) {
    if (!list->head) {
        cout << "Список порожній.\n";
        return;
    }
    Node *node = list->head;
    while (node) {
        cout << node->key;
        if (node->next) cout << " ";
        node = node->next;
    }
    cout << "\n";
}
bool deleteFromEnd(List *list, int count) {
    if (count < 1 || count > list->size) return false;
    for (int index = 0; index < count; index++) {
        Node *node = list->tail;
        list->tail = node->previous;
        if (list->tail) list->tail->next = nullptr;
        else list->head = nullptr;
        delete[] node->key;
        delete node;
        list->size--;
    }
    return true;
}
bool addAfterKey(List *list, const char *key, const char *value) {
    Node *node = list->head;
    while (node && strcmp(node->key, key) != 0) node = node->next;
    if (!node) return false;
    Node *inserted = new Node;
    inserted->key = copyText(value);
    inserted->previous = node;
    inserted->next = node->next;
    if (node->next) node->next->previous = inserted;
    else list->tail = inserted;
    node->next = inserted;
    list->size++;
    return true;
}
void destroyList(List *&list) {
    Node *node = list->head;
    while (node) {
        Node *next = node->next;
        delete[] node->key;
        delete node;
        node = next;
    }
    delete list;
    list = nullptr;
}
bool readLine(char *buffer, int size) {
    if (!cin.getline(buffer, size)) return false;
    int start = 0;
    while (buffer[start] == ' ' || buffer[start] == '\t') start++;
    int length = 0;
    while (buffer[start]) buffer[length++] = buffer[start++];
    buffer[length] = 0;
    while (length > 0 && (buffer[length - 1] == ' ' || buffer[length - 1] == '\t'))
        buffer[--length] = 0;
    return true;
}
bool readInt(const char *prompt, int &value) {
    char line[256];
    cout << prompt;
    if (!readLine(line, 256)) return false;
    if (line[0] < '0' || line[0] > '9') return false;
    int number = 0;
    for (int index = 0; line[index]; index++) {
        if (line[index] < '0' || line[index] > '9') return false;
        number = number * 10 + (line[index] - '0');
    }
    value = number;
    return true;
}
int main() {
    List *list = createList();
    cout << "Порожній список:\n";
    printList(list);
    int count = 0;
    if (!readInt("Кількість елементів: ", count) || count < 1) {
        cout << "Помилка: кількість має бути цілим числом від 1.\n";
        destroyList(list);
        return 0;
    }
    for (int index = 0; index < count; index++) {
        char key[256];
        cout << "Елемент: ";
        if (!readLine(key, 256) || key[0] == 0) {
            cout << "Помилка: ключ не може бути порожнім.\n";
            destroyList(list);
            return 0;
        }
        pushBack(list, key);
    }
    cout << "Список після створення:\n";
    printList(list);
    int removeCount = 0;
    if (!readInt("Скільки елементів знищити з кінця: ", removeCount)) {
        cout << "Помилка: введіть ціле невід'ємне число.\n";
        destroyList(list);
        return 0;
    }
    if (!deleteFromEnd(list, removeCount)) {
        cout << "Помилка: знищити можна від 1 до " << list->size << " елементів.\n";
    }
    cout << "Список після знищення:\n";
    printList(list);
    char key[256];
    char value[256];
    cout << "Ключ, після якого додати: ";
    if (!readLine(key, 256)) {
        destroyList(list);
        return 0;
    }
    cout << "Новий елемент: ";
    if (!readLine(value, 256) || value[0] == 0) {
        cout << "Помилка: ключ не може бути порожнім.\n";
        destroyList(list);
        return 0;
    }
    if (!addAfterKey(list, key, value)) {
        cout << "Помилка: елемент із ключем «" << key << "» не знайдено.\n";
    }
    cout << "Список після додавання:\n";
    printList(list);
    destroyList(list);
    cout << "Список знищено.\n";
    return 0;
}