#include <iostream>
#include <cstdio>
#include <cstring>

using namespace std;

int main() {
    unsigned int number1, number2;
    scanf("%4x %4x", &number1, &number2);
    cout << number1 << " " << number2 << endl;

    int zone;
    if (number1 > number2) zone = (number1-number2)/1000;
    else zone = (number2-number1)/1000;
    cout << zone << endl;

    int weight;
    cin >> weight;

    int total = 0;
    if (zone == 0) total += 3000;
    else if (zone == 1) total +=5000;
    else if (zone == 2 || zone == 3) total += 8000;
    else total += 12000;

    total += weight*200;

    int obl1 = number1/1000;
    int obl2 = number2/1000;
    if (obl1 != obl2) total += 1500;

    cout << total;
}