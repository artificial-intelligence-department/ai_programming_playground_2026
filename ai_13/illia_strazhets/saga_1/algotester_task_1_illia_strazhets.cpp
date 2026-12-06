// Algotester, NULP ICPC Practice 6 (S3) - beginners, задача A «Баскетболіст»
// Автор: Illia Strazhets, група AI-13
#include <iostream>
using namespace std;
int main()
{
    long long n = 0;
    long long m = 0;
    long long k = 0;
    int count = 0;
    cin >> n >> m >> k;
    if (n <= 0 || m <= 0 || k <= 0)
    {
        cout << "-1";
        return 0;
    }
    if (n < m && k == 1)
    {
        cout << "-1";
        return 0;
    }
    // Критерій «цикл while»: кількість множень на k заздалегідь невідома, тому множимо n, поки воно менше за m
    while (n < m)
    {
        n *= k;
        count++;
    }
    cout << count;
    return 0;
}