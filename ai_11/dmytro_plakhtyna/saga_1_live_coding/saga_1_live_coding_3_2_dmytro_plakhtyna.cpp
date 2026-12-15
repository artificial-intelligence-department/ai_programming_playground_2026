#include <iostream>
using namespace std;

int nsd(int a[], int c) {
    
}

int num[100];

int main() {
int n;
cin >> n;
if (n < 1 || n > 100) {
    cout << "WRONG" << endl;
    return 1;
}
for (int i = 0; i < n; i++) {
    cin >> num[i];
}
for (int i = 0; i < n; i++) {
    num[i] = nsd(num, n);
    cout << num[i] << " ";
}
}