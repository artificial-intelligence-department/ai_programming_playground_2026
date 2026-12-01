#include <iostream>
using namespace std;

struct point {
    int key;
    point *next;
};

point *make_list(int n) {
    point *first = NULL, *last = NULL;
    for (int i = 1; i <= n; i++) {
        point *p = new point;
        cout << "Елемент " << i << ": ";
        cin >> p->key;
        p->next = nullptr;

        if (first == nullptr)
            first = p;
        else
            last->next = p;
        last = p;
    }
    return first;
}

void print_list(point *first) {
    if (first == nullptr) {
        cout << "Список порожній!" << endl;
        return;
    }
    point *p = first;
    while (p != nullptr) {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

int count_list(point *first) {
    int n = 0;
    while (first != NULL) {
        n++;
        first = first->next;
    }
    return n;
}

// додати k елементів, починаючи з номера pos
void add_k(point *&first, int pos, int k) {
    int n = count_list(first);
    if (pos < 1 || pos > n + 1 || k <= 0) {
        cout << "Додати не вийшло: неправильний номер або К" << endl;
        return;
    }

    point *prev = NULL;
    if (pos > 1) {
        prev = first;
        for (int i = 1; i < pos - 1; i++)
            prev = prev->next;
    }

    for (int i = 1; i <= k; i++) {
        point *p = new point;
        cout << "Новий елемент " << i << ": ";
        cin >> p->key;
        if (prev == NULL) {
            p->next = first;
            first = p;
        } else {
            p->next = prev->next;
            prev->next = p;
        }
        prev = p;
    }
}

// видалити k елементів з pos
void delete_k(point *&first, int pos, int k) {
    int n = count_list(first);
    if (pos < 1 || pos > n || k <= 0) {
        cout << "Видалити не вийшло: неправильний номер або К" << endl;
        return;
    }

    point *prev = NULL;
    point *cur = first;
    for (int i = 1; i < pos; i++) {
        prev = cur;
        cur = cur->next;
    }

    int i = 0;
    while (cur != NULL && i < k) {
        point *tmp = cur;
        cur = cur->next;
        delete tmp;
        i++;
    }

    if (prev == NULL)
        first = cur;
    else
        prev->next = cur;
}

// знищення списку
void delete_list(point *&first) {
    while (first != NULL) {
        point *tmp = first;
        first = first->next;
        delete tmp;
    }
}

int main() {
    int n, pos, k;
    point *list;

    cout << "Скільки елементів у списку: ";
    cin >> n;
    list = make_list(n);
    cout << "Список: ";
    print_list(list);

    cout << "\nВидалення. З якого номера: ";
    cin >> pos;
    cout << "Скільки елементів (K): ";
    cin >> k;
    delete_k(list, pos, k);
    cout << "Після видалення: ";
    print_list(list);

    cout << "\nДодавання. З якого номера: ";
    cin >> pos;
    cout << "Скільки елементів (K): ";
    cin >> k;
    add_k(list, pos, k);
    cout << "Після додавання: ";
    print_list(list);

    delete_list(list);
    cout << "\nПісля знищення: ";
    print_list(list);

    return 0;
}