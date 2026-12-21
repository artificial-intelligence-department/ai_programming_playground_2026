#include <iostream>
#include <cctype>

using namespace std;

const int N_MAX = 5000;
const int N_MIN = 1;
const int KOP_MAX = 1000000;
const int KOP_MIN = 1; 
const int KOP_FREE = 10000;

bool validInt(int &value, int max, int min);
int minThree(int *purchase, const int &m);

int main()
{
    int n;
    if(!validInt(n, N_MAX, N_MIN))
    {
        cout << "Помилка: Некоректне введення!" << endl;
        return 1;
    }

    int purchase[N_MAX];
    int sum = 0;

    for(int i = 0; i < n; i++)
    {
        if(!validInt(purchase[i], KOP_MAX, KOP_MIN))
        {
            cout << "Помилка: Некоректне введення!" << endl;
            return 1;
        }
        sum += purchase[i];
    }

    int free = 0; 
    for(int i = 0; i < (n / 3); i++)
    {
        int min = minThree(purchase, i);
        cout << min << " min" << endl;
        if(min >= KOP_FREE) free += KOP_FREE;
        else free += min;
    }

    sum -= free;
    cout << sum << endl << free << endl;
    
    return 0;
}

bool validInt(int &value, int max, int min)
{
    long long m;
    cin >> m;
    if(cin.fail() || (!cin.eof() && !isspace(cin.peek()))) return false;
    if(m < min || m > max) return false;
    value = (int)m;
    return true;
}

int minThree(int *purchase, const int &m)
{
    int min_pur = purchase[m * 3];
    for(int i = 1; i < 3; i++)
    {
        if(purchase[m * 3 + i] < min_pur) min_pur = purchase[m * 3 + i];
    }
    return min_pur;
}