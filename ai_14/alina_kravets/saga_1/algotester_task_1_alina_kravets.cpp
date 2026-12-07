#include <iostream>

using namespace std;

const int MAX = 100000; //Пункт 4 - цілочисельна константа - максимальна кількість рядків матриці

struct PNode
{
    int pos;
    PNode* next; 
};

struct PStack //Пункт 16 - власна структура даних - для стеку дужок
{
    PNode* top = nullptr; 
};

void push(PStack &st, int pos) //Пункт 13 - параметри та аргументи функції - збереження і отримання позиції відкриваючої дужки
{
    PNode *n = new PNode{pos, st.top};
    st.top = n;
}

int pop(PStack &st)
{
    PNode *t = st.top;
    int x = st.top->pos;
    st.top = st.top->next;
    delete t;
    return x;
}

int main()
{
    int n = 0;  
    string s;
    PStack pars;
    int positions[MAX][2] = {0}; //Пункт 7 - двовимірний масив - позиції закриваючих і відкриваючих дужок 
    int row = 0; 

    cin >> s; 
    for (int i = 0; i < s.length(); i++)
    {
        if (s[i] != '(' && s[i] != ')') continue; //Пункт 11 - оператор continue - не дужки можна пропустити

        if (s[i] == '(') 
        {
            push(pars, i + 1);
            n++;
        }

        if (s[i] == ')') 
        {
            positions[row][0] = pop(pars);
            positions[row][1] = i + 1;
            row++;
        }
    }

    cout << n << endl;
    for (int i = 0; i < row; i++) 
    {
        cout << positions[i][0] << " " << positions[i][1] << endl;
    }

    return 0;
}