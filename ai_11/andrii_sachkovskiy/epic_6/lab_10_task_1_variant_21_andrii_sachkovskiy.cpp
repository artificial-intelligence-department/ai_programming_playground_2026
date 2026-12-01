/*
 * Задача: lab_10_task_1_variant_21
 * Автор: Сачковський Андрій
 * Група: AI-11
 */
//суть завадння навчитися самому зробити двозв'язний список і керувати ним користвач водить слова потом вибирає слово від якого по бокам 
//відкидуємо інші слова і добалвяємо нові

#include <iostream>
#include <cstring>
using namespace std;

//СТРУКТУРА ДЛЯ ОДНОГО СЛОВА І СПИСКА СЛІВ
struct Node {
    char key[20];
    Node *prev;
    Node *next;
};

struct List {
    Node *start;
    Node *end;
    int size; 
};
//створили список
void createList(List &train){

train.start = nullptr;  
train.end = nullptr; 
train.size = 0;
}
//вивести
void printList(const List &train) {
    if (train.start == nullptr) {
        cout << "Список порожній." << endl;
        return;
    }
    Node *p = train.start;
    while (p != nullptr) {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}
//додати в кінці слово 
void pushBack(List &train, const char word[])
    {
    Node *n = new Node;
    strcpy(n->key, word);
    n->next = nullptr; 
    Node *p = train.end; 
    n->prev = p;

    if (p != nullptr) 
     p->next = n;
    else         
    train.start = n; 
 train.end = n;      
    train.size++;
    }
    //додати в спочатку слово
void  pushFront(List &train, const char word[]){
    Node *n = new Node;
    strcpy(n->key, word);
    n->prev = nullptr; 
    Node *p = train.start;
    n->next = p ;

    if (p != nullptr)
        p->prev = n;          
    else                        
        train.end = n;

    train.start = n;
    train.size++; 
    }
   
//знайти слово
Node *found(const List &train, const char word[]) {
    Node *p = train.start;
    while (p != nullptr) {
        if (strcmp(p->key, word) == 0) {
            return p;
        }
        p = p->next;
    }
    return nullptr;                
}  
//видалити один вагон
void removeNode(List &train, Node *p) {
    Node *left  = p->prev;
    Node *right = p->next;

    if (left != nullptr)
        left->next = right;
    else
        train.start = right;

    if (right != nullptr)
        right->prev = left;
    else
        train.end = left;

    delete p;
    train.size--;
}
void deleteAround(List &train, const char word[]) {
    Node *middle = found(train, word); 

    if (middle == nullptr) {
        cout << "Слово не знайдено." << endl;
        return;
    }
  Node *left  = middle->prev;
    Node *right = middle->next; 

    if (left != nullptr)
        removeNode(train, left); 

    if (right != nullptr) 
        removeNode(train, right);
}

void destroyList(List &train) {
    while (train.start != nullptr) { 
        removeNode(train, train.start); 
    }
}
    int main() {//користовач водить дані 
    List train;
    createList(train);
    printList(train);

    int count = 0;
    cout << "Скільки слів? ";
    cin >> count;

    char word[20];
    for (int i = 0; i < count; i++) {
        cout << "Введіть слово " << i + 1 << ": ";
        cin >> word;
        pushBack(train, word);
    }
    printList(train);
 cout << "Введіть ключ: ";
    cin >> word;
    deleteAround(train, word);
    printList(train);


    int k = 0;
    cout << "Введіть K: ";
    cin >> k;
    for (int i = 0; i < k; i++) {
        cout << "Слово на початок " << i + 1 << ": ";
        cin >> word;
        pushFront(train, word);
    }
    for (int i = 0; i < k; i++) {
        cout << "Слово в кінець " << i + 1 << ": ";
        cin >> word;
        pushBack(train, word);
    }
    printList(train);

    // знищуємо список
    destroyList(train);
    printList(train);         
    return 0;
}