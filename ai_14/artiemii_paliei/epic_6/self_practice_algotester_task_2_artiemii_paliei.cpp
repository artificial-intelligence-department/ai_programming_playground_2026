// Зеник і дерево

#include <iostream>

long long number = 1;

struct Edge;

struct Vertex
{
    long long n;
    long long depth = 0;
    long long subtree_size = 0;
    Edge* head_edge = nullptr;
    Edge* tail_edge = nullptr;

    Vertex()
    {
        n = number++;
    }
};

struct Edge
{
    long long n;
    Edge* next = nullptr;
};

struct Node
{
    int value;
    Node* next;
};

struct Stack
{
    Node* top;

    Stack()
    {
        top = nullptr;
    }

    ~Stack()
    {
        while (!isEmpty())
        {
            pop();
        }
    }

    void push(int value)
    {
        Node* newNode = new Node;
        newNode->value = value;
        newNode->next = top;
        top = newNode;
    }

    int pop()
    {
        Node* temp = top;
        int val = temp->value;
        top = top->next;
        delete temp;
        return val;
    }

    bool isEmpty()
    {
        return top == nullptr;
    }
};

int main()
{
    int n, v1, v2;
    std::cin >> n;

    Vertex* tree = new Vertex[n];

    for (int i = 0; i < n - 1; i++)
    {
        std::cin >> v1 >> v2;

        Edge* e1 = new Edge{v2};
        Edge* e2 = new Edge{v1};

        if (tree[v1 - 1].head_edge == nullptr)
        {
            tree[v1 - 1].head_edge = e1;
            tree[v1 - 1].tail_edge = e1;
        }
        else
        {
            tree[v1 - 1].tail_edge->next = e1;
            tree[v1 - 1].tail_edge = e1;
        }

        if (tree[v2 - 1].head_edge == nullptr)
        {
            tree[v2 - 1].head_edge = e2;
            tree[v2 - 1].tail_edge = e2;
        }
        else
        {
            tree[v2 - 1].tail_edge->next = e2;
            tree[v2 - 1].tail_edge = e2;
        }
    }

    Stack stack;
    int* parent = new int[n];
    int* order = new int[n];

    for (int i = 0; i < n; i++)
        parent[i] = -1;

    int count = 0;
    long long sum_depths = 0;

    stack.push(0);

    while (!stack.isEmpty())
    {
        int v = stack.pop();

        order[count++] = v;

        tree[v].subtree_size = 1;
        sum_depths += tree[v].depth;

        Edge* current = tree[v].head_edge;

        while (current != nullptr)
        {
            int child = current->n - 1;

            if (child != parent[v])
            {
                parent[child] = v;
                tree[child].depth = tree[v].depth + 1;

                stack.push(child);
            }

            current = current->next;
        }
    }

    for (int i = count - 1; i > 0; i--)
    {
        int v = order[i];

        tree[parent[v]].subtree_size += tree[v].subtree_size;
    }

    long long max_gain = 0;

    for (int i = 1; i < n; i++)
    {
        long long gain = tree[i].subtree_size * (tree[i].depth - 1);

        if (gain > max_gain)
            max_gain = gain;
    }

    long long answer = sum_depths - max_gain;

    for (int i = 0; i < n; i++)
    {
        Edge* current = tree[i].head_edge;

        while (current != nullptr)
        {
            Edge* temp = current;
            current = current->next;
            delete temp;
        }
    }

    delete[] parent;
    delete[] order;
    delete[] tree;

    std::cout << answer << std::endl;

    return 0;
}
