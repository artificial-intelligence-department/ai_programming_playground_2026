#include <iostream>
using namespace std;

int main()
{
    const int MAX_VALUE = 50000;
    static int cnt[MAX_VALUE + 1];  

    int x;
    while (cin >> x)    
    {
        cnt[x]++;     
    }           
    
    bool first = true;              
    for (int v = 0; v <= MAX_VALUE; v++)       
    {
        for (int k = 0; k < cnt[v]; k++)     
        {
            if (!first)
            {
                cout << " ";
            }
            cout << v;
            first = false;
        }
    }
    cout << endl;

    return 0;
}