#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

int main()
{
    double a = 1.7;
    double b = 2.3;
    double xStart = -1.0, xEnd = 1.0, hx = 0.9;
    double yStart = -2.0, yEnd = 2.0, hy = 1.0;

    int nx = (int)((xEnd - xStart) / hx) + 1;
    int ny = (int)((yEnd - yStart) / hy) + 1;

    cout << fixed << setprecision(4);
    cout << setw(10) << "x" << setw(10) << "y" << setw(16) << "z" << endl;

    // Критерій: цикл for (вкладені цикли по x та y)
    for (int i = 0; i < nx; i++)
    {
        double x = xStart + i * hx;
        for (int j = 0; j < ny; j++)
        {
            double y = yStart + j * hy;
            cout << setw(10) << x << setw(10) << y;

            // Критерій: розгалуження if / else для вибору формули
            if (x * y > 0)
            {
                double arg = a * x * x + b * y * y * y;
                if (arg > 0)
                {
                    cout << setw(16) << log(sqrt(arg)) << endl;
                }
                else
                {
                    cout << "    не визначено" << endl;
                }
            }
            else
            {
                cout << setw(16) << pow(a, x) + pow(b, y) << endl;
            }
        }
    }

    return 0;
}
