#include <iostream>
using namespace std;

struct list {
    int key;
    list* next;
};

list* make_list(int n) {
    list* first = nullptr;

    for (int i = n; i > 0; i--) {
        list* p = new list;
        p->key = i;
        p->next = first;
        first = p;
    }

    return first;
}

void print_list(list* first) {
    if (first == nullptr) {
        cout << "Список порожній.\n";
        return;
    }

    list* p = first;
    while (p != nullptr) {
        cout << p->key;
        p = p->next;
        if (p != nullptr) {
            cout << " -> ";
        }
    }
}

void addElement(list*& first, int position, int value) {
    if (position < 1) {
        cout << "Такої позиції для вставки немає.\n";
        return;
    }

    if (position == 1) {
        list* newNode = new list;
        newNode->key = value;
        newNode->next = first;
        first = newNode;
        return;
    }

    list* p = first;
    for (int i = 0; i < position - 2 && p != nullptr; i++) {
        p = p->next;
    }

    if (p == nullptr) {
        cout << "Такої позиції для вставки немає.\n";
        return;
    }

    list* newNode = new list;
    newNode->key = value;
    newNode->next = p->next;
    p->next = newNode;
}

void destroyElement(list*& first, int position) {
    if (first == nullptr || position < 1) {
        cout << "Такої позиції для видалення немає.\n";
        return;
    }

    if (position == 1) {
        list* temp = first;
        first = first->next;
        delete temp;
        return;
    }

    list* p = first;
    for (int i = 0; i < position - 2; i++) {
        if (p->next == nullptr) {
            cout << "Такої позиції для видалення немає.\n";
            return;
        }
        p = p->next;
    }

    if (p->next == nullptr) {
        cout << "Такої позиції для видалення немає.\n";
        return;
    }

    list* toDelete = p->next;
    p->next = toDelete->next;
    delete toDelete;
}

void destroyList(list*& first) {
    while (first != nullptr) {
        destroyElement(first, 1);
    }
}

int main() {
    int n;
    cout << "Введіть кількість елементів: ";
    if (!(cin >> n) || n < 0) {
        cout << "Кількість елементів має бути невід’ємним цілим числом.\n";
        return 1;
    }

    list* first = make_list(n);
    cout << "Початковий список: ";
    print_list(first);

    int position;
    cout << "Введіть позицію для видалення: ";
    if (!(cin >> position)) {
        cout << "Позиція має бути цілим числом.\n";
        destroyList(first);
        return 1;
    }

    destroyElement(first, position);
    cout << "Список після операції видалення: ";
    print_list(first);

    int value;
    cout << "Введіть позицію для вставки та значення нового елемента: ";
    if (!(cin >> position >> value)) {
        cout << "Потрібно ввести два цілих числа.\n";
        destroyList(first);
        return 1;
    }

    addElement(first, position, value);
    cout << "Список після операції вставки: ";
    print_list(first);

    destroyList(first);
    cout << "Після знищення: ";
    print_list(first);

    return 0;
}