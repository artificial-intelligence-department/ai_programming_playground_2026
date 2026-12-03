/*Задача 1113 - "Знов ті перестановки" 
Максімко Павло - СШІ-13*/
 
#include <iostream>
 
using namespace std;
 
struct StackNode
{
    int key;
    StackNode *next;
};
 
struct Stack
{
    int size;
    StackNode *top;
};
 
Stack *createStack();
void push(Stack *st, int key);
void pop(Stack *st);
bool isEmpty(Stack *st);
void deleteStack(Stack *&st);
int *nearestSmallerLeft(int *p, int n);
int *nearestSmallerRight(int *p, int n);
 
int main()
{
    int n;
    cin >> n;
    int *p = new int[n + 1];
    for(int i = 1; i <= n; i++)
    {
        cin >> p[i];
    }
 
    int *L = nearestSmallerLeft(p, n);
    int *R = nearestSmallerRight(p, n);
 
    //У кожній парі рівно один менший кінець s, інший кінець - будь-де строго між L[s] і R[s]
    long long k = 0;
    for(int s = 1; s <= n; s++)
    {
        k += (s - L[s] - 1) + (R[s] - s - 1);
    }
    cout << k << endl;
 
    delete[] p;
    delete[] L;
    delete[] R;
    return 0;
}
 
Stack *createStack()
{
    Stack *st = new Stack;
    st->size = 0;
    st->top = nullptr;
    return st;
}
 
void push(Stack *st, int key)
{
    StackNode *node = new StackNode;
    node->key = key;
    node->next = st->top;
    st->top = node;
    st->size++;
    return;
}
 
void pop(Stack *st)
{
    if(st->top == nullptr) return;
    StackNode *old = st->top;
    st->top = old->next;
    delete old;
    st->size--;
    return;
}
 
bool isEmpty(Stack *st)
{
    return st->top == nullptr;
}
 
void deleteStack(Stack *&st)
{
    if(st == nullptr) return;
    while(!isEmpty(st))
    {
        pop(st);
    }
    delete st;
    st = nullptr;
    return;
}
 
int *nearestSmallerLeft(int *p, int n)
{
    int *L = new int[n + 1];
    Stack *st = createStack();
    for(int i = 1; i <= n; i++)
    {
        while(!isEmpty(st) && p[st->top->key] > p[i]) pop(st);
 
        if(isEmpty(st)) L[i] = 0;
        else L[i] = st->top->key;
 
        push(st, i);
    }
    deleteStack(st);
    return L;
}
 
int *nearestSmallerRight(int *p, int n)
{
    int *R = new int[n + 1];
    Stack *st = createStack();
    for(int i = n; i >= 1; i--)
    {
        while(!isEmpty(st) && p[st->top->key] > p[i]) pop(st);
 
        if(isEmpty(st)) R[i] = n + 1;
        else R[i] = st->top->key;
 
        push(st, i);
    }
    deleteStack(st);
    return R;
}
 