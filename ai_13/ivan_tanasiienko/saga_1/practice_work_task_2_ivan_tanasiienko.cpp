#include<iostream>
#include<iomanip>
#include<cmath>

int main()
{
    // Критерій 7: використаний двовимірний масив 
    double values[24][4];

    int step = 0, row = 0;

    // Критерій 9: використаний while цикл
    while (true)
    {
        // Критерій 11: використано оператори break і continue
        if (step == 6)
            break;

        double x = 1 + step * 0.2;
        // Критерій 10: використаний for цикл 
        for (int b = 2; b <= 8; b++)
        {
            if (b % 2 != 0)
                continue;

            double z = std::sqrt(4*b + x*x) / 2;
            double y = std::exp(x/2) * std::pow(b, x) * (std::cos(z) + std::sin(z));
            values[row][0] = x;
            values[row][1] = b;
            values[row][2] = z;
            values[row][3] = y;
            row++;
        }
        step++;
    }

    std::cout << std::setw(6) << "x" << std::setw(4) << "b"
              << std::setw(18) << "z" << std::setw(18) << "y" << std::endl;
    for (int i = 0; i < row; i++)
    {
        std::cout << std::fixed << std::setprecision(1) << std::setw(6) << values[i][0]
                  << std::setprecision(0) << std::setw(4) << values[i][1]
                  << std::setprecision(10) << std::setw(18) << values[i][2]
                  << std::setw(18) << values[i][3] << std::endl;
    }
    return 0;
}
