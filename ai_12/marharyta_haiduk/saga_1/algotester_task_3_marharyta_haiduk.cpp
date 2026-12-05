#include <iostream>
using namespace std;
int digitSum(int x) //12. в коді використано рекурсивну функцію: digitSum викликає сама себе, щоб порахувати суму цифр числа 
{
    if (x == 0)
    {
        return 0;
    }
    return x % 10 + digitSum(x / 10);
}
int main() {
    int n;
    cin >> n;
    int count = 0;
    int x = 1;
    while (x <= n) //9. в коді використаний while цикл: перебирає всі числа від 1 до n
    {
        int s = digitSum(x);
        if (s == 4 || s == 7 || s == 44 || s == 47)
        {
            count++;
        }
        x++;
    }
    cout << count << endl;
    return 0;
}