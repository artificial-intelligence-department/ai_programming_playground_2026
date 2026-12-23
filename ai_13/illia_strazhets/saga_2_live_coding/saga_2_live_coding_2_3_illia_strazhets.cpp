#include <iostream>
#include <cstring>
using namespace std;

void toLower(char **names, char **secondnames, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < strlen(names[i]); j++)
        {
            names[i][j] = tolower(names[i][j]);
        }
        for (int k = 0; k < strlen(secondnames[i]); k++)
        {
            secondnames[i][k] = tolower(secondnames[i][k]);
        }
    }
}
void toUpper(char **names, char **secondnames, int n)
{
    for (int i = 0; i < n; i++)
    {
        names[i][0] = toupper(names[i][0]);
    }
    for (int i = 0; i < n; i++)
    {
        secondnames[i][0] = toupper(secondnames[i][0]);
    }
}

int main()
{
    int n = 0;
    scanf("%d", &n);
    if (n < 0 || n > 100)
    {
        return -1;
    }
    char **names = new char *[n];
    for (int i = 0; i < n; i++)
    {
        names[i] = new char[i];
    }

    char **secondnames = new char *[n];
    for (int i = 0; i < n; i++)
    {
        secondnames[i] = new char[i];
    }
    for (int i = 0; i < n; i++)
    {
        cin >> names[i] >> secondnames[i];
        if (strlen(names[i]) > 20 || strlen(names[i]) < 1)
        {
            return -1;
        }
        if (strlen(secondnames[i]) > 20 || strlen(secondnames[i]) < 1)
        {
            return -1;
        }
    }

    // Переведення всіх в нижній регістр
    toLower(names, secondnames, n);

    // Переведення першої букви в верхній регістр
    toUpper(names, secondnames, n);

    // Форматований вивід
    for (int i = 0; i < n; i++)
    {
        cout << secondnames[i] << " " << names[i][0] << "." << '\n';
    }

    // Кількість різних прізвищ
    int difSec = n;
    for (int i = 0; i < n; i++)
    {
        for (int j = 1; j < n; j++)
        {
            if (i == j)
                continue;
            int res = strcmp(secondnames[i], secondnames[j]);
            if (res == 0)
            {
                difSec--;
            }
        }
    }
    printf("%d", difSec);

    // Звільнення пам'яті
    for (int i = 0; i < n; i++)
    {
        delete names[i];
        delete secondnames[i];
    }
    delete[] names;
    delete[] secondnames;

    return 0;
}