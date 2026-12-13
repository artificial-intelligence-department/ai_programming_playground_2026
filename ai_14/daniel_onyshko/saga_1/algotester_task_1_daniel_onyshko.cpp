
// Algotester: Всеукраїнська олімпіада
#include <iostream>
#include <string>
using namespace std;

// [16] своя структура - пара дужок (позиція відкриваючої і закриваючої)
struct Brackets
{
    int open;
    int close;
};

int main()
{
    string s;
    getline(cin, s);
    int n = s.size();

    int *st = new int[n + 1];            // [17] стек на динамічному масиві
    Brackets *res = new Brackets[n + 1]; // [17] масив результатів
    int top = 0;
    int cnt = 0;

    for (int i = 0; i < n; i++)
    {
        if (s[i] == '(')
        {
            st[top] = i + 1; // запам'ятовуємо позицію відкриваючої дужки
            top++;
        }
        else if (s[i] == ')')
        {
            // закриваюча дужка - пара з останньою відкритою, ця пара рахується зараз
            top--;
            res[cnt].open = st[top];
            res[cnt].close = i + 1;
            cnt++;
        }
    }

    cout << cnt << "\n";
    for (int i = 0; i < cnt; i++)
        cout << res[i].open << " " << res[i].close << "\n";

    delete[] st;
    delete[] res;
    return 0;
}
