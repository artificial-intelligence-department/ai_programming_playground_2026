#include <iostream>
using namespace std;

int nsd(int a, int b) {
    if(b==0) {
        return a;
    }
    return nsd(b, a%b);
}
int nsd_array (int array[], int a, int n) {
    if(n==1) {
        return array[0];
    }
    if(a==n-2) {
        return nsd(array[a], array[a+1]);
    }


    return nsd_array(array, a+1, n);
}
int main() {
    int n;
    if(!(cin>>n)) {
        cout << "Incorrect n!";
        return 1;
    }
    int* array = new int[n];
    for (int i =0; i<n; i++) {
        int a;
        if(!(cin>>a)) {
            cout << "Incorrect a!";
            return 1;
        }
        array[i]=a;
    }
    int d = nsd_array(array, 0, n);
    int sum=0;
    cout << nsd_array(array, 0, n) << endl;
    for (int i =0; i<n; i++) {
        int quantity=array[i]/d;
        cout << quantity<< " ";
        sum+=quantity;
    }
    cout << endl;
    cout << sum << endl;
}