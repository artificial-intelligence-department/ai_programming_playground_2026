#include <iostream>

using namespace std;

int main()
{
    // Критерій 1: цілочисельні змінні
    int n;
    cin >> n;

    // Критерій 6: одновимірний масив
    int a[100];
    for (int i = 0; i < n; i++)
        cin >> a[i];

    for (int i = 0; i < n; i++)
    {
        if (a[i] > 0)
            cout << i + 1 << " ";
    }
    cout << endl;

    return 0;
}
