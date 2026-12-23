#include <iostream>
#include <string>
#include <cstring>
using namespace std;

int main()
{

    // char buffer[1000];
    // int w;
    // scanf("%X", buffer);

    unsigned long b;
    scanf("%X", b);

    // char *numb = new char[strlen(buffer + 1)];

    // if (strlen(buffer + 1) < 1 || strlen(buffer + 1) > 1001)
    //     return 1;
    // strncpy(numb, buffer, strlen(buffer));

    int w;
    scanf("%d", &w);
    if (w < 1 && w > 1000)
        return 1;

    string hexN = to_string(b);
    // if (hexN.size() != 8)
    //     return 1;

    unsigned long last = b >> 12 && 0xFF;
    unsigned long first = b && 0xFF;

    unsigned long zones = (first - last) / 1000;

    int basePrice = 0;

    switch (zones)
    {
    case 0:
        basePrice = 3000;
        break;
    case 1:
        basePrice = 5000;
        break;
    case 2:
        basePrice = 8000;
        break;
    case 3:
        basePrice = 8000;
        break;

    default:
        basePrice = 12000;
        break;
    }

    if ((first/1000) != (last/1000)){
        basePrice += 1500;
    }
    basePrice += (w * 200);

    printf("%lu %lu\n", first, last);
    printf("%lu\n",zones);
    printf("%lu\n",basePrice);

    return 0;
}