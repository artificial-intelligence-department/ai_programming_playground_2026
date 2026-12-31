#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    int w;
    int p;
    if (!(cin >> w) || w < 1 || w > 65535)
    {
        return 1;
    }
    if (!(cin >> p) || p < 1 || p > 65535)
    {
        return 1;
    }

    cout << uppercase << setw(4) << setfill('0') << hex << w << " ";
    cout << uppercase << setw(4) << setfill('0') << hex << p << " ";
    long long price = (w * p) / 1000;
    cout << uppercase << setw(6) << setfill('0') << hex << price << endl;
    long long sum = w + p + price;
    cout << uppercase << hex << sum << endl;

    int kind;
    if (w < 20000)
    {
        kind = 1;
    }
    else if (w >= 20000 && w < 40000)
    {
        kind = 2;
    }
    else
    {
        kind = 3;
    }

    switch (kind)
    {
    case 1:
        cout << "BAG" << endl;
        break;
    case 2:
        cout << "BOX" << endl;
        break;
    case 3:
        cout << "CRATE" << endl;
        break;
    }

    return 0;
}