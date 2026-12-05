#include <iostream>

using namespace std;

int main(){

    int n = 0;
    cin >> n;

    // Одновимірний масив — зберігає n елементів масиву a
    int a[100];
    int total = 0;
    for (int i = 0; i < n; i++){
        cin >> a[i];
        total += a[i];
    }

    int prefix = 0;
    bool found = false;
    for (int k = 1; k < n; k++){
        prefix += a[k - 1];
        if (prefix * 2 == total){
            found = true;
        }
    }

    if (found){
        cout << "TAK" << endl;
    } else {
        cout << "NI" << endl;
    }
    return 0;
}