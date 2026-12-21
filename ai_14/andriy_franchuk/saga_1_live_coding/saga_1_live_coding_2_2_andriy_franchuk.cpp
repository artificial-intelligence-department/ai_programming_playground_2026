#include <iostream>

using namespace std;

int findmin(int *arr, int N){
    int S = 0;
    for(int i = 0; i < N; i = i+3){
        int min = arr[i];
        for(int j = i+1; j < i+3; j++){
            if(j >= N){
                min = 0;
                break;
            }
            if(arr[j] < min){
                min = arr[j];
            }
        }
        S += min;
        
    }
    return S;
}

int main(){
    int N;
    while(!(cin >> N) || N < 1 || N > 5000){
        cout << "Неправильний ввід" << endl;
        cin.clear();
        cin.ignore(100000, '\n');
    }

    int S[5000];

    for(int i = 0; i < N; i++){
        while(!(cin >> S[i]) || S[i] < 0 || S[i] > 1000000){
            cout << "Неправильний ввід" << endl;
            cin.clear();
            cin.ignore(100000, '\n');
        }
    }

    int Sum = 0;
    for(int i = 0; i < N; i++){
        Sum += S[i];
    }

    cout << Sum - findmin(S, N) << endl;
    cout << findmin(S, N) << endl;
}