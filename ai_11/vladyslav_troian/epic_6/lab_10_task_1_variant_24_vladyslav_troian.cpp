#include <iostream>
#include <cstring>
using namespace std;

struct Node {
    char *data;
    Node *prev;
    Node *next;
};

struct list {
    size_t size;
    Node *head;
    Node *tail;
};

list *createList()
{
    list *curr_list = new list;
    curr_list->size = 0;
    curr_list->head = curr_list->tail = nullptr;
    return curr_list;
}

void cinWord(char *word)
{
    scanf("%s", word);
}

void pushBack(list *curr_list, char *word)
{
    Node *newdata = new Node;
    newdata->data = new char[strlen(word)+1];
    strcpy(newdata->data, word);

    newdata->prev = curr_list->tail;
    newdata->next = nullptr;
    if (curr_list->tail != nullptr){
        curr_list->tail->next = newdata;
    } else {
        curr_list->head = newdata;
    }
    curr_list->tail = newdata;
    curr_list->size++;
}

void pushAround(list *curr_list, int k)
{
    char word[256] = {0};
    cout << "Уведіть елемент n: ";
    cinWord(word);
    Node *key = curr_list->head;
    while (key != nullptr && strcmp(key->data, word) != 0){
        key = key->next;
    }
    if (key == nullptr){
        cout << "Елемент не знайдено!!!" << endl;
        return;
    }

    cout << "Уведіть елементів " << k << ": " << endl;
    for (int i = 0; i < k; i++){
        cinWord(word); 
        Node *newdata = new Node;
        newdata->data = new char[strlen(word)+1];
        strcpy(newdata->data, word);

        newdata->next = key;
        newdata->prev = key->prev;
        if (key->prev != nullptr){
            key->prev->next = newdata;
        } else {
            curr_list->head = newdata;
        }
        key->prev = newdata;
        curr_list->size++;
    }

    cout << "Уведіть елементів " << k << ": " << endl;
    for (int i = 0; i < k; i++){
        cinWord(word); 
        Node *newdata = new Node;
        newdata->data = new char[strlen(word)+1];
        strcpy(newdata->data, word);

        newdata->prev = key;
        newdata->next = key->next;
        if (key->next != nullptr){
            key->next->prev = newdata;
        } else {
            curr_list->tail = newdata;
        }
        key->next = newdata;
        curr_list->size++;
    }
}

void printList(list *curr_list)
{
    if (curr_list->head == nullptr){
        cout << "Список порожній!!!" << endl;
        return;
    }
    
    Node *tmp = curr_list->head;
    while (tmp != nullptr){
        cout << tmp->data << " ";
        tmp = tmp->next;
    }
    cout << endl;
}

void deletelist(list *curr_list)
{
    Node *curr = curr_list->head;
    while (curr != nullptr){
        delete[] curr->data;
        Node *next_node = curr->next;
        delete curr;
        curr = next_node;
    }
    delete curr_list;
}

void deleteNelm(list *curr_list, int k)
{   
    if (curr_list->head == nullptr){
        cout << "Список порожній!!!" << endl;
        return;
    }

    Node *element = curr_list->head;
    for (int i = 0; i < k; i++){
        element = element->next;
    }
    if (element == nullptr){
        cout << "Елемент не знайдено!!!" << endl;
        return;
    }

    if (element->next == nullptr){
        curr_list->tail = element->prev;
    } else {
        element->next->prev = element->prev;
    }
    if (element->prev == nullptr){
        curr_list->head = element->next;
    } else {
        element->prev->next = element->next;
    }

    delete[] element->data;
    delete element;
    curr_list->size--;
    cout << "Елемент видалений" << endl;
}

int main()
{
    int k;
    list *created_list = createList();
    bool leave = false;
    char word[256] = {0};
    do {
        int option;
        cout << "1 < Додати елементи в список" << endl;
        cout << "2 < Додати елементи навколо обраного" << endl;
        cout << "3 < Видалити елемент" << endl;
        cout << "0 < Вийти" << endl;
        cout << "> option: ";
        cin >> option;
        switch (option){
            case 0:
                leave = true;
                break;
            case 1:
                cout << "Кількість нових елементів: ";
                cin >> k;
                for (int i = 0; i < k; i++){
                    cinWord(word);
                    pushBack(created_list, word);
                }
                printList(created_list);
                break;
            case 2:
                cout << "Уведіть кількість нових елементів навколо n елемента: ";
                cin >> k;
                pushAround(created_list, k);
                printList(created_list);
                break;
            case 3:
                cout << "Уведіть номер елемента: ";
                cin >> k;
                deleteNelm(created_list, k);
                printList(created_list);
                break;
        }
    } while(!leave);
    deletelist(created_list);
    return 0;
}