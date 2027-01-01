#include <cstdio>
#include <cstring>

using namespace std;

void stysnenia(char *s, char *result)
{
    int n = strlen(s);
    int k = 0;

    for (int i = 0; i < n;)
    {
        int count = 1;

        while (i + count < n && s[i] == s[i + count])
        {
            count++;
        }
        k += sprintf(result + k, "%c%d", s[i], count);
        i += count;
    }
}

int main()
{
    char *s = new char[1001];
    char *result = new char[2001];

    scanf("%1000s", s);

    stysnenia(s, result);

    int n = strlen(s);
    int maxCount = 0;
    char maxL = s[0];

    for (int i = 0; i < n;)
    {
        int count = 1;
        while (i + count < n && s[i] == s[i + count])
        {
            count++;
        }
        if (count > maxCount)
        {
            maxCount = count;
            maxL = s[0];
        }
        else
            i += count;
    }

    printf("%s\n", result);

    printf("%c %d\n", maxL, maxCount);

    if (strlen(result) <n){
         printf("YES");
    }
    else     printf("NO");

    delete[] s;
    delete[] result;

    return 0;
}