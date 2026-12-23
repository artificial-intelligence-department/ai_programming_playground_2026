#include <iostream>

using namespace std;

int main(){

    int n, L;

    if (!(cin >> n) || n < 1 || n > 2000){
        cout << "Помилка вводу!";
        return 0;
    }

    int t[n];

    if (!(cin >> L) || n < 1 || n > 1000000){
        cout << "Помилка вводу!";
        return 0;
    }

    for (int i = 0; i < n; i++){
        if (!(cin >> t[i]) || t[i] < 1 || t[i] > 10000){
        cout << "Помилка вводу!";
        return 0;
        }
    }
    
    int max = 0;
    int count = 0;
    int start = 0;
    int m = 0;
    int mmax = 0;

    for (int j = 0; j < n; j++){
        for (int k = j; k < n; k++){
            if (count >= L){
                count = 0;
                m = 0;
                break;
            }
            else {
                count = count + t[k];
                m++;
            }
            if (count > max && count <= L){
                max = count;
                start = j+1;
                mmax = m;
            }
            if (m > mmax && count == max){
                max = count;
                start = j+1;
                mmax = m;
            }
        }
    }

    cout << mmax << " " << start << endl;
    cout << max;
}