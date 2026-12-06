// Algotester, NULP ICPC Practice 6 (S3) - beginners, задача E «Кредитні картки»
// Автор: Illia Strazhets, група AI-13
#include <iostream>
#include <string>
using namespace std;
int main()
{
    bool mastercard = true;
    bool lun = true;
    // Критерій «цілочисельна змінна»: sum накопичує суму цифр номера картки за алгоритмом Луна
    int sum = 0;
    long long card = 0;
    cin >> card;
    string s = to_string(card);
    for (int i = 0; i < s.length(); i++)
    {
        int digit = s[i] - '0';
        if (i % 2 == 0)
        {
            digit *= 2;
        }
        if (digit > 9)
        {
            digit -= 9;
        }
        sum += digit;
    }
    int prefix = (s[0] - '0') * 10 + (s[1] - '0');
    if (prefix != 51 && prefix != 52 && prefix != 53 && prefix != 54 && prefix != 55)
    {
        mastercard = false;
    }
    if (sum % 10 != 0)
    {
        lun = false;
    }
    if (lun && mastercard)
    {
        cout << "VALID";
    }
    else
    {
        cout << "BAD";
    }
    return 0;
}