#include <iostream>
using namespace std;

int main(){
    int n=0, B = 0, numOfTov = 0, biggest_sum = 0;
    cin >> n >> B;
    if(cin.fail()||cin.bad() || cin.eof()){
        cout << "помилка введення ";
        return 0;
    }
    int *prises = new int[n];
    for(int i = 0; i< n; i++){
        cin >> prises[i];
        if(cin.fail()||cin.bad() || cin.eof()){
            cout << "помилка введення ";
            return 0;
        }
    }
    if(n == 1){
        cout << "NO"; 
        return 0;
    }
    for(int i = 1; i < n; i++){
        for(int q = i; q<n; q++){
            if(prises[q-1] < prises[q]){
                int temp = prises[q-1];
                prises[q-1] = prises[q];
                prises[q] =temp;
            }
        }
    }
    for(int i = 0; i<n-1; i++){
        for(int q = i+1; q<n; q++){
            if(prises[i] + prises[q] <= B && prises[i] + prises[q] > biggest_sum){
                biggest_sum = prises[i] + prises[q];
                numOfTov = 1;
            }
            else if(prises[i] + prises[q] <= B && prises[i] + prises[q] == biggest_sum){
                numOfTov++;
            }
        }
    }
    if(biggest_sum == 0){
        cout << "NO"; 
        return 0;
    }
    cout <<biggest_sum <<"\n";
    cout << numOfTov << "\n";
    return 0;
}