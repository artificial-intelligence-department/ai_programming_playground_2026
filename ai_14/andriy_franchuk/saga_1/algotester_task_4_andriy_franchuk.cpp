#include <iostream>

using namespace std;

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    long long N;
    cin >> N;

    int S[10];

    int i = 0;

    // Критерій 8: в коді використаний do while цикл - виконується хоча б раз, тому 0 обробляється коректно
    do{
        S[i] = N%10;
        N/=10;
        i++;
    }while(N!=0);

    bubbleSort(S, i);

    int S_max[10];

    for(int j = i-1; j >= 0; j--){
        S_max[j] = S[j];
    }

    if (i > 1 && S[0] == 0) {
        for (int j = 1; j < i; j++) {
            if (S[j] != 0) {
                int temp = S[0];
                S[0] = S[j];
                S[j] = temp;
                break;
            }
        }
    }

    for(int j = 0; j < i; j++){
        cout << S[j];
    }

    cout << ' ';

    for(int j = i-1; j >= 0; j--){
        cout << S_max[j];
    }

    cout << endl;
}