#include <iostream>

using namespace std;

const int MAX_DIGITS = 3100;

// Критерій: власна структура для зберігання великого числа по цифрах
struct BigNumber
{
    int digits[MAX_DIGITS];
    int length;
};

BigNumber number;

// Критерій: рекурсія, бо 2^n = 2^(n-1) * 2
void powerOfTwo(BigNumber& result, int n)
{
    if (n == 0)
    {
        result.digits[0] = 1;
        result.length = 1;
        return;
    }
    powerOfTwo(result, n - 1);

    int carry = 0;
    for (int i = 0; i < result.length; i++)
    {
        int current = result.digits[i] * 2 + carry;
        result.digits[i] = current % 10;
        carry = current / 10;
    }
    if (carry > 0)
    {
        result.digits[result.length] = carry;
        result.length++;
    }
}

int main()
{
    int n, k;
    cin >> n >> k;
    if (cin.fail() || n < 1 || n > 10000 || k < 0)
    {
        cout << "Error: invalid input" << endl;
        return 1;
    }

    powerOfTwo(number, n);

    if (k < number.length)
    {
        cout << number.digits[k] << endl;
    }
    else
    {
        cout << 0 << endl;
    }
    return 0;
}
