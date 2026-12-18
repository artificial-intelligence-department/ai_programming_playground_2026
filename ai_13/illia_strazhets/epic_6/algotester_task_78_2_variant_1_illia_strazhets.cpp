/*
Algotester Lab 78. Варіант 1. Розв'язок 2 — шаблон класу, без STL.
Автор: Illia Strazhets
Група: AI-13
Завдання: те саме, що в розв'язку 1 (запити insert, erase, size, get, set,
print до двозв'язного списку, індекси з 0), але список написано як шаблон
класу DoublyList<T>, тому він працює з будь-яким типом елементів.

Відмінності від розв'язку 1:
- тип елемента — параметр шаблону T;
- поля закриті (private), працювати зі списком можна лише через методи;
- пам'ять звільняє деструктор, викликати очищення вручну не потрібно;
- вставка будує окремий ланцюжок вузлів і вклеює його за одну дію.
*/
#include <iostream>
#include <cstring>
using namespace std;

template <typename T>
class DoublyList
{
private:
    // Вузол списку, доступний лише всередині класу
    struct Node
    {
        T value;
        Node *prev;
        Node *next;
    };

    Node *head = nullptr;
    Node *tail = nullptr;
    int count = 0;

    // Вузол за індексом (рух від ближчого кінця); nullptr поза межами
    Node *find(int index) const
    {
        if (index < 0 || index >= count)
            return nullptr;

        Node *node;
        if (index < count / 2)
        {
            node = head;
            while (index-- > 0)
                node = node->next;
        }
        else
        {
            node = tail;
            for (int steps = count - 1 - index; steps > 0; steps--)
                node = node->prev;
        }
        return node;
    }

    // З'єднує два сусідні вузли; nullptr означає край списку
    void link(Node *left, Node *right)
    {
        if (left != nullptr)
            left->next = right;
        else
            head = right;

        if (right != nullptr)
            right->prev = left;
        else
            tail = left;
    }

public:
    DoublyList() = default;

    // Копіювання заборонено: дві копії звільняли б ті самі вузли
    DoublyList(const DoublyList &) = delete;
    DoublyList &operator=(const DoublyList &) = delete;

    // Деструктор звільняє всі вузли
    ~DoublyList()
    {
        erase(0, count);
    }

    int size() const
    {
        return count;
    }

    // Вставка n значень із масиву values на позицію index
    void insert(int index, const T *values, int n)
    {
        if (n <= 0)
            return;

        // Окремий ланцюжок first ... last з нових вузлів
        Node *first = new Node{values[0], nullptr, nullptr};
        Node *last = first;
        for (int i = 1; i < n; i++)
        {
            Node *node = new Node{values[i], last, nullptr};
            last->next = node;
            last = node;
        }

        // Вклеюємо його між before і after
        Node *after = find(index);
        Node *before = (after != nullptr) ? after->prev : tail;
        link(before, first);
        link(last, after);
        count += n;
    }

    // Видалення n елементів, починаючи з index
    void erase(int index, int n)
    {
        Node *node = find(index);
        if (node == nullptr || n <= 0)
            return;

        Node *before = node->prev;
        while (node != nullptr && n > 0)
        {
            Node *next = node->next;
            delete node;
            node = next;
            count--;
            n--;
        }
        link(before, node); // з'єднати те, що лишилося по боках
    }

    // Читає значення за індексом; false, якщо індекс поза списком
    bool get(int index, T &value) const
    {
        Node *node = find(index);
        if (node == nullptr)
            return false;
        value = node->value;
        return true;
    }

    // Змінює значення за індексом
    void set(int index, const T &value)
    {
        Node *node = find(index);
        if (node != nullptr)
            node->value = value;
    }

    // Вивід елементів через пробіл; friend дає доступ до закритих полів
    friend ostream &operator<<(ostream &os, const DoublyList &list)
    {
        for (Node *p = list.head; p != nullptr; p = p->next)
        {
            if (p != list.head)
                os << " ";
            os << p->value;
        }
        return os;
    }
};

// Головна функція: зчитує запити й виконує їх над списком цілих чисел
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    DoublyList<int> list;
    int q = 0;
    cin >> q;

    for (int i = 0; i < q; i++)
    {
        char command[16];
        cin.width(sizeof(command)); // не більше 15 символів
        cin >> command;
        if (cin.fail())
            break;

        if (strcmp(command, "insert") == 0)
        {
            int index, n;
            cin >> index >> n;
            if (cin.fail() || n <= 0)
                continue;
            int *values = new int[n];
            for (int j = 0; j < n; j++)
                cin >> values[j];
            list.insert(index, values, n);
            delete[] values;
        }
        else if (strcmp(command, "erase") == 0)
        {
            int index, n;
            cin >> index >> n;
            list.erase(index, n);
        }
        else if (strcmp(command, "size") == 0)
        {
            cout << list.size() << "\n";
        }
        else if (strcmp(command, "get") == 0)
        {
            int index, value;
            cin >> index;
            if (list.get(index, value))
                cout << value << "\n";
        }
        else if (strcmp(command, "set") == 0)
        {
            int index, value;
            cin >> index >> value;
            list.set(index, value);
        }
        else if (strcmp(command, "print") == 0)
        {
            cout << list << "\n";
        }
    }
    return 0; // вузли звільнить деструктор
}
