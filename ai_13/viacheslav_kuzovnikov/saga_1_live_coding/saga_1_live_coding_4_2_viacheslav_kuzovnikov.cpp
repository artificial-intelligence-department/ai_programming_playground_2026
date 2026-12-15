#include <iostream>

using namespace std;

int main (){

    int n = 0;
    long b = 0;
    cin >> n >> b;
    if (cin.fail() || n < 1 || n > 2000 || b < 1){
        return 1;
    }

    int arr[n];
    for ( int i = 0; i < n; i++){
        cin >> arr[i];
        if (cin.fail() || arr[n] < 1){
            return 1;
        }
    }

    int max = 1;
    int k = 0;
    bool corr = false;
    for (int i = 0 ; i < n; i++){
        for (int j = i+1; j < n - i - 1 ; j++){
            if(arr[i]+arr[j] <= b ){
                if ( arr[i] + arr[j] >= max){
                    max = arr[i]+arr[j];
                    bool corr = true;
                }
            }
            if (arr[i]+arr[j] == max){
                k++;
            }            
        }

    }
    if (!corr ){
        cout << "NO";
        return 1;
    }


    cout << max << endl;
    cout << k << endl;


    return 0;
}