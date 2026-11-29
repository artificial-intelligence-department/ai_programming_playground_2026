/*Lab 10 Variant 14
Автор: Сенько Вікторія
Група: ШІ-12 group3*/
#include <iostream>
#include <cstring>
#include <iomanip>
using namespace std;

struct Node {
    char *key;
    Node *next, *prev;
};
struct List {
    int size = 0;
    Node *head = nullptr, *tail = nullptr;
};
List *createList() {
    return new List();
}
void printList(List *list) {
    if (!list || !list->head) {
        cout << "Список порожній." << endl;
        return;
    }
    for (Node *p = list->head; p; p = p->next)
        cout << p->key << " ";
    cout << endl;
}
Node *getNth(List *list, int pos) {
    if (!list || pos < 1 || pos > list->size) return nullptr;
    Node *p = list->head;
    for (int i = 1; i < pos; i++) p=p->next;
    return p;
}
int addOne(List *list, int pos, const char *s) {
    if (!list || pos < 1 || pos > list->size + 1) return 0;
    Node *x = getNth(list, pos);
    Node *n = new Node;
    n->key = new char[strlen(s) + 1];
    strcpy(n->key, s);
    n->next = x;
    if (x) {
        n->prev = x->prev;
    } else {
        n->prev = list->tail;
    }
    if (n->prev) n->prev->next = n; else list->head = n;
    if (x) x->prev = n; else list->tail = n;
    list->size++;
    return 1;
}
int deleteOne(List *list, int pos) {
    Node *x = getNth(list, pos);
    if (!x) return 0;

    if (x->prev) x->prev->next = x->next; 
    else list->head = x->next;

    if (x->next) x->next->prev = x->prev; 
    else list->tail = x->prev;

    delete[] x->key;
    delete x;
    list->size--;
    return 1;
}
void destroyList(List *&list) {
    if (!list) return;
    Node *p = list->head;
    while (p) {
        Node *next = p->next;
        delete[] p->key;
        delete p;
        p = next;
    }
    delete list;
    list = nullptr;
}
int main() {
    List *list = createList();
    cout << "Список одразу після створення: ";
    printList(list);
    int n;
    cout << "Введіть кількість елементів початкового списку: ";
    cin >> n;
    if (n < 0) n = 0;
    for (int i = 0; i < n; i++) {
        char str[100];
        cout << "Елемент " << i + 1 << ": ";
        cin >> setw(100) >> str;
        addOne(list, list->size + 1, str);
    }
    cout << "Початковий список: ";
    printList(list);
    int k;
    cout << "Kількість для видалення: ";
    cin >> k;
    if (k < 0) k = 0;
    if (k > 100) k = 100;
    int nums[100];

    for (int i=0; i<k; i++) cin >> nums[i];

    for (int i = 0; i < k - 1; i++) {
        for (int j = 0; j < k - 1 - i; j++) {
            if (nums[j] < nums[j + 1]) {
                int tmp = nums[j];
                nums[j] = nums[j + 1];
                nums[j + 1] = tmp;
            }
        }
    }
    for (int i = 0; i < k; i++) {
        if (i > 0 && nums[i] == nums[i - 1]) {
            cout << "Номер " << nums[i] << " повторюється, пропускаю" << endl;
        } else if (deleteOne(list, nums[i])) {
            cout << "Видалено №" << nums[i] << ": ";
            printList(list);
        } else {
            cout << "Немає елемента з номером " << nums[i] << endl;
        }
    }
    cout << "Kількість для додавання: ";
    cin >> k;
    if (k < 0) k = 0;
    for (int i = 0; i < k; i++) {
        char str[100];
        int pos;
        cin >> setw(100) >> str >> pos;
        if (addOne(list, pos, str)) {
            cout << "Додано \"" << str << "\" на позицію " << pos << ": ";
            printList(list);
        } else {
            cout << "Неправильна позиція " << pos << endl;
        }
    }
    destroyList(list);
    cout << "Список знищено. Перевірка: ";
    printList(list);
    return 0;
}