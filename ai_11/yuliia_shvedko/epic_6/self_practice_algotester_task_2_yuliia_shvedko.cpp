#include <iostream>
using namespace std;

int nsd(int a, int b)
{
    while(b != 0)
    {
        int t = b;
        b = a % b;
        a = t;
    }
    return a;
}

int main()
{
    int n;
    cin >> n;

    int arr[1000000];
    int top = -1;

    for(int i = 0; i < n; i++)
    {
        char op;
        cin >> op;

        if(op == '+')
        {
            int x;
            cin >> x;

            if(top == -1)
            {
                top++;
                arr[top] = x;
            }    
            else
            {
                top++;
                arr[top] = nsd(arr[top - 1], x);
            }
        }
        else if(op == '-')
        top--;
        else if(op == '?')
        cout << arr[top] << endl;
    }
    return 0;
}