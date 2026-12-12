#include <iostream>
#include <string>
#include <cstring>
#include <cstdio>
using namespace std;

int main()
{
    // [Критерій 1] в коді використана як мінімум одна цілочисельна змінна для збереження кількості запитів та довжини рядка
    int n, m;
    cin >> n >> m;

    string first;
    cin >> first;
    char *data = new char[first.length() + 1];
    strcpy(data, first.c_str());
    cin.ignore(1, '\n');

    string input;
    for (int t = 0; t < m; t++)
    {
        getline(cin, input);
        switch (input[0])
        {
        case 'i':
        {
            int p;
            char ch;
            sscanf(input.c_str() + 1, "%d %c", &p, &ch);

            int len = strlen(data);
            if (p < 0 || p > len)
                break;
            char *new_data = new char[len + 2];  // [Критерій 17] в коді використано вказівники: для роботи з динамічним масивом
            for (int i = 0; i < len + 2; i++)
            {
                if (i < p)
                    new_data[i] = data[i];
                else if (i == p)
                    new_data[i] = ch;
                else
                    new_data[i] = data[i - 1];
            }
            delete[] data;
            data = new_data;
            break;
        }
        case 'd':
        {
            int p;
            sscanf(input.c_str() + 1, "%d", &p);
            p -= 1;  
            int len = strlen(data);
            if (p < 0 || p >= len)
                break;
            char *new_data = new char[len];
            for (int i = 0; i < len; i++)
            {
                if (i < p)
                    new_data[i] = data[i];
                else
                    new_data[i] = data[i + 1];
            }
            delete[] data;
            data = new_data;
            break;
        }
        case 'q':
        {
            int a, b;
            sscanf(input.c_str() + 1, "%d %d", &a, &b);
            a -= 1;   
            b -= 1;
            int len = strlen(data);
            int k = 0;
            if (a >= 0 && b >= 0 && a < len && b < len)
            {
                while (a + k < len && b + k < len && data[a + k] == data[b + k])
                    k++;
            }
            cout << k << endl;
            break;
        }
        default:
            break;
        }
    }

    delete[] data;
    return 0;
}