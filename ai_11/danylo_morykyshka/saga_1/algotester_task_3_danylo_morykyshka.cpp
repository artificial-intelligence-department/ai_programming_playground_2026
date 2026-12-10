#include <iostream>
using namespace std;
// Реалізовую рекурсивну функцію для пошуку НСД(алгоритм Евкліда):
long long getGCD(long long a, long long b)
{
    if(b ==0){
        return a;
    }
    return getGCD(b, a % b);
}
long long getLCM(long long a, long long b)
{
    return a/getGCD(a, b) * b;
}
int main()
{
    int a, b, c;
    cin >> a >> b >> c;
    cout << getLCM(getLCM(a, b), c);
}