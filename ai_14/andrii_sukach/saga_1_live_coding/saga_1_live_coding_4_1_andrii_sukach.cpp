#include <iostream>

using namespace std;

int main(){
    int b;
    long long n;

    cin >> n >> b;
    if(cin.fail() || n < 0 || b < 2 || b > 16 || n > 1000000000){
        cout << "Помилка! Введіть правильні вхідні дані (n >= 0) (n <= 10^9) (b >=2) (b <= 16)";
        return 1;
    }

    bool skip = false;
    if (n == 0){
        cout << 0 << endl;
        cout << 1 << endl;;
        cout << "YES" << endl;;
        skip = true;
    } 

    char bit[32] = {0};
    
    long long a;
    int i = 0;
    while (n > 0){
    a = n % b;
    if (a == 10){
        bit[i] = 'A';
    } else if ( a == 11){
        bit[i] = 'B';
    } else if ( a == 12){
        bit[i] = 'C';
    } else if ( a == 13){
        bit[i] = 'D';
    } else if ( a == 14){
        bit[i] = 'E';
    } else if ( a == 15){
        bit[i] = 'F';
    } else {
    
    bit[i] = (a + '0');
    }
    n = n / b;
    i++;
    }

    if (!skip){
    for (int j = i - 1; j >= 0; j--){
        cout << bit[j];
    }
    cout << endl;
    cout << i << endl;

    bool rovno = true;
    for (int k = 0; k < i; k++){
        for (int j = i - 1; j >= 0; j--){
        if (bit[k] != bit[j]){
            rovno = false;
            break;
        }
        }
    }

    if (!rovno){
        cout << "NO" << endl;;
    } else cout << "YES" << endl;;
    }

    return 0;
}