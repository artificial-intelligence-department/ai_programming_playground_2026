#include <iostream>
using namespace std;

int main() {
    long long n;
    cin >> n;

    //використання одновимірного масиву 
    int bills[] = {500, 200, 100, 50, 20, 10, 5, 2, 1};
    int i = 0;
    long long count = 0;

    // Використання циклу do-while
    do {
        //використання операторів break і continue
        if (n == 0) {
            break; 
        }
  
        if (n < bills[i]) {
            i++;
            continue; 
        }
        count += n / bills[i];
        n %= bills[i];
        i++;

    } while (i < 9);

    cout << count << endl;
    return 0;
}