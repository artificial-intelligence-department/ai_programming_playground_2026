#include <iostream>

using namespace std;

int main()
{
    int n, L;
    int t[10000];
    int temp_maxB = 0, temp_startB = 0, temp_sumL = 0;
    int maxB = 0, startB = 0, sumL = 0;

    if (!(cin >> n) || !(cin >> L) || n < 1 || n > 2000 || L < 1 || L > 1000000) {
        return 1;
    }

    for (int i = 0; i < n; i++) {
        if (!(cin >> t[i])) {
            return 1;
        }
    }

    for (int i = 0; i < n; i++) {
        temp_startB = i+1;

        for (int j = i; j < n; j++) {
            if ((temp_sumL + t[j]) <= L) {
                temp_sumL += t[j];
                temp_maxB += 1;
            }   else {
                break;
            }
        }
        
        if (temp_maxB > maxB) {
            maxB = temp_maxB;
            startB = temp_startB;
            sumL = temp_sumL;
        }

        temp_maxB = 0;
        temp_startB = 0;
        temp_sumL = 0;
    }

    cout << maxB << " " << startB << endl
         << sumL << endl;

    return 0;
}