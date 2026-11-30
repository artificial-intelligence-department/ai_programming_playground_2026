/*
Задача: Lab 10 Task 1 (Variant - 13)
Виконав: Афанасьєв Олексій (ШІ-14)
*/

#include <iostream>
#include <cstring>

using namespace std;

struct DNode
{
    char* key;
    DNode* next;
    DNode* prev;
};

DNode* mkNode(const char* text)
{
    DNode* p = new DNode;

    p->key = new char[strlen(text) + 1];
    strcpy(p->key, text);

    p->next = nullptr;
    p->prev = nullptr;

    return p;
}

void pushBack(DNode*& head, char* text)
{
    DNode* p = mkNode(text);

    if(head == nullptr)
    {
        head = p;
        return;
    }

    DNode* t = head;
    
    while(t->next != nullptr)
    {
        t = t->next;
    }

    t->next = p;
    p->prev = t;
}

DNode* createList(int n)
{
    DNode* head = nullptr;
    char text[100];

    cin.ignore(10000, '\n');

    for(int i = 0; i < n; i++)
    {
        cout << "Елемент " << i + 1 << ": ";
        cin.getline(text, 100);

        pushBack(head, text);
    }

    return head;
}

void printList(DNode* head)
{
    if(head == nullptr)
    {
        cout << "Список пустий!" << endl;
        return;
    }

    while(head != nullptr)
    {
        cout << head->key << " ";
        head = head->next;
    }
    
    cout << endl;
}

void deleteFirstK(DNode*& head, int k)
{
    while(head != nullptr && k > 0)
    {
        DNode* t = head;
        head = head->next;

        if(head != nullptr) head->prev = nullptr;

        delete[] t->key;
        delete t;
        k--;
    }
}

bool insertAfterChar(DNode* head, char c, char* text)
{
    DNode* t = head;

    while(t != nullptr)
    {
        if(t->key[0] == c)
        {
            DNode* p = mkNode(text);

            p->next = t->next;
            p->prev = t;

            if(t->next != nullptr) t->next->prev = p;
            t->next = p;

            return true;
        }

        t = t->next;
    }

    return false;
}

void deleteList(DNode*& head)
{
    while(head != nullptr)
    {
        DNode* t = head;

        head = head->next;

        delete[] t->key;
        delete t;
    }
}

int main()
{
    int n, k;
    char c;
    char text[100];

    cout << "Кількість елементів списку: ";
    cin >> n;

    if(n < 0) return 1;

    DNode* head = createList(n);

    cout << endl;
    cout << "Початковий список: ";
    printList(head);

    cout<<endl;
    cout << "Введіть K: ";
    cin >> k;

    if(k < 0) return 1;

    deleteFirstK(head, k);

    cout << "Після видалення першик К елементів: ";
    printList(head);

    cout << endl;
    cout << "Введіть символ: ";
    cin >> c;

    cout << "Введіть новий елемент: ";
    cin >> text;

    if(!insertAfterChar(head, c, text)) cout << "Не знайдено елемента, що починається на символ " << c << endl;

    cout << "Після вставки: ";
    printList(head);

    deleteList(head);

    cout << endl;
    cout << "Після очистки: ";
    printList(head);


    return 0;
}
