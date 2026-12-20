
#include <iostream>
using namespace std;

const int MAX = 100;

void fillMatrix(int n, int a[], int b[][MAX])
{
    for (int j = 0; j < n; j++)
    {
        int sum = a[j] - (n - 1);

        if (sum != 0)
        {
            for (int i = 0; i < n - 1; i++)
                b[i][j] = 1;

            b[n - 1][j] = sum;
        }
        else
        {
            for (int i = 0; i < n - 1; i++)
                b[i][j] = 2;

            b[n - 1][j] = a[j] - 2 * (n - 1);
        }
    }
}

void printMatrix(int n, int b[][MAX])
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            cout << b[i][j] << "\t";

        cout << endl;
    }
}

int main()
{
    int n;
    int a[MAX];
    int b[MAX][MAX];

    cout << "Введіть N: ";
    cin >> n;

    if (n < 1 || n > MAX)
    {
        cout << "Неправильне N" << endl;
        return 0;
    }

    cout << "Введіть елементи масиву: ";

    for (int i = 0; i < n; i++)
        cin >> a[i];

    if (n == 1)
    {
        if (a[0] == 0)
        {
            cout << "Розв'язки відсутні";
            return 0;
        }

        b[0][0] = a[0];
    }
    else
    {
        fillMatrix(n, a, b);
    }

    cout << "\nРезультат:\n";
    printMatrix(n, b);

    return 0;
}
