#include <iostream>

using namespace std;

int main()
{
    unsigned int code;
    int w;

    if (!(cin >> hex >> code))
    {
        cout << "Invalid input\n";
        return 0;
    }
    if (!(cin >> dec >> w))
    {
        cout << "Invalid input\n";
        return 0;
    }

    int sender = (int)(code >> 16) & 0xFFFF;
    int receiver = (int)code & 0xFFFF;

    cout << sender << " " << receiver << endl;


    int zones = receiver - sender;
    if (zones < 0) zones = -zones;
    zones /= 1000;
    cout << zones << endl;
    int totalCost = 0;
    switch (zones)
    {
    case 0:
        totalCost += 3000;
        break;
    case 1:
        totalCost += 5000;
        break;
    case 2:
    case 3:
        totalCost += 8000;
        break;
    default:
        totalCost += 12000;
        break;
    }
    totalCost += w * 200;

    int from_obl = sender / 1000;
    int to_obl = receiver / 1000;

    if (from_obl != to_obl)
        totalCost += 1500;

    cout << totalCost << endl;

    return 0;
}