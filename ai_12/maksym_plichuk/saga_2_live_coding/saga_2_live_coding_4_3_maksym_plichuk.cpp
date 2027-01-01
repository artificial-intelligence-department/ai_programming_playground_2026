#include <iostream>
#include <cstdlib>
#include <cstring>

int calculate(char *str, int len, int &maxStreak, char &bestLetter, char *&letters, int *&lCount)
{

    int id = 0;
    int streak = 1;

    for (int i = 0; i + 1 < len; i++)
    {
        if (str[i] == str[i + 1])
        {
            streak++;
        }
        else
        {
            letters[id] = str[i];
            lCount[id] = streak;
            id++;
            if (maxStreak < streak)
            {
                maxStreak = streak;
                bestLetter = str[i];
            }
            streak = 1;
            letters[id] = str[i + 1];
            lCount[id] = streak;
        }
    }
    letters[id] = str[len - 1];
    lCount[id] = streak;
    id++;
    if (maxStreak < streak)
    {
        maxStreak = streak;
        bestLetter = str[len - 1];
    }
    return id;
}

int main()
{
    char buffer[1000];
    scanf("%s", buffer);

    char *row = new char[strlen(buffer + 1)];

    if (strlen(buffer + 1) < 1 || strlen(buffer + 1) > 1001)
        return 1;

    strncpy(row, buffer, strlen(buffer));
    int len = strlen(row);

    int maxStreak = -1;
    char bestLetter;

    char *letters = new char(len + 1);
    int *lCount = new int(len + 1);

    int unq = calculate(row, len, maxStreak, bestLetter, letters, lCount);

    for (int i = 0; i < unq; i++)
    {
        printf("%c%d", letters[i], lCount[i]);
    }
    printf("\n%c %d\n", bestLetter, maxStreak);

    if ((unq + 1) * 2 > len)
        printf("NO");
    else
        printf("YES");

    delete[] row;
    return 0;
}