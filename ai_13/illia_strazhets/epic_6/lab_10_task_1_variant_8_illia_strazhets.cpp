/*
Лабораторна робота №10. Варіант 8.
Автор: Illia Strazhets
Група: AI-13
Завдання: записи в лінійному списку містять ключове поле типу int.
Сформувати двонаправлений список. Знищити з нього елемент після елемента
із заданим номером, додати К елементів у початок списку.
Елементи нумеруються з 1.
*/
#include <iostream>
using namespace std;

const int MAX_COUNT = 100; // найбільша кількість елементів за один ввід

// Вузол двозв'язного списку: ключ і адреси сусідів
struct Node
{
    int key;
    Node *prev;
    Node *next;
};

// Двозв'язний список: адреси першого й останнього вузлів та розмір
struct DoublyList
{
    Node *head;
    Node *tail;
    int size;
};

// Створення порожнього списку
DoublyList createList()
{
    DoublyList list = {nullptr, nullptr, 0};
    return list;
}

// Додавання елемента в кінець списку
void pushBack(DoublyList &list, int key)
{
    Node *node = new Node{key, list.tail, nullptr};
    if (list.tail != nullptr)
        list.tail->next = node;
    else
        list.head = node; // список був порожній
    list.tail = node;
    list.size++;
}

// Додавання елемента в початок списку
void pushFront(DoublyList &list, int key)
{
    Node *node = new Node{key, nullptr, list.head};
    if (list.head != nullptr)
        list.head->prev = node;
    else
        list.tail = node; // список був порожній
    list.head = node;
    list.size++;
}

// Пошук вузла за номером (з 1); nullptr, якщо такого номера немає
Node *getByNumber(const DoublyList &list, int number)
{
    if (number < 1)
        return nullptr;
    Node *node = list.head;
    for (int i = 1; i < number && node != nullptr; i++)
        node = node->next;
    return node;
}

// Знищення елемента, що стоїть ПІСЛЯ елемента із заданим номером.
// Повертає false, якщо такого номера немає або після нього нічого немає.
bool removeAfter(DoublyList &list, int number)
{
    Node *node = getByNumber(list, number);
    if (node == nullptr || node->next == nullptr)
        return false;

    Node *victim = node->next;
    node->next = victim->next; // обходимо вузол у прямому напрямку
    if (victim->next != nullptr)
        victim->next->prev = node; // і у зворотному
    else
        list.tail = node; // знищуємо останній вузол
    delete victim;
    list.size--;
    return true;
}

// Друк списку від голови до хвоста і від хвоста до голови.
// Другий рядок показує, що зв'язки prev теж правильні.
void printList(const DoublyList &list)
{
    if (list.head == nullptr)
    {
        cout << "Список порожній." << endl;
        return;
    }
    cout << "Список (" << list.size << "):";
    for (Node *p = list.head; p != nullptr; p = p->next)
        cout << " " << p->key;
    cout << endl
         << "У зворотному порядку:";
    for (Node *p = list.tail; p != nullptr; p = p->prev)
        cout << " " << p->key;
    cout << endl;
}

// Знищення списку: звільняє всі вузли
void destroyList(DoublyList &list)
{
    while (list.head != nullptr)
    {
        Node *next = list.head->next; // запам'ятати, поки вузол ще існує
        delete list.head;
        list.head = next;
    }
    list.tail = nullptr;
    list.size = 0;
}

// Зчитування цілого числа з проміжку [min, max]; запит повторюється, доки
// ввід не стане коректним. Повертає false, якщо ввід закінчився.
bool readNumber(const char *prompt, int &value, int min, int max)
{
    while (true)
    {
        cout << prompt;
        cin >> value;
        if (cin.eof() && cin.fail())
            return false;
        if (!cin.fail() && value >= min && value <= max)
            return true;

        cout << "Помилка: введіть ціле число від " << min << " до " << max << "." << endl;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n'); // викинути некоректний ввід
        }
    }
}

// Головна функція: створення списку, зміни за варіантом, друк і знищення
int main()
{
    const int MAX_KEY = 1000000;
    DoublyList list = createList();
    printList(list);

    int n = 0, number = 0, k = 0, key = 0;
    bool ok = readNumber("Кількість елементів списку: ", n, 0, MAX_COUNT);

    // 1. Формування списку
    for (int i = 0; ok && i < n; i++)
    {
        ok = readNumber("Ключ: ", key, -MAX_KEY, MAX_KEY);
        if (ok)
            pushBack(list, key);
    }
    if (ok)
        printList(list);

    // 2. Знищення елемента після елемента із заданим номером
    if (ok && (ok = readNumber("Номер елемента, після якого знищити: ", number, 1, MAX_COUNT)))
    {
        if (removeAfter(list, number))
            cout << "Елемент №" << number + 1 << " знищено." << endl;
        else
            cout << "Після елемента №" << number << " немає що знищувати." << endl;
        printList(list);
    }

    // 3. Додавання K елементів у початок: останній введений стане першим
    if (ok && (ok = readNumber("Скільки елементів додати в початок (K): ", k, 0, MAX_COUNT)))
    {
        for (int i = 0; ok && i < k; i++)
        {
            ok = readNumber("Ключ: ", key, -MAX_KEY, MAX_KEY);
            if (ok)
                pushFront(list, key);
        }
        printList(list);
    }

    // 4. Знищення списку
    destroyList(list);
    cout << "Список знищено." << endl;
    printList(list);
    return 0;
}
