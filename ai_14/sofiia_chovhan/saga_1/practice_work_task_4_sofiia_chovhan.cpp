/*Saga 1 Task 4 variant 2
Sofiia Chovhan AI-14 */
#include <iostream>
using namespace std;
#include <cmath>
#include <iomanip>

int main(){
float x;
float y;
cout << "---------------------" << endl;
cout << "|" << setw(8) << "X" << " |"
            << setw(8) << "Y" << " |" << endl;
cout << "---------------------" << endl;

for (x = -4; x < 4; x += 0.5) {
    y = 2 * pow(x, 2) - 5 * x - 8;

    cout << fixed << setprecision(2);
    cout << "|" << setw(8) << x << " |"
                << setw(8) << y << " |" << endl;
}

cout << "---------------------" << endl;
    return 0;
}