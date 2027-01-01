#include <iostream>
using namespace std;

bool inputInt(int &value, int min, int max)
{
    if(!(cin >> value))
    {
        cout << "Wrong input" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
        return false;
    }

    if(value < min || value > max)
    {
        cout << "Wrong input" << endl;
        return false;
    }

    return true;

}

int getDay(int a, int b, int M, int &N, int n)
{
    int sum = a + b;
    N++;
    
    if(N > n)
    {
        N = 0;
        return 0;
    }

    if(sum >= M)
    {
        return 0;
    }

    return getDay(b, sum, M, N, n);
}

int main()
{
    int a, b, M, n;

    if(!inputInt(a, 1, 1000)) return 1;
    if(!inputInt(b, 1, 1000)) return 1;
    if(!inputInt(M, 1, 1000)) return 1;
    if(!inputInt(n, 1, 30)) return 1;

    int a_copy = a;
    int b_copy = b;

    int sum;

    if(n == 1)
    {
        sum = a;
    }
    else
    {
        sum = a_copy + b_copy;

        for(int i = 2; i < n; i++)
        {
            int b_new = a_copy + b_copy;
            int a_new = b_copy;

            if(b_new > M) b_new = M;
            
            sum = sum + b_new;

            a_copy = a_new;
            b_copy = b_new;
        }
    }

    cout << b_copy << endl;
    cout << sum << endl;

    int N;

    if(a >= M)
    {
        N = 1;
    }
    else if(b >= M)
    {
        N = 2;
    }
    else
    {
        N = 2;
        getDay(a, b, M, N, n);
    }

    cout << N << endl;
}