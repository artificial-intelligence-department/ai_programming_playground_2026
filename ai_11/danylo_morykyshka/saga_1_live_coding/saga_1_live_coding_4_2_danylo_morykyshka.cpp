#include <iostream>
using namespace std;
const int MAX_SIZE = 2000;
int main()
{
    int n, b;
    cin >> n >> b;
    if(n < 0 || n > MAX_SIZE){
        cout << "Error" << endl;
        return 1;
    }
    int arr[MAX_SIZE];
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }
    int count = 0;
    int current_sum = 0;
    int max_sum = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            current_sum = 0;
            current_sum = arr[i] + arr[j];
                if(current_sum == b){
                count++;
            }
            if(current_sum > max_sum && current_sum <= b){
                max_sum = current_sum;
            }
        }
    }
   if(count == 0){
        cout << "NO" << endl;
        return 0;
    }
    cout << max_sum << endl << count << endl;
}