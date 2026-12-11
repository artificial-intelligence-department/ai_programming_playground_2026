/* 
Petro Stetsiuk 
AI-12 
Task - Спекотні дні пінгвінів
*/
#include <iostream>
using namespace std;
int main() {
    int l, w, u, d;     // діаметр коктейлю, ширина рота, щелепи вгору та вниз
    cin >> l >> w >> u >> d;

    // Круг поміститься, якщо діаметр не більший за ширину і висоту рота
    if (l <= w && l <= u + d)
        cout << "Three times Sex on the Beach, please!" << endl;
    else
        cout << "Forget about the cocktails, man!" << endl;
}