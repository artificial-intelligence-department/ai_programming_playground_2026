/*Лабораторна 10 задача 1 варіант 10
Максімко Павло - СШІ-13*/
 
#include <iostream>
#include <cctype>
#include <climits>
 
using namespace std;
 
//Оголошуємо константи максимум і мінімум для кількості елементів списку
const int N_MAX = 1000;
const int N_MIN = 0;
 
//Вузол двонаправленого списку: ключ + вказівники на попередній і наступний вузли
struct Node
{
    int key;
    Node *prev;
    Node *next;
};
 
//Сам список зберігає розмір і вказівники на перший та останній вузли
struct DoubleList
{
    int size;
    Node *head;
    Node *tail;
};
 
bool readInt(int &number, int MAX, int MIN);
DoubleList *createList();
void pushBack(DoubleList *list, int key);
Node *getNode(DoubleList *list, int position);
void insertAt(DoubleList *list, int position, int key);
void deleteFromEnd(DoubleList *list, int k);
void printList(DoubleList *list);
void deleteList(DoubleList *&list);
 
int main()
{
    //1. Створення списку
    DoubleList *list = createList();
    cout << "Створено порожній список: ";
    printList(list);
 
    int n;
    cout << "Введіть кількість елементів списку: ";
    if(!readInt(n, N_MAX, N_MIN))
    {
        cout << "Помилка: Кількість елементів повинна бути цілим числом від " << N_MIN << " до " << N_MAX << "!" << endl;
        deleteList(list);
        return 1;
    }
 
    if(n > 0) cout << "Введіть " << n << " елементів: ";
    for(int i = 0; i < n; i++)
    {
        int key;
        if(!readInt(key, INT_MAX, INT_MIN))
        {
            cout << "Помилка: Елемент повинен бути цілим числом!" << endl;
            deleteList(list);
            return 1;
        }
        pushBack(list, key);
    }
    cout << "Сформований список: ";
    printList(list);
 
    //2. Додавання елемента із заданим номером (номери починаються з 1)
    int position, key;
    cout << "Введіть номер, на який додати елемент (від 1 до " << list->size + 1 << "): ";
    if(!readInt(position, list->size + 1, 1))
    {
        cout << "Помилка: Номер повинен бути цілим числом від 1 до " << list->size + 1 << "!" << endl;
        deleteList(list);
        return 1;
    }
    cout << "Введіть значення нового елемента: ";
    if(!readInt(key, INT_MAX, INT_MIN))
    {
        cout << "Помилка: Елемент повинен бути цілим числом!" << endl;
        deleteList(list);
        return 1;
    }
    insertAt(list, position, key);
    cout << "Список після додавання елемента " << key << " на позицію " << position << ": ";
    printList(list);
 
    //3. Знищення K елементів з кінця списку
    int k;
    cout << "Введіть кількість елементів K, які треба знищити з кінця (від 0 до " << list->size << "): ";
    if(!readInt(k, list->size, 0))
    {
        cout << "Помилка: K повинне бути цілим числом від 0 до " << list->size << "!" << endl;
        deleteList(list);
        return 1;
    }
    deleteFromEnd(list, k);
    cout << "Список після знищення " << k << " елементів з кінця: ";
    printList(list);
 
    //4. Знищення всього списку
    deleteList(list);
    cout << "Список знищено." << endl;
    return 0;
}
 
//Зчитує ціле число через cin і перевіряє, що воно в межах [MIN; MAX] і після нього немає "сміття" (наприклад 12abc)
bool readInt(int &number, int MAX, int MIN)
{
    //Зчитуємо в long long, щоб число, більше за int, не переповнило змінну, а дало помилку діапазону
    long long value;
    cin >> value;
    if(cin.fail() || (cin.peek() != EOF && !isspace(cin.peek()))) return false;
    if(value > MAX || value < MIN) return false;
    number = (int)value;
    return true;
}
 
//Створює порожній список у динамічній пам'яті
DoubleList *createList()
{
    DoubleList *list = new DoubleList;
    list->size = 0;
    list->head = nullptr;
    list->tail = nullptr;
    return list;
}
 
//Додає елемент у кінець списку за O(1), бо ми зберігаємо вказівник на хвіст
void pushBack(DoubleList *list, int key)
{
    Node *node = new Node;
    node->key = key;
    node->next = nullptr;
    node->prev = list->tail;
 
    if(list->tail) list->tail->next = node;
    else list->head = node; //список був порожній, тому новий вузол - це і голова
 
    list->tail = node;
    list->size++;
}
 
//Повертає вказівник на вузол з номером position (від 1), або nullptr якщо такого немає
Node *getNode(DoubleList *list, int position)
{
    if(position < 1 || position > list->size) return nullptr;
    Node *current = list->head;
    for(int i = 1; i < position; i++)
    {
        current = current->next;
    }
    return current;
}
 
//Додає елемент так, щоб він став елементом з номером position (1..size+1)
void insertAt(DoubleList *list, int position, int key)
{
    //Позиція одразу після останнього елемента - це просто додавання в кінець
    if(position == list->size + 1)
    {
        pushBack(list, key);
        return;
    }
 
    //Інакше новий вузол стає перед вузлом, який зараз стоїть на цій позиції
    Node *current = getNode(list, position);
    if(!current) return;
 
    Node *node = new Node;
    node->key = key;
    node->next = current;
    node->prev = current->prev;
 
    if(current->prev) current->prev->next = node;
    else list->head = node; //вставляємо на 1 позицію, тому змінюється голова
 
    current->prev = node;
    list->size++;
}
 
//Знищує K елементів з кінця списку, рухаючись від хвоста назад за допомогою prev
void deleteFromEnd(DoubleList *list, int k)
{
    for(int i = 0; i < k && list->tail != nullptr; i++)
    {
        Node *last = list->tail;
        list->tail = last->prev;
 
        if(list->tail) list->tail->next = nullptr;
        else list->head = nullptr; //видалили останній вузол, список став порожнім
 
        delete last;
        list->size--;
    }
}
 
//Друкує список від голови до хвоста, або повідомлення, якщо він порожній
void printList(DoubleList *list)
{
    if(!list || !list->head)
    {
        cout << "Список порожній!" << endl;
        return;
    }
    Node *current = list->head;
    while(current != nullptr)
    {
        cout << current->key << " ";
        current = current->next;
    }
    cout << endl << "Розмір: " << list->size << endl;
}
 
//Звільняє пам'ять усіх вузлів і самого списку, вказівник обнуляємо, щоб не лишився "висячим"
void deleteList(DoubleList *&list)
{
    if(list == nullptr) return;
    Node *current = list->head;
    while(current != nullptr)
    {
        Node *next = current->next;
        delete current;
        current = next;
    }
    delete list;
    list = nullptr;
}
 