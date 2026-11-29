/*
    Задача: Лабораторна робота №10. Варіант №3
    Автор: Гайдук Маргарита
    Група: ШІ-12
*/
#include <iostream>
using namespace std;
struct Node 
{
    int key;
    Node* next;
};
Node* createList()
{
    return nullptr;
}
void addToEnd(Node *&head, int value)
{
    Node* newNode = new Node; 
    newNode ->key = value; 
    newNode -> next = nullptr; 
    if (head == nullptr)
    {
        head = newNode; 
        return;
    }
    Node* current = head;
    while (current ->next != nullptr)
    {
        current = current ->next; 
    }
    current ->next = newNode;
}
void printList(Node* head)
{
    if (head == nullptr)
    {
        cout << "Список порожній" << endl;
        return;
    }
    Node *current = head; 
    while (current != nullptr)
    {
        cout << current ->key << " "; 
        current = current ->next; 
    }
    cout << endl;
}
void deleteK(Node *&head, int start, int K)
{
    if (head == nullptr)
    {
        cout << "Видалення неможливе: список порожній." << endl;
        return;
    }
    if (start < 1 || K < 1)
    {
        cout << "Номер початку та К мають бути не менші за 1." << endl;
        return;
    }
    Node* previous = nullptr;
    Node* current = head;
    int position = 1;
    while (current != nullptr && position < start)
    {
        previous = current; 
        current = current ->next; 
        position++;
    }
    if (current == nullptr)
    {
        cout << "Елемента з номером " << start << " у списку немає. Нічого не видалено." << endl;
        return;
    }
    int deletedCount = 0;
    while (current != nullptr && deletedCount < K)
    {
        Node* toDelete = current; 
        current = current ->next; 
        delete toDelete; 
        deletedCount++;
    }
    if (previous == nullptr)
    {
        head = current; 
    }
    else
    {
        previous ->next = current; 
    }
    cout << "Видалено елементів: " << deletedCount << endl;
}
void addBefore(Node *&head, int key, int value)
{
    Node *newNode = new Node;
    newNode ->key = value;
    if (head == nullptr)
    {
        delete newNode;
        cout << "Список порожній." << endl;
        return;
    }
    if (head ->key == key) 
    {
        newNode ->next = head; 
        head = newNode;
        return;
    }
    Node *current = head;
    while (current ->next != nullptr && current->next->key != key) 
    {
        current = current ->next; 
    }
    if (current-> next == nullptr) 
    {
        delete newNode;
        cout << "Ключ не знайдено." << endl;
        return;
    }
    newNode-> next = current ->next; 
    current -> next = newNode; 
}
void destroyList(Node *&head)
{
    while (head !=nullptr)
    {
        Node* temp = head;
        head = head ->next;
        delete temp;
    }
}
int main() {
    Node *head = createList();
    int n;
    cout << "Кількість елементів: ";
    cin >> n;
    cout << "Елементи списку: ";
    for (int i = 0; i < n; i++)
    {
        int value;
        cin >> value;
        addToEnd(head, value);
    }
    cout << "Список: ";
    printList(head);
    int start, K;
    cout << "З якого номера видаляти і скільки: ";
    cin >> start >> K;
    deleteK(head, start, K);
    cout << "Після видалення: ";
    printList(head);
    int key, value;
    cout << "Ключ і нове значення: ";
    cin >> key >> value;
    addBefore(head, key, value);
    cout << "Після додавання: ";
    printList(head);
    destroyList(head);
    cout << "Після знищення: ";
    printList(head);
    return 0;
}