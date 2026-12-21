#include <iostream>

using namespace std;

const char HX[17] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};

int main()
{
    int c = 0;
    int byte1[8] = {0};
    int byte2[8] = {0};
    char hxdec[5] = {'\0'};

    cin >> c;
    if (c < 0 || c > 65535)
    {
        cout << "Wrong input" << endl;
        return 1;
    }

    for (int i = 0; i < 8; i++)
    {
        byte2[7-i] = c%2;
        c /= 2;
    }
    for (int i = 0; i < 8; i++)
    {
        byte1[7-i] = c%2;
        c /= 2;
    }

    int t = 0;
    int bits = 1;
    for (int i = 7; i >= 4; i--)
    {
        t += byte1[i] * bits;
        bits *= 10;
    }
    hxdec[0] = HX[t];
    t = 0;
    bits = 1;
    for (int i = 3; i >= 0; i--)
    {
        t += byte1[i] * bits;
        bits *= 10;
    }
    hxdec[1] = HX[t];
    t = 0;
    bits = 1;
    for (int i = 7; i >= 4; i--)
    {
        t += byte2[i] * bits;
        bits *= 10;
    }
    hxdec[2] = HX[t];
    t = 0;
    bits = 1;
    for (int i = 3; i >= 0; i--)
    {
        t += byte2[i] * bits;
        bits *= 10;
    }
    hxdec[3] = HX[t];

    for (int i = 0; i < 4; i++)
    {
        cout << hxdec[i];
    }
    cout << endl;

    return 0;
}