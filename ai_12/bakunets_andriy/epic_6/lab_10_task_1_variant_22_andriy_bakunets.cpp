#include <iostream>
#include <cstring>

using namespace std;

struct Node {
    char* data;
    Node* next;
    Node* prev;
};

struct DblList {
    int size;
    Node* head;
    Node* tail;
};

DblList* createList() {
    DblList* list = new DblList;
    list->size = 0;
    list->head = nullptr;
    list->tail = nullptr;
    return list;
    }

char* copystr(const char* copy) {
    char* p = new char[strlen(copy) + 1];
    strcpy(p, copy);
    return p;
}

void pushback(DblList* list, const char* value) {
    Node* temp = new Node;
    temp->data = copystr(value);
    temp->next = nullptr;
    temp->prev = list->tail;
    if (list->tail != nullptr) {
        list->tail->next = temp;
    }
    list->tail = temp;
    if (list->head == nullptr) {
        list->head = temp;
    }
    list->size++;
}

Node* find(DblList* list, const char* key) {
    Node* p = list->head;
    while (p != nullptr && strcmp(p->data, key) != 0) {
        p = p->next;
    }
    return p;
}

bool deletekey(DblList* list, const char* key) {
    Node* p = find(list, key);
    if (p == nullptr) {
        return false;
    }
    if (p->prev != nullptr) {
        p->prev->next = p->next;
    }
    else {
        list->head = p->next;    
    }
    if (p->next != nullptr) {
        p->next->prev = p->prev;
    }
    else {
        list->tail = p->prev;    
    }
    delete[] p->data;
    delete p;
    p = nullptr;
    list->size--;
    return true;
}

void insertbefore (DblList* list, Node* target, const char* value) {
    Node* inserted = new Node;
    inserted->data = copystr(value);
    inserted->next = target;
    inserted->prev = target->prev;
    if (target->prev != nullptr) {
        target->prev->next = inserted;
    }
    else {
        list->head = inserted;    
    }
    target->prev = inserted;
    list->size++;
}

void print(DblList* list) {
    if (list->size == 0 || list->head == nullptr) {
        cout << "Список пустий" << endl;
        return;
    }
    for (Node* p = list->head; p != nullptr; p = p->next) {
        cout << p->data;
         if (p->next != nullptr) {
            cout << " <-> ";
        }
    }
    cout << endl;
}

void freeList(DblList*& list) {
    Node* p = list->head;
    while (p != nullptr) {
        Node* temp = p;
        p = p->next;
        delete[] temp->data;
        delete temp;
    }
    delete list;
    list = nullptr;
}

int main() {
    DblList* list = createList();

    char word[100];

    int n, k; // де n - початкова кільк. ел., а k - кількість нових

    print(list);
    cout << endl;

    cout << "Введіть кількість елементів списку (n): ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "Введіть елемент " << i + 1 << ": ";
        cin >> word;
        pushback(list, word);
    }
    cout << "Ваш список:" << endl;
    print(list);
    cout << endl;

    cout << "Введіть ключ елемента, який треба видалити: ";
    cin >> word;
    if (deletekey(list, word)) {
        cout << "Ключ видалено. Список тепер:" << endl;
        print(list);
    }
    else {
        cout << "Ключ не знайдено" << endl;
    }

    cout << "Введіть ключ елемента, перед яким додати нові: ";
    cin >> word;
    Node* target = find(list, word);
    if (target != nullptr) {
        cout << "Введіть кількість нових елементів (k): ";
        cin >> k;
        for (int i = 0; i < k; i++) {
            cout << "Введіть новий елемент " << i + 1 << ": ";
            cin >> word;
            insertbefore(list, target, word);
        }
        cout << "Список після додавання:" << endl;
        print(list);
    }
    else {
        cout << "Ключ не знайдено" << endl;
    }

    freeList(list);

    return 0;
}