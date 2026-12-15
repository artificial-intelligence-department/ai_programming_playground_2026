#include <iostream>

using namespace std;

int main(){
    int n,b;

    cin >> n >> b;
    if (cin.fail() || n < 1 || n > 2000 || b < 1 || b > 1000000){

        return 1;
    }

    int p[2001] = {0};

    for (int i = 0; i < n; i++){
        cin >> p[i];
    }

    int sortp[2001] = {0};

    for (int i = 0; i < n; i++){
        for (int j = 0; j < n - i - 1; j++){
            if (p[j] > p[j+1]){
            int temp = p[j];
            p[j] = p[j+1];
            p[j+1] = temp;
            }
        }
    }
    
    int k = 0;
    int i = 0;
    int temp = b;
        while(b >= p[i]){
            b = b - p[i];
            
            i++;
        }

        int sum = 0;
        if (n>1){
        sum = p[i] + p[i-1];
        }

        for (int j = 0; j < n; j++){
            for (int r = 0; r < n; r++){
                if (j < r){
                    if (p[j] + p[r] == sum){
                    k++;
                    }
                }
            }
        }

        if (i == 0 || sum == 0 || sum > temp){
            cout << "NO";
        } else {
    cout << sum << endl;
    cout << k << endl;
        }
}