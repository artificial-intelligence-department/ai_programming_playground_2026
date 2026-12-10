// N4v3
#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

int main(){
    // 4 - цілочисельна константа - для збереження кількості стовпців таблиці
    const int N = 10;

    int i = 1;
    // 8 - цикл do while - як спосіб виводу стовпців
    do {
        cout << " | " << setw(3) << i;
        i++;
    } while(i<=N);
    cout << " |\n";

    cout << " -------------------------------------------------------------\n";

    i = 1;
    do {
        cout << " | " << setw(3) << pow(i, 2);
        i++;
    } while (i<=N);
    cout << " |\n";
    
    return 0;
}