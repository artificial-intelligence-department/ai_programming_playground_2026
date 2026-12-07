#include <iostream>
using namespace std;

int main()
{
    int n;
    cin >> n;
    int a[200];
    int c[5] = {0};
    int total = 0;
    for (int i = 0; i < n; i++){
        cin >> a[i];
        c[a[i]]++;
        total += a[i];
    }

    if (total % 2 == 1){
        cout << -1 << endl;
        return 0;
    }
    int half = total / 2;

    for (int x1 = 0; x1 <= c[1]; x1++){
        for (int x2 = 0; x2 <= c[2]; x2++){
            for (int x3 = 0; x3 <= c[3]; x3++){
                int rest = half - x1 - 2 * x2 - 3 * x3;
                if (rest < 0 || rest % 4 != 0 || rest / 4 > c[4]) continue;

                int take[5] = {0, x1, x2, x3, rest / 4};
                cout << x1 + x2 + x3 + rest / 4 << endl;
                for (int i = 0; i < n; i++){
                    if (take[a[i]] > 0){
                        cout << i + 1 << " ";
                        take[a[i]]--;
                    }
                }
                cout << endl;
                return 0;
            }
        }
    }

    cout << -1 << endl;
    return 0;
}