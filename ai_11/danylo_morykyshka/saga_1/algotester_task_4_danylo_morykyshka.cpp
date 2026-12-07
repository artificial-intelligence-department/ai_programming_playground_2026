#include <iostream>
using namespace std;

int main()
{
    int n;
    cin >> n;
    // Виділяю в динамічній пам'яті масив з n чисел;arr вказує на його перший елемент:
    int * arr  = new int[n];
    for (int i = 0; i < n; i++)
    {
        cin >> *(arr + i);
    }
    int q;
    cin >> q;
    while (q > 0)
    {
        int l, r;
        cin >> l >> r;
        int count = 0;
        for (int i = l - 1;i < r; i++)
        {
            int sum = 0;
            for (int j = i; j < r; j++)
            {
                sum += *(arr + j);
                if(sum == 0){
                    count++;
                    
                }
                
            }   
        }
    
        cout << count << endl;
        q--;
    }
    delete[] arr;
}
