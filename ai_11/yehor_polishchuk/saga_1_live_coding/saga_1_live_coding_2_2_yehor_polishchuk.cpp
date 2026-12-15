#include <iostream>
using namespace std;

int highest;

int groups (int n, int a[], int j, int highest) {
    while (n%3 == 0 && n!=0){
            if (a[j]>a[j+1]){
                a[j]=highest;
            }
            if (a[j+1]>a[j+2]) {
                a[j+1]=highest;
            }
            else {
                a[j+2]=highest;
            }
        }
        return 0;
}

int main () {
    int n;
    cin >> n;
    int a[5000];
    for (int i; i<n; i++){
        cin >> a[i];
    }
    int sum =0;
    while(int z=0; z<=n; z++){
        sum +=a[z];
        cout << sum;
    }
    return 0;
}