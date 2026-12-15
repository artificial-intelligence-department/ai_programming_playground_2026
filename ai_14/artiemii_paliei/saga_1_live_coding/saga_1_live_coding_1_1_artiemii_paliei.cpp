#include <iostream>

enum Mitka
{
    BEZ_GLUTENY = 1,
    BEZ_LAKTOZY = 2,
    VEGAN = 4,
    OGRANIC = 8
};

int main()
{
    int n, f, count = 0;
    bool is_good = true;
    std::cin >> n >> f;
    int binarym[4] = {};
    int binaryf[4] = {};

    for (int i = 0; i < 4; i++)
    {
        binarym[i] = n & 1;
        binaryf[i] = f & 1;
        f >>= 1;
        n >>= 1;
    }

    for (int i = 3; i >= 0; i--)
        std::cout << binarym[i];

    for (int i = 0; i < 4; i++)
    {
        (binaryf[i] == 1) && (binarym[i] == 1) ? count++ : count = count;
        if ((binaryf[i] == 1) && (binarym[i] == 0))
            is_good = false;
    }

    std::cout << std::endl << count << std::endl;
    if (is_good)
        std::cout << "YES\n";
    else
        std::cout << "NO\n";

    for(int i = 3; i>=0; i--)
    {
        if ((binaryf[i] == 1) &&(binarym[i] == 0))
            std::cout << 1;
        else
            std::cout << 0;
    }
    

    return 0;
}