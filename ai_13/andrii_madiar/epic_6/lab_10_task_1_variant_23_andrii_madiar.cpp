#include <iostream>
#include <cstring>
using namespace std;
const int maxLen = 64;
struct Node{
    char *key;
    Node* prev;
    Node* next;
};
struct List{
    Node* head;
    Node* tail;
    int size;
};
void emptyList(List &list){
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}
Node *makeNode(const char *key){//для ств вузл
    Node *newNode = new Node;
    newNode->key = new char[strlen(key)+1];
    strcpy(newNode->key, key);
    newNode->prev = nullptr;
    newNode->next = nullptr;
    return newNode;
}
bool readNum(const char *text, int min, int max, int &val){//перевірка чисел
    cout << text;
    if(!(cin >> val)){
        cin.clear();
        cin.ignore(10000, '\n');
        return false;
    }
    cin.ignore(10000, '\n');
    return val >= min && val <= max;
}
bool readKey(const char *prompt, char *buf){//перевірка ключа
    cout << prompt;
    cin.getline(buf, maxLen);
    if(cin.fail()){
        cin.clear();
        cin.ignore(10000, '\n');
        return false;
    }
    return buf[0] != '\0';
}
bool insertAt(List &list, int pos, const char *key){//ф-ція для вставки
    if(pos < 1 || pos > list.size+1)return false;
    Node *newNode = makeNode(key);
    if(pos == 1){//вставка на початок
        if(list.head == nullptr){
            list.head = list.tail = newNode;
        }else{
            newNode->next = list.head;
            list.head->prev = newNode;
            list.head = newNode;
        }
    } 
    else if(pos == list.size+1){//в кінець
        list.tail->next = newNode;
        newNode->prev = list.tail;
        list.tail = newNode;
    }else{//десь між
        Node *curr = list.head;
        for(int i = 1; i < pos - 1; i++)curr = curr->next;
        newNode->next = curr->next;
        newNode->prev = curr;
        curr->next->prev = newNode;
        curr->next = newNode;
    }
    list.size++;
    return true;
}
void deleteList(List &list){//видалити
    Node *curr = list.head;
    while(curr != nullptr){
        Node *nextNode = curr->next;
        delete[] curr->key;
        delete curr;
        curr = nextNode;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}
void createList(List &list){//створити
    deleteList(list);
    int n=0;
    while(!readNum("Введіть кількість елементів: ", 0, 1000, n))cout<<"Помилка,введіть ціле між 0 і 1000\n";
    for(int i = 0; i<n; i++){
        char key[maxLen];
        cout << "Елемент " << i+1 << ": ";
        while(!readKey("Введіть ключ: ", key))cout << "Помилка, довжина ключа має бути від 1 до " << maxLen-1 <<endl;
        insertAt(list, list.size + 1, key);
    }
    cout << "Список сформовано\n";
}
bool removeNode(List &list, const char *destKey){//для видалення за ключем
    Node *curr = list.head;
    while(curr != nullptr){
        if(strcmp(curr->key, destKey) == 0){
            if(curr->prev){
                curr->prev->next = curr->next;
            }else{
                list.head = curr->next;
            }
            if(curr->next){
                curr->next->prev = curr->prev;
            }else{
                list.tail = curr->prev;
            }
            list.size--;
            delete curr;
            return true;
        }
        curr = curr->next;
    }
    return false;
}
void printList(const List &list){
    if(!list.head){
        cout << "Список пустий\n";
        return;
    }
    cout << "Список (" << list.size << "): ";
    for(const Node *p = list.head; p != nullptr; p = p -> next){
        cout << p -> key;
        if(p -> next != nullptr)cout << " <-> ";
    }
    cout << "\n";
}
int main(){
    List list;
    emptyList(list);
    int choice = -1;
    while(choice!=0){
        cout << "1.Створити список\n2.Додати елемент за номером\n3.Знищити елемент за ключем\n4.Надрукувати список\n5.Знищити список\n0.Вихід\n";
        if(!readNum("Вибір за вами: ", 0, 5, choice)){
            cout << "Помилка: введіть число від 0 до 5.\n";
            choice = -1;
            continue;
        }
        switch(choice){
            case 1:{
            createList(list);
            printList(list);
            break;
        }
            case 2:{
            int pos;
            cout << "Доступні позиції для вставки: від 1 до " << list.size + 1 << ".\n";
            if(!readNum("Введіть номер позиції: ", 1, list.size + 1, pos)){
                cout << "Помилка: некоректний номер позиції.\n";
                break;
            }
            char key[maxLen];
            if(!readKey("Введіть ключ нового елемента: ", key)){
                cout << "Помилка: некоректний ключ.\n";
                break;
            }
            if(insertAt(list, pos, key)){
                cout << "Елемент додано.\n";
                printList(list);
            }
            break;
        }
            case 3:{
            if(list.head == nullptr){
                cout << "Список порожній, нічого видаляти.\n";
                 break;
            }
            char key[maxLen];
            if(!readKey("Введіть ключ елемента щоб видалити: ", key)){
                cout << "Помилка: некоректний ключ.\n";
                break;
            }
            if(removeNode(list, key)){
                cout << "Елемент із ключем \"" << key << "\" знищено.\n";
                printList(list);
                }else cout << "Елемент із таким ключем не знайдено.\n";
            break;
        }
        case 4:{
            printList(list);
            break;
        }
        case 5:{
            deleteList(list);
            cout << "Список знищено, пам'ять звільнено.\n";
            break;
        }
        case 0:{
            deleteList(list);
            break;
        }
        }
    }
    return 0;
}