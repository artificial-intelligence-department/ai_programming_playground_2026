//Спільна точка №2389
#include <iostream>
using namespace std;

struct Point { //критерій №16 власна структура для збереження обох координат однієї точки
    int x;
    int y;
};

int main() {
    Point mLow, mHigh, zLow, zHigh;
    cin >> mLow.x >> mLow.y >> mHigh.x >> mHigh.y;
    cin >> zLow.x >> zLow.y >> zHigh.x >> zHigh.y;
    Point common;
    if(mLow.x > zLow.x)
    common.x = mLow.x;
    else
    common.x = zLow.x;
    if(mLow.y > zLow.y)
    common.y = mLow.y;
    else
    common.y = zLow.y;
    cout << common.x << ' ' << common.y << '\n';
    return 0;
}