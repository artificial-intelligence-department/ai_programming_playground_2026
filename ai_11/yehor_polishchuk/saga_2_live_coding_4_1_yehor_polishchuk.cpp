#include <iostream>
#include <string>
#include <cmath>

using namespace std;

int main()
{
    int w;
    string word;
    cin >> word >> w;

    int a = stoi(word.substr(0,4), nullptr, 16);
    int b = stoi(word.substr(4,4), nullptr, 16);

    int number = abs(a - b) / 1000;

    int price;

    switch (number)
    {
    case 0:
         price = 3000;
        break;
    case 1:
         price = 5000;
        break;
    case 2:
    case 3:
         price = 8000;
        break;
    default:
         price = 12000;
        break;
    }

    price += w * 200;

    if (a / 1000 != b / 1000)
    {
        price += 1500;
    }

    cout << a << " " << b << endl;
    cout << number << endl;
    cout << price;
    return 0;
}