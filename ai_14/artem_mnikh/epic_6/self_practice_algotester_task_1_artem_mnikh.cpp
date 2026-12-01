#include <iostream>
#include <string>

using namespace std;

struct Range
{
    long long a;
    long long b;

    long long countValid(long long n) const
    {
        string s = to_string(n);
        long long ans = 0;

        for (int i = 0; i < (int)s.size(); ++i)
        {
            int digit = s[i] - '0';

            if (digit == 6)
            {
                ans = ans * 9 + 5;
                for (int j = i + 1; j < (int)s.size(); ++j)
                {
                    ans = ans * 9 + 8;
                }
                return ans;
            }

            if (digit > 6)
            {
                digit--;
            }

            ans = ans * 9 + digit;
        }

        return ans;
    }

    long long solve() const { return countValid(b) - countValid(a - 1); }
};

int main()
{
    Range tickets;
    if (cin >> tickets.a >> tickets.b)
    {
        cout << tickets.solve();
    }
    return 0;
}
