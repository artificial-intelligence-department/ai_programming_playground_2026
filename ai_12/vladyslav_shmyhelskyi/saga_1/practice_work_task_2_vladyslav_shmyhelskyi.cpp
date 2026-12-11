// Варіант 4
#include <iostream>
using namespace std;

int main()
{
    const double b = 1.2;
    double ha = 0.5;
    double hx = 0.2;

    double a, x, y;
    int i;

    cout << "a   x    y" << endl;

    // цикли for перебирають усі значення a і x з потрібним кроком (10)
    for (a = 1; a <= 2; a = a + ha)
    {
        for (i = 0; i <= 5; i++)
        {
            x = i * hx;
            y = (4 * a * x * x + 37 * x + b) / (a - 0.5);

            cout << a << "   " << x << "   " << y;

            // умовний оператор позначає рядки, де y більше 20 (5)
            if (y > 20)
                cout << "   (y > 20)";

            cout << endl;
        }
    }

    return 0;
}