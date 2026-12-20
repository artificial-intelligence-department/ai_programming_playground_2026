#include <iostream>
#include <string>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    getline(cin, s);
    while (!s.empty() && (s.back() == '\r' || s.back() == ' ' || s.back() == '\t'))
        s.pop_back();

    string result;
    size_t n = s.size();
    for (size_t i = 0; i < n; )
    {
        size_t j = i;
        while (j < n && s[j] == s[i])
            j++;
        size_t cnt = j - i;
        result += s[i];
        if (cnt > 1)
            result += to_string(cnt);
        i = j;
    }
    cout << result << endl;
    return 0;
}