// Мобільний тариф
#include <iostream>
using namespace std;
int main()
{
    int count = 11;
    int sec;
    cin >> sec;
    int min = sec / 60;
    if (sec < 60 || sec %60 > 0)
        min++;

    if (min <= 7)
    {
        count += min * 9;
    }
    else if (min > 7)
    {
        count += 7 * 9;
        count += (min - 7) * 5;
    }
    cout << count;
    return 0;
}