/*
    lab 6 v1
    Соколовський Дмитро
    ШІ-12
*/
#include <cstdio>
#include <algorithm>
#include <string>
#include <cctype>

using namespace std;

int main()
{
    int n, k;
    scanf("%d %d", &n, &k);
    string *words = new string[n];
    for (int i = 0; i < n; i++)
    {
        char buf[1001];
        scanf("%1000s", buf);
        words[i] = buf;
        for (int j = 0; j < words[i].length(); j++)
        {
            words[i][j] = tolower(words[i][j]);
        }
    }

    sort(words, words + n);
    bool used[26] = {};
    int count = 0;
    for (int i = 0; i < n; i++)
    {
        if (i > 0 && words[i] == words[i - 1])
        {
            count++;
        }
        else
        {
            count = 1;
        }
        if (count == k)
        {
            for (int j = 0; j < words[i].length(); j++)
            {
                used[words[i][j] - 'a'] = true;
            }
        }
    }
    delete[] words;

    int m = 0;
    for (int i = 0; i < 26; i++)
    {
        if (used[i])
        {
            m++;
        }
    }
    if (m == 0)
    {
        printf("Empty!\n");
        return 0;
    }
    printf("%d\n", m);

    for (int i = 25; i >= 0; i--)
    {
        if (used[i])
        {
            printf("%c ", 'a' + i);
        }
    }
    printf("\n");
    return 0;
}
