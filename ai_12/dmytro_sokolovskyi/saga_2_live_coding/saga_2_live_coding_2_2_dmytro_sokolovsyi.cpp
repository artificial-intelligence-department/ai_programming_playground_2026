#include <iostream>

using namespace std;

int main()
{
    int n , L , t[10000] , countMax = 1, number = 1 , sum = 0 , k = 0;
    int sum2 = 0;
    cout << "Введіть n: ";
    cin >> n;
    cout << endl << "Введіть L: ";
    cin >> L;
    for(int i = 0; i < n; i++)
    {
        cout << endl << "Введіть товщину " << i+1 << " книжки: ";
        cin >> t[i];
    }
    
    for(int i = 0; i < n; i++)
    {
        if(t[i] > L)
        {
            k++;
        }
        if(k == n)
        {
            countMax = 0;
            number = 0;
            sum = 0;
            cout << countMax << " " << number << endl;
            cout << sum << endl;
            return 0;
        }
    }

    sum = t[0];
        for(int i = 0; i < n; i++)
        {
            for(int j = 1; j < n - 1 - i; j++)
            {
                sum += t[j];
                if(sum <= L)
                {
                    countMax++;
                    sum2 = sum;
                    break;
                }
                if(sum > L)
                {
                    sum = t[i+1];
                }
            }
        }
    cout << countMax << " " << number << endl;
    cout << sum2 << endl;
    return 0;
}