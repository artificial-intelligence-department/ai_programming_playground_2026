#include <iostream>
using namespace std;


int main()
{
    int n = 0;
    int len = 0;
    cin >> n >> len;
    if (n < 0 || len < 0)
    {
        cout << " введіть додатнє число";
        return 1;
    }
    int sum = 0;
    int count = 0;
    int maxCount = 0;
    int maxSum = 0;
    int indx = 0;
    int maxIndx = 0;
    int* arr = new int[n];
    for(int i = 0; i < n; i++)
    {
        cin >> arr[i];
        if ((arr[i]) < 0)
        {
           cout << " введіть додатнє число";
           return 1;
        }
    }

    for(int j = 0; j < n; j++)
    {
        for(int i = 0; i < n; i++)
        {
            if (i+j >= n)
            {
                continue;
            }
            if((sum + arr[i+j]) <= len)
            {   
                indx = i - maxCount + 1;
                sum += arr[i+j];
                count++; 
            }
            else if(arr[i+j] <= len){
                sum = arr[i+j];
                indx = i;
                count = 1;
            }
            else{
                count = 0;
            }
            if(count > maxCount && sum >= maxSum)
            {
                maxIndx = indx;
                maxSum = sum;
                maxCount = count;
            }     
        }
    }

    if(maxIndx != 1 && indx != 0)
    {
        maxIndx += 3;
    }

    cout << maxCount << " " << maxIndx << "\n" << maxSum;


    delete[] arr;
    return 0;

}