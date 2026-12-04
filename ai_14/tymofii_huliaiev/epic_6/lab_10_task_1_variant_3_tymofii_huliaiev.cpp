#include <iostream>

using namespace std;

struct Node
{
    int key;
    Node* next;
};

Node* createList(int n)
{
    Node* head = nullptr;
    Node* tail = nullptr;

    for (int i = 0; i < n; i++)
    {
        int val;
        cin >> val;
        Node* newNode = new Node{val, nullptr};

        if (head == nullptr)
        {
            head = newNode;
            tail = newNode;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }
    }

    return head;
}

void printList(Node* head)
{
    if (head == nullptr)
    {
        cout << "Список порожній.\n";
        return;
    }

    Node* cur = head;
    while (cur != nullptr)
    {
        cout << cur->key;
        if (cur->next != nullptr)
        {
            cout << " -> ";
        }
        cur = cur->next;
    }
    cout << '\n';
}

void eraseElements(Node*& head, int startPos, int k)
{
    if (head == nullptr || startPos < 1 || k <= 0)
    {
        return;
    }

    if (startPos == 1)
    {
        for (int i = 0; i < k && head != nullptr; i++)
        {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        return;
    }

    Node* prev = head;
    for (int i = 1; i < startPos - 1 && prev != nullptr; i++)
    {
        prev = prev->next;
    }

    if (prev == nullptr || prev->next == nullptr)
    {
        return;
    }

    Node* cur = prev->next;
    for (int i = 0; i < k && cur != nullptr; i++)
    {
        Node* nextNode = cur->next;
        delete cur;
        cur = nextNode;
    }
    prev->next = cur;
}

void insertBeforeKey(Node*& head, int targetKey, int newKey)
{
    if (head == nullptr)
    {
        cout << "Список порожній, ключ не знайдено.\n";
        return;
    }

    if (head->key == targetKey)
    {
        head = new Node{newKey, head};
        return;
    }

    Node* cur = head;
    while (cur->next != nullptr && cur->next->key != targetKey)
    {
        cur = cur->next;
    }

    if (cur->next == nullptr)
    {
        cout << "Елемент із ключем " << targetKey << " не знайдено.\n";
        return;
    }

    cur->next = new Node{newKey, cur->next};
}

void destroyList(Node*& head)
{
    while (head != nullptr)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main()
{
    int n;
    cout << "Введіть кількість елементів списку: ";
    cin >> n;

    cout << "Введіть " << n << " цілих чисел: ";
    Node* head = createList(n);

    cout << "Початковий список: ";
    printList(head);

    int pos, k;
    cout << "Введіть номер позиції (початок з 1) та кількість K для видалення: ";
    cin >> pos >> k;
    eraseElements(head, pos, k);

    cout << "Список після видалення: ";
    printList(head);

    int targetKey, newKey;
    cout << "Введіть ключ, перед яким вставити, та значення нового елемента: ";
    cin >> targetKey >> newKey;
    insertBeforeKey(head, targetKey, newKey);

    cout << "Список після додавання: ";
    printList(head);

    destroyList(head);
    cout << "Список після знищення: ";
    printList(head);

    return 0;
}