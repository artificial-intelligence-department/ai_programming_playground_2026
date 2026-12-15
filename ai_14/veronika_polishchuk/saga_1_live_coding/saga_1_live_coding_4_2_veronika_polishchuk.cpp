#include <iostream>

using namespace std;

int main(){
    int n, p[2000], B;
    if (!(cin >> n >> B) || n < 0 || n > 2000 || B < 0 || B > 2000000){
        cout << "Введені значення виходять за межі або не є цифрами";
    }
    for (int i = 0; i < n; i++){
        if (!(cin >> p[i]) || p[i] < 0 || p[i] > 10000000){
            cout << "Введені значення виходять за межі або не є цифрами";
        }
    }
    
    int maxsum=0, count=0;
    bool can=false;

    for (int i = 0; i < n; i++){
        for (int j = i+1; j < n; j++){
            if (p[i]+p[j] <= B && p[i]+p[j] >= maxsum){
                maxsum = p[i]+p[j];
                can = true;
            }
        }
    }
    for (int i = 0; i < n; i++){
        for (int j = i+1; j < n; j++){
            if (p[i]+p[j] == maxsum){
                count++;
            }
        }
    }
    if (can){
        cout<< maxsum<< endl << count;
    }
    else cout << "NO" << endl;
    
    return 0;
}