#include <iostream>
#include <cmath>
using namespace std;

int main()
{
    unsigned int code;
    int number;
    int count;
    int price;
    scanf("%X", &code);
    number = static_cast<unsigned int>(code / pow(16, 6));
    count = (static_cast<unsigned int>(code / pow(16, 4))) % (16 * 16);
    price = (code) % (static_cast<unsigned int>(pow(16, 4)));
    printf("%d %d\n%.2f\n%.2f\n", number, count, (float)price / 100, (float)price * count / 100);
    switch ((price/100) < 100)
    {
    case 1:
        cout << "CHEAP";
        break;

    default:
        switch ((price/100) < 299)
        {
        case 1:
            cout << "MEDIUM";
            break;

        default:
            switch ((price/100) < 599)
            {
            case 1:
                cout << "PREMIUM";
                break;

            default:
                cout<<"LUXURY";
                break;
            }
            break;
        }
        break;
    }
    return 0;
}