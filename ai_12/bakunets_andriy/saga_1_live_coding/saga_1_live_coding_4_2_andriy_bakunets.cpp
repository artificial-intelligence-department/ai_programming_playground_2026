#include <iostream>

using namespace std;

int main() {

    int n;

    if(!(cin >> n) || n < 1 || n > 2000){
        cout << "Не коректний ввід!" << endl;
        return 0;
    }

    int b;

    if(!(cin >> b) || b < 1 || b > 2000000){
        cout << "Не коректний ввід!" << endl;
        return 0;
    }

    int a[1000000];

    for (int i = 0; i < n; i++){
        if(!(cin >> a[i]) || a[i] < 1 || a[i] > 1000000){
        cout << "Не коректний ввід!" << endl;
        return 0;
    }
    }

    int max = 0;
    int count = 0;

    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            if(i == j) {
                continue;
            }
            int sum = a[i] + a[j];
            if (sum <= b && sum > max){
                max = sum;
                count = 1;
            }
            else if(sum == max) {
                count++;
            }
        }
    }

    if (max == 0){
        cout << "NO" << endl;
    }
    else {
        cout << max << endl << count/2 << endl;
    }

return 0;
}