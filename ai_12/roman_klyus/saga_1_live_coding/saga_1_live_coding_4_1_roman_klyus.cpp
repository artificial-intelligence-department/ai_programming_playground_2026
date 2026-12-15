#include <iostream>
#include <cstdio>

using namespace std;
/*
int read_int(int min, int max) {
    int value;
    int ok = scanf("%d", &value);

    if (ok != 1 || value < min || value > max) {

    }
    
}*/

char* change_sys(int n, int b) {
    char arr0[1000000000];
    int i {0};
    while (n > 0) {
        arr0[i] = n % b;
        n /= 2;
        i++;
    }
    char arr[1000000000];
    for (int j {0}; j < i; j++) {
        arr[j] = arr0[i - j - 1];
    }
    return arr;
}


int main() {
    int n, b;
    scanf("%d%d", &n, &b);

    cout << change_sys(n, b) << endl;
}