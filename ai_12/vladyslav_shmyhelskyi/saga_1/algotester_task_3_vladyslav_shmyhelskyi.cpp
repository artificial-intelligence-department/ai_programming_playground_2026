#include <iostream>
#include <string>
using namespace std;

int main()
{
    char x[100];
    cin.getline(x, 100);
    int count = 0;
    int i = 0;
    while (x[i] >= '0' && x[i] <= '9')
    {
        if (x[i] == '4' || x[i] == '7')
        {
            count++;
        }
        i++;
    }
    cout << count;
    return 0;
}