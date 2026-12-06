// Всеукраїнська олімпіада
#include <iostream>
#include <string>

struct Node // Вимога 16: Використання власної структури даних (Для реалізації стека та його вузлів)
{
    int i;
    Node *next; // Вимога 17: Використання вказівників (Для зв'язування елементів стека в пам'яті)
};

struct Stack
{
    Node *top = nullptr;

    void push(int i)
    {
        Node *node = new Node;
        node->i = i;
        node->next = top;
        top = node;
    }

    int pop()
    {
        if (top == nullptr)
            return 0;

        Node *tmp = top;
        int open_pos = tmp->i;
        top = top->next;
        delete tmp;

        return open_pos;
    }
};

int arr[250000][2];

int main()
{
    int j = 0;
    std::string s;
    std::cin >> s;
    Stack stack;

    for (int i = 0; i < s.length(); i++)
    {
        if (s[i] == '(')
            stack.push(i + 1);
        else if (s[i] == ')')
        {
            int open_pos = stack.pop();
            arr[j][0] = open_pos;
            arr[j++][1] = i + 1;
        }
    }

    std::cout << j << "\n";
    for (int i = 0; i < j; i++)
        std::cout << arr[i][0] << " " << arr[i][1] << "\n";

    return 0;
}