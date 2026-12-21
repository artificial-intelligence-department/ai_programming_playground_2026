#include <iostream>
using namespace std;


int main()
{
    int n = 0;
    int budget = 0;
    cin >> n >> budget;
    if (n < 1 || budget < 1)
    {
        cout << "введіть додатне число\n";
        return 1;
    }
    int *arr = new int[n];
    int *arrr = new int[n*n];

    for(int i = 0; i < n; i++)
    {
        cin >> arr[i];
        if(arr[i] < 0)
        {
            cout << "введіть невідємне число\n";
            return 1;
        }
    }
    int count = 0;
    int k = 0;
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            if(i>=j)
            {
                continue;
            }
            arrr[k] = (arr[i]+arr[j]);
            k++;
        }
    }
    int maxSum = 0;
    for(int i = 0; i < k; i++)
    {
        //cout << arrr[i] << " ";
        if (arrr[i] > maxSum && arrr[i] <= budget )
        {
            count = 0;
            maxSum = arrr[i];
            count++;
        }
        else if(arrr[i] == maxSum)
        {
            count++;
        }
    }
    if(count != 0)
    {
        cout << maxSum << "\n";
        cout << count << "\n";
    }
    else
    {
        cout << "NO";
    }

    delete[] arr;
    arr = nullptr;
    delete[] arrr;
    arrr = nullptr;    
    return 0;
}
