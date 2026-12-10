#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;
    //використано двовимірний масив для задання матриці
    char** a = new char*[n];
    for (int i = 0; i < n; i++) {
        a[i] = new char[n];
        for (int j = 0; j < n; j++)
        cin >> a[i][j];
    }

    bool symmetric = true;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (a[i][j] != a[j][i]) {
                symmetric = false;
                //використано оператор break для виходу з циклу, якщо симетричність не виконується
                break;
            }
        }
        if (!symmetric)
        break;
    }
    if (symmetric)
    cout << "Yes";
    else
    cout << "No";
    for (int i = 0; i < n; i++)
    delete[] a[i];
    delete[] a;

    return 0;
}