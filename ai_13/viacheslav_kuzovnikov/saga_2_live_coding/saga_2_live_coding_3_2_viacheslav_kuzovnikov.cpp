#include <iostream>

using namespace std;

void boxs (int* arr, int x, int n, int &pass, int p){
    while ( n > 0){
        n= n/2;
        for (int i = n; i >= p; i--){
            if (arr[i] >= x){
                pass++;
            }
        }
        p = n/2;
        
        boxs(arr, x, n, pass, p);
    }
}

void count (int *arr, int n, int sum, int x){
    for (int i = 0; i < n; i++){
        if (arr[i] >= x){
            sum = sum + arr[i];
        }
    }
    cout << sum << endl;
}

int main() {
    int n = 0;
    int x = 0;
    int pass = 0;
    int num = 0;
    int p = 0;
    int sum = 0;
    cin >> n >> x;
    if (cin.fail() || n < 1 || n > 2000 || x < 1 || x > 1000){
        cin.clear();
        cin.ignore(10000, '\n');
        return 1;
    }

    int arr [n] = {0};

    for (int i = 0; i < n; i++){
        cin >> arr[i];
        if (cin.fail() || arr[i] < 1 || arr[i] > 1000){
            cin.clear();
            cin.ignore(10000, '\n');
            return 1;
        }
    }

    for(int i = 0 ; i < n-1; i++){
        if (arr[i+1] > arr[i]) return 1;
    }

    boxs(arr, x, n, pass, p);
    cout << pass/2 << endl;
    
    for ( int i = 0; i < n; i++){
        if (arr[i] == x){
            num = i+1;
            break;
        }
    }

    cout << num << endl;
    count (arr, n, sum, x);

    


    return 0;
}