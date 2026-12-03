/*
Назва: Лабораторна 10 варіант 3
Автор: Бичковський Володимир
Група: ШІ-11
*/
#include <iostream>
using namespace std;

struct Node {
    int key;
    Node* next;
};

Node* createList(int n) {
    if (n <= 0) return nullptr;

    Node* head = nullptr;
    Node* tail = nullptr;

    for (int i = 1; i <= n; i++) {
        int value;
        cout << "Введіть ключ для елемента №" << i << ": ";
        cin >> value;

        Node* newNode = new Node;
        newNode->key = value;
        newNode->next = nullptr;

        if (head == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }
    return head;
}

void printList(Node* head) {
    if (head == nullptr) {
        cout << "Список порожній!" << endl;
        return;
    }

    Node* curr = head;
    while (curr != nullptr) {
        cout << curr->key << " -> ";
        curr = curr->next;
    }
    cout << "NULL" << endl;
}

Node* deleteKFromPos(Node* head, int pos, int k) {
    if (head == nullptr) {
        cout << "Список порожній, видаляти нічого." << endl;
        return nullptr;
    }
    if (pos < 1 || k <= 0) {
        cout << "Некоректна позиція або кількість елементів." << endl;
        return head;
    }

    int deletedCount = 0;

    if (pos == 1) {
        while (head != nullptr && deletedCount < k) {
            Node* temp = head;
            head = head->next;
            delete temp;
            deletedCount++;
        }
        cout << "Видалено елементів: " << deletedCount << endl;
        return head;
    }

    Node* prev = head;
    for (int i = 1; i < pos - 1 && prev != nullptr; i++) {
        prev = prev->next;
    }

    if (prev == nullptr || prev->next == nullptr) {
        cout << "Позиція виходить за межі списку." << endl;
        return head;
    }

    while (prev->next != nullptr && deletedCount < k) {
        Node* temp = prev->next;
        prev->next = temp->next;
        delete temp;
        deletedCount++;
    }

    cout << "Видалено елементів: " << deletedCount << endl;
    return head;
}

Node* insertBeforeKey(Node* head, int targetKey, int newKey) {
    if (head == nullptr) {
        cout << "Список порожній, ключ " << targetKey << " не знайдено." << endl;
        return nullptr;
    }

    if (head->key == targetKey) {
        Node* newNode = new Node;
        newNode->key = newKey;
        newNode->next = head;
        cout << "Елемент " << newKey << " додано перед " << targetKey << "." << endl;
        return newNode;
    }

    Node* curr = head;
    while (curr->next != nullptr && curr->next->key != targetKey) {
        curr = curr->next;
    }

    if (curr->next == nullptr) {
        cout << "Елемент із ключем " << targetKey << " не знайдено." << endl;
    } else {
        Node* newNode = new Node;
        newNode->key = newKey;
        newNode->next = curr->next;
        curr->next = newNode;
        cout << "Елемент " << newKey << " додано перед " << targetKey << "." << endl;
    }

    return head;
}

Node* destroyList(Node* head) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    cout << "Пам'ять очищено, список знищено." << endl;
    return nullptr;
}

int main() {
    setlocale(LC_ALL, "Ukrainian");

    int n;
    cout << "Введіть кількість елементів списку: ";
    cin >> n;

    Node* list = createList(n);
    cout << "\nСформований список: ";
    printList(list);

    int pos, k;
    cout << "\nВведіть номер початкового елемента для видалення: ";
    cin >> pos;
    cout << "Введіть кількість елементів K для видалення: ";
    cin >> k;

    list = deleteKFromPos(list, pos, k);
    cout << "Список після видалення: ";
    printList(list);

    int targetKey, newKey;
    cout << "\nВведіть ключ елемента, перед яким потрібно вставити новий: ";
    cin >> targetKey;
    cout << "Введіть значення нового ключа: ";
    cin >> newKey;

    list = insertBeforeKey(list, targetKey, newKey);
    cout << "Список після вставки: ";
    printList(list);

    cout << endl;
    list = destroyList(list);
    cout << "Перевірка списку: ";
    printList(list);

    return 0;
}