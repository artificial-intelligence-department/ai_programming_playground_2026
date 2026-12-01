/*
Задача: Спільне у змінного (Algotester)
Виконав: Афанасьєв Олексій (ШІ-14)
*/

#include <iostream>

using namespace std;

int find_nsd(int a, int b)
{
    if(a == 0 || b == 0) return a + b;

    while(b != 0)
    {
        int mod = a % b;
        a = b;
        b = mod;
    }
    return a;
}

struct Node
{
    int key;
    Node* next;
    int prev_nsd;
};

struct Stack
{
    int count;
    Node* top;
    int cur_nsd;
};

bool pop(Stack &stack, int &value)
{
    if(stack.count == 0) return false;
    else
    {
        Node* p = stack.top;
        value = p->key;
        stack.top = p->next;

        stack.count--;
        stack.cur_nsd = p->prev_nsd;

        delete p;
    }

    return true;
}

void push(Stack &stack, int value)
{
    Node* p = new Node{value, stack.top};

    p->prev_nsd = stack.cur_nsd;

    stack.top = p;
    stack.count++;

    stack.cur_nsd = find_nsd(stack.cur_nsd, value);
}

void clear_stack(Stack &stack)
{
    int value;
    while(stack.count != 0) {
        pop(stack, value);
    } 

    stack.top = nullptr;

}


int main()
{

    Stack stack = {0, nullptr};

    int n;
    cin >> n;

    for(int i = 0; i < n; i++)
    {
        char c;
        int value;
        cin >> c;
        
        if(c == '+')
        {
            cin >> value;
            push(stack, value);
        }
        else if(c == '-')
        {
            pop(stack, value);
        }
        else
        {
            cout << stack.cur_nsd;
            cout << endl;
        }
    }

    return 0;
}
