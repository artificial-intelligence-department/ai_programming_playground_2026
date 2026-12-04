/*
    Задача: Алготестер 10 лаба варіант 5
    Автор: Лисенко Катерина
    Група: ШІ-12
*/
#include <iostream>

using namespace std;

// Структура вузла однонаправленого списку
struct Node {
    int key;
    Node* next;
};

// 1. Функція для створення однонаправленого списку з n елементів
Node* createList(int n) {
    if (n <= 0) return nullptr;

    Node* head = nullptr;
    Node* tail = nullptr;

    for (int i = 1; i <= n; i++) {
        Node* newNode = new Node;
        cout << "Введіть значення (ключ) " << i << "-го елемента: ";
        cin >> newNode->key;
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

// 2. Функція для друку списку
void printList(Node* head) {
    if (head == nullptr) {
        cout << "Список порожній!\n";
        return;
    }

    Node* curr = head;
    cout << "Список: ";
    while (curr != nullptr) {
        cout << curr->key << " ";
        curr = curr->next;
    }
    cout << "\n";
}

// 3. Знищення K елементів, починаючи із заданого номера pos (нумерація з 1)
Node* deleteKElements(Node* head, int pos, int k) {
    if (head == nullptr || k <= 0 || pos < 1) {
        cout << "Некоректні параметри або список порожній.\n";
        return head;
    }

    // Якщо видалення починається з 1-го елемента (голови списку)
    if (pos == 1) {
        for (int i = 0; i < k && head != nullptr; i++) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        return head;
    }

    // Шукаємо вузол, що стоїть перед позицією pos (тобто (pos - 1)-й вузол)
    Node* prev = head;
    for (int i = 1; i < pos - 1 && prev != nullptr; i++) {
        prev = prev->next;
    }

    if (prev == nullptr || prev->next == nullptr) {
        cout << "Елемента з таким номером не існує.\n";
        return head;
    }

    // Видаляємо до K елементів після prev
    Node* curr = prev->next;
    for (int i = 0; i < k && curr != nullptr; i++) {
        Node* temp = curr;
        curr = curr->next;
        delete temp;
    }
    prev->next = curr; // Зшиваємо список

    return head;
}

// 4. Додавання K елементів, починаючи із заданого номера pos (нумерація з 1)
Node* insertKElements(Node* head, int pos, int k) {
    if (k <= 0 || pos < 1) {
        cout << "Некоректні параметри для вставки.\n";
        return head;
    }

    // Якщо вставка починається з 1-ї позиції (на початок списку)
    if (pos == 1) {
        Node* subHead = nullptr;
        Node* subTail = nullptr;

        for (int i = 1; i <= k; i++) {
            Node* newNode = new Node;
            cout << "Введіть значення нового " << i << "-го елемента: ";
            cin >> newNode->key;
            newNode->next = nullptr;

            if (subHead == nullptr) {
                subHead = subTail = newNode;
            } else {
                subTail->next = newNode;
                subTail = newNode;
            }
        }
        subTail->next = head;
        return subHead;
    }

    // Шукаємо (pos - 1)-й вузол, після якого будемо вставляти нові елементи
    Node* prev = head;
    for (int i = 1; i < pos - 1 && prev != nullptr; i++) {
        prev = prev->next;
    }

    if (prev == nullptr) {
        cout << "Позиція виходить за межі списку.\n";
        return head;
    }

    // Вставляємо K елементів послідовно після prev
    for (int i = 1; i <= k; i++) {
        Node* newNode = new Node;
        cout << "Введіть значення нового " << i << "-го елемента: ";
        cin >> newNode->key;

        newNode->next = prev->next;
        prev->next = newNode;
        prev = newNode; // Зсуваємо prev, щоб наступний елемент ставав після щойно доданого
    }

    return head;
}

// 5. Знищення всього списку
void destroyList(Node*& head) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    cout << "Список повністю знищено.\n";
}

int main() {
    setlocale(LC_ALL, "");

    int n;
    cout << "Введіть початкову кількість елементів списку: ";
    cin >> n;

    Node* head = createList(n);
    printList(head);

    // Видалення K елементів із заданого номера
    int delPos, delK;
    cout << "\n--- Видалення елементів ---\n";
    cout << "Введіть номер позиції, з якої почати видалення (з 1): ";
    cin >> delPos;
    cout << "Введіть кількість елементів K для видалення: ";
    cin >> delK;

    head = deleteKElements(head, delPos, delK);
    printList(head);

    // Додавання K елементів із заданого номера
    int insPos, insK;
    cout << "\n--- Додавання елементів ---\n";
    cout << "Введіть номер позиції, з якої почати додавання (з 1): ";
    cin >> insPos;
    cout << "Введіть кількість елементів K для додавання: ";
    cin >> insK;

    head = insertKElements(head, insPos, insK);
    printList(head);

    // Повне очищення пам'яті
    cout << "\n--- Завершення роботи ---\n";
    destroyList(head);
    printList(head); // Перевірка, що список порожній

    return 0;
}