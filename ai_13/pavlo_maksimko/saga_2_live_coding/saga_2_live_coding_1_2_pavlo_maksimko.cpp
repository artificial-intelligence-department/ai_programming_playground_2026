#include <iostream>
#include <cctype>

using namespace std;

const int MAX = 1000;
const int MIN = 1;
const int N_MAX = 30;
const int N_MIN = 1;

bool validInt(int &value, int max, int min);
int doseDay(int a, int b, int M, int i, int n);
int sumDoses(int a, int b, int M, int n);
bool dayM(int a, int b, int M, int n);

int main()
{
    int a, b, M, n;
    if(!validInt(a, MAX, MIN) || !validInt(b, MAX, MIN) || !validInt(M, MAX, MIN))
    {
        cout << "Некоректне введення!\n";
        return 1;
    }
    if(!validInt(n, N_MAX, N_MIN))
    {
        cout << "Некоректне введення!\n";
        return 1;
    }

    cout << doseDay(a, b, M, 1, n - 1) << '\n';
    cout << sumDoses(a, b, M, n) << '\n';
    if(!dayM(a, b, M, n)) cout << 0 << '\n';

    return 0;
}

bool validInt(int &value, int max, int min)
{
    long long m;
    cin >> m;
    if(cin.fail() || (cin.eof() && !isspace(cin.peek()))) return false;
    if(m < min || m > max) return false;
    value = (int)m;
    return true;
}

int doseDay(int a, int b, int M, int i, int n)
{
    if(i >= n) return a;
    int m = (((a + b) >= M) ? M : (a + b));
    return doseDay(m, b, M, i + 1, n);
}

int sumDoses(int a, int b, int M, int n)
{
    int sum = a + b;
    for(int i = 2; i < n; i++)
    {
        sum += doseDay(a, b, M, 1, i);
    }
    return sum;
}

bool dayM(int a, int b, int M, int n)
{
    for(int i = 2; i < n; i++)
    {
        if(doseDay(a, b, M, 1, i) == M) 
        {
            cout << i + 1 << '\n';
            return true;
        }
    }
    return false;
}