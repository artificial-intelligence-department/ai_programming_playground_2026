#include <iostream>
#include <string>
using namespace std;

// int count(int price,int n,int i){
//     if (i==n-1){
//         return
//     }

// }


void sort(int arr[], int n)
{
    for (int i = 0; i < n-1; i++)
    {
        int maxIndex = i;
        for (int j = i+1; j < n; j++)
        {
            if (arr[j] > arr[maxIndex])
            {
                maxIndex = j;
            }
        }
        int tmp = arr[i];
        arr[i] = arr[maxIndex];
        arr[maxIndex] = tmp;
    }
}

int main()
{

    int n, s;
    cin >> n >> s;

    if (n < 1 || n > 20){
        return 1;
    }
    if (s < 0 || s > 2001){
        return 1;
    }
    
    int *arr = new int[n];

    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    int count = 0;
    int sposib = 0;
    int m = s;
    int minCount = -1;
    for (int j = 0; j < n; j++)
    {
        count = 0;
        s = m;
        for (int i = 0; i < n; i++)
        {
            if (s - arr[i] >= 0)
            {
                s -= arr[i];
                count++;
            }
            if (s == 0)
            {
                break;
            }
        }
        if (s == 0)
        {
            sposib++;
            if (minCount == -1){
                minCount = count;
            }
            if (count < minCount)
            {
                minCount = count;
            }
        }
    }

    cout << sposib << endl;
    cout << minCount << "\n";
    //sort(arr, n);
    delete[] arr;
    return 0;
}