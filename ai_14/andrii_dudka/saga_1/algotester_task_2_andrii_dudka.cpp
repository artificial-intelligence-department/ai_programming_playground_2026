#include <iostream>
#include <string>

using namespace std;

const int ALPHABET = 26;

int main()
{
    string s;
    cin >> s;

    // Критерій: одновимірний масив для частот літер
    int counts[ALPHABET] = {0};
    for (int i = 0; i < (int)s.length(); i++)
    {
        if (s[i] >= 'a' && s[i] <= 'z')
        {
            counts[s[i] - 'a']++;
        }
    }

    int oddLetters = 0;
    // Критерій: break і continue в циклі
    for (int i = 0; i < ALPHABET; i++)
    {
        if (counts[i] % 2 == 0)
        {
            continue;
        }
        oddLetters++;
        if (oddLetters > 1)
        {
            break;
        }
    }

    if (oddLetters <= 1)
    {
        cout << "YES" << endl;
    }
    else
    {
        cout << "NO" << endl;
    }
    return 0;
}
