#include <iostream>
using namespace std;
int main() {
int n, L;
cin >> n >> L;
int *array = new int[n];
for (int i = 0; i < n; i++) {
    cin >> array[i];
}
int sum = 0;
int count = 0;
int start = 0;
int k = 0;
int suma = 0;
int length = 0;
int startt = 0;
for(int i = 0; i < n; i++) {
    if (array[i] > L) k++;
}
if(k == n) {cout << "0 0" << endl; cout << "0"; delete[] array; return 0;}
for(int i = 0; i < n; i++) {
    for(int j = 0; j < n; j++) {
        if(j >= i) {
        sum += array[j];
        if(sum > L) {
            if(j - i > count)
            {count = j - 1; start = i + 1; sum = sum - array[j];}} break; }
    }
    if(count > length) {length = count; count = 0; startt = start; start = 0; suma = sum; sum = 0;}
}
cout << length << " " << startt << endl;
    cout << suma;

delete[] array;
    return 0;
}