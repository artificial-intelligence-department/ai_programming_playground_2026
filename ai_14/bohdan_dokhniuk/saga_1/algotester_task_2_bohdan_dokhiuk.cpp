#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;
    //використання цілочисельної константи для задання розмірів масиву 
    const int max = 100005;
    // використання одновимірного масиву
    long long cookies[max]; 

    for (int i = 0; i < n; i++) {
        cin >> cookies[i];
    }

    long long eaten = 0;
    for (int i = 0; i < n; i++) {
        if (cookies[i] > 1) {
            eaten += (cookies[i] - 1);
        }
    }

    cout << eaten << endl;
    return 0;
}