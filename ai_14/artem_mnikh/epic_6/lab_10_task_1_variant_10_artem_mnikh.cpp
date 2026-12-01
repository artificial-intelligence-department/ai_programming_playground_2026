#include <iostream>
#include <sstream>
#include <string>

using namespace std;

struct Node
{
    Node* previous;
    int value;
    Node* next;
};

struct lst
{
    Node* head = nullptr;
    Node* tail = nullptr;
};

void push(lst& justList, int a)
{
    Node* el = new Node{nullptr, a, nullptr};
    if (justList.head)
    {
        justList.tail->next = el;
        el->previous = justList.tail;
        justList.tail = el;
    }
    else
    {
        justList.head = el;
        justList.tail = el;
    }
}

void pushToIndex(lst& justList, int a, int i)
{
    if (i < 0) return;

    Node* el = new Node{nullptr, a, nullptr};
    if (i == 0)
    {
        el->next = justList.head;
        if (justList.head != nullptr)
        {
            justList.head->previous = el;
        }
        else
        {
            justList.tail = el;
        }
        justList.head = el;
        return;
    }

    int index = 0;
    Node* current = justList.head;
    while (current != nullptr && index < i)
    {
        current = current->next;
        index++;
    }

    if (current == nullptr)
    {
        if (index != i)
        {
            delete el;
            cout << "Неможливо додати елемент: індекс виходить за межі списку.\n";
            return;
        }

        if (justList.tail != nullptr)
        {
            justList.tail->next = el;
            el->previous = justList.tail;
            justList.tail = el;
        }
        else
        {
            justList.head = el;
            justList.tail = el;
        }
        return;
    }

    Node* prevNode = current->previous;

    el->previous = prevNode;
    el->next = current;

    if (prevNode != nullptr)
    {
        prevNode->next = el;
    }
    current->previous = el;
}

void show(lst& justList)
{
    for (Node* temp = justList.head; temp != nullptr; temp = temp->next)
    {
        cout << temp->value << ' ';
    }
}

void deleteLastElement(lst& justList)
{
    if (!justList.tail) return;
    if (justList.head != justList.tail)
    {
        Node* temp = justList.tail->previous;
        delete justList.tail;
        justList.tail = temp;
        justList.tail->next = nullptr;
    }
    else
    {
        delete justList.tail;
        justList.head = nullptr;
        justList.tail = nullptr;
    }
}

void popBackCount(lst& justList, int k)
{
    for (int i = 0; i < k; ++i)
    {
        deleteLastElement(justList);
    }
}

void deleteList(lst& justList)
{
    Node* current = justList.head;
    while (current != nullptr)
    {
        Node* temp1 = current->next;
        delete current;
        current = temp1;
    }
    justList.head = nullptr;
    justList.tail = nullptr;
}

bool isNum(const string& s)
{
    if (s.empty()) return false;
    size_t i = 0;
    if (s[0] == '-' || s[0] == '+')
    {
        if (s.size() == 1) return false;
        i = 1;
    }

    for (; i < s.size(); ++i)
    {
        if (!(s[i] - '0' >= 0 && s[i] - '0' <= 9))
        {
            return false;
        }
    }
    return true;
}

int main()
{
    lst myList;
    string data;
    cout << "Введіть список чисел через пропуск:\n";
    getline(cin, data);
    istringstream iss(data);
    string token;
    while (getline(iss, token, ' '))
    {
        if (!isNum(token))
        {
            deleteList(myList);
            cout << "Введіть лише числа!";
            return 1;
        }
        push(myList, stoi(token));
    }
    int index;
    cout << "\nВведіть індекс нового елемента: ";
    while (!(cin >> index) || index < 0)
    {
        cout << "Введіть число >= 0" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
    }

    cin.clear();
    cin.ignore(10000, '\n');

    int a;
    cout << "Введіть значення нового елемента: ";
    while (!(cin >> a))
    {
        cout << "Введіть число" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
    }

    cin.clear();
    cin.ignore(10000, '\n');

    pushToIndex(myList, a, index);
    cout << "\nСписок після змін:\n";
    show(myList);
    cout << "Введіть кількість елементів для видалення: ";
    while (!(cin >> a))
    {
        cout << "Введіть число >= 0" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
    }
    popBackCount(myList, a);
    cout << "Список після змін:\n{ ";
    show(myList);
    cout << "}";
    deleteList(myList);
}