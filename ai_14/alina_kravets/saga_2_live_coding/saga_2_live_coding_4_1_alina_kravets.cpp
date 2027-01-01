#include <iostream>
#include <cstring>
#include <cmath>

using namespace std;

const char HX[17] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};

int main()
{
    char number[9] = {'\0'};
    char n_sent_hex[5] = {'\0'};
    char n_recieve_hex[5] = {'\0'};
    int n_sent = 0;
    int n_recieve = 0;
    int w = 0;
    long price = 0;

    cin >> number >> w;
    if(strlen(number) != 8 || w < 1 || w > 1000)
    {
        cout << "Wrong input" << endl;
        return 1;
    }

    for (int i = 0; i < 4; i++)
    {
        n_sent_hex[i] = number[i];
    }
    int j = 4;
    for (int i = 0; i < 4; i++)
    {
        n_recieve_hex[i] = number[j];
        j++;
    }

    for (int i = 0; i < 4; i++)
    {
        int t = 0;
        for (int k = 0; k < 15; k++)
        {
            t = k;
            if (n_sent_hex[i] == HX[k]) break;
        }
        n_sent += t * pow(16, 3-i);
    }
    for (int i = 0; i < 4; i++)
    {
        int t = 0;
        for (int k = 0; k < 15; k++)
        {
            t = k;
            if (n_recieve_hex[i] == HX[k]) break;
        }
        n_recieve += t * pow(16, 3-i);
    }

    cout << n_sent << " " << n_recieve << endl;

    int zones = (n_sent - n_recieve)/1000;
    if (zones < 0) zones *= -1;
    cout << zones << endl;

    switch (zones)
    {
        case 0:
        price = 3000;
        break;
        case 1:
        price = 5000;
        break;
        case 2:
        price = 8000;
        break;
        case 3:
        price = 8000;
        break;
        default:
        price = 12000;
        break;
    }

    price += w * 200;
    if (n_sent/1000 != n_recieve/1000) price += 1500;

    cout << price << endl;

    return 0;
}