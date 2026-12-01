#include <iostream>
using namespace::std;
// Гори акумуляторів

struct border {
    int lBorder;
    int rBorder;
};
int main () {
    int n,p;
    int count = 0;
    border lifted;
    cin >> n;
    int *platform = new int[n];
    for (int i = 0; i < n; i++) {
        cin >> platform[i];
    }
    cin >> p;
    lifted = {p, p};

    for (int i = 0; i < n; i++) {
        int left = platform[i];
        int right = platform[i] + 1;
        if (left <= lifted.rBorder && right >= lifted.lBorder) {
            count++;
            if (lifted.lBorder > left) lifted.lBorder = left;
            if (lifted.rBorder < right) lifted.rBorder = right;
        }
    }
    cout << count;
    delete[] platform;
    return 0;
}