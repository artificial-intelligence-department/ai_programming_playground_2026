#include <iostream>
#include <string>

using namespace std;

int main()
{
    string t, s;
    cin >> t >> s;

    int n = t.size();
    int m = s.size();

    if (m > n)
    {
        cout << "NO" << endl;
        return 0;
    }

    bool found = false;

    for (int i = 0; i <= n - m; i++)
    {
        // Критерій 11: в коді використано оператор continue
        if (t[i] != '?' && t[i] != s[0])
        {
            continue;
        }

        bool ok = true;

        for (int j = 0; j < m; j++)
        {
            if (t[i + j] != '?' && t[i + j] != s[j])
            {
                ok = false;
                // Критерій 11: в коді використано оператор break
                break;
            }
        }

        if (ok)
        {
            found = true;
            break;
        }
    }

    if (found)
    {
        cout << "YES" << endl;
    }
    else
    {
        cout << "NO" << endl;
    }

    return 0;
}