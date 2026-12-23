#include <iostream>
using namespace std;

int countbox(const int v[], int left, int right, int X) {
    if (left > right ){
        return left;
        }

        int mid = left + (right - left) / 2;
        if (v[mid] >= X) {
            return countbox(v, mid + 1, right, X);
        } else {
            return countbox(v, left, mid - 1, X);
        }
}
int findfirst (const int v[], int left, int right, int X) {
    if (left > right ){
        return left;
        }

        int mid = left + (right - left) / 2;
        if (v[mid] > X) {
            return findfirst(v, mid + 1, right, X);
        } else {
            return findfirst(v, left, mid - 1, X);
        }
}

long long Sum (const int v[], int a) {
    if (a <= 0 ) {
        return 0;
    }

    return v[a - 1] + Sum(v, a - 1);
}
int main() {

int n;
int X;
cin >> n >> X;

int v[2000];
for (int i = 0; i < n; i++) {
    cin >> v[i];
}

int cnt = countbox (v, 0, n - 1, X);
int num = findfirst(v, 0 , n - 1, X);
int firstindex = 0;
if (num < n && v [num] == X) {
    firstindex = num + 1;
}

long long  Totalweight = Sum(v, cnt);

cout << cnt << endl;
cout << firstindex << endl;
cout << Totalweight << endl;

    return 0;
}