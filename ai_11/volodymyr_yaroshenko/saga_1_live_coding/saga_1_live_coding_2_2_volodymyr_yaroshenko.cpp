#include <iostream>
using namespace std;

void lower(int* a, int n, int &sum, int &discount) {
    int count =0;
    int less = 100001;
    for(int i =0; i<n; i++) {
        if(count == 3) {
            if(less > 10000) {
                less = 10000;
            }
            sum -= less;
            discount += less;
            less = 100001;
            count = 1;
            i--;
        }
        else{
            sum+=a[i];
            if(a[i] < less) {
                less = a[i];
            }
            count++;
        }
    }
}

int main() {
    int n;
    int sum =0;
    int dis =0;
    if(!(cin >> n)) {
    cout << "Введіть валідне значення!\n";
    return 1;
    }
    if(n < 1 || n > 5000) {
        cout << "n має бути в межах від 1 до 5000\n";
        return 1;
    }
    int* a = new int[n];
    for(int i =0; i<n; i++) {
        if(!(cin >> a[i])) {
            cout << "Введіть валідне значення!\n";
            return 1;
        }
        if(a[i] < 1 || a[i] > 1000000) {
            cout << "Елемент має бути в межах від 1 до 1000000";
            return 1;
        }
    }
    lower(a, n, sum, dis);
    cout << sum << endl << dis;
    delete[] a;
    return 0;
}