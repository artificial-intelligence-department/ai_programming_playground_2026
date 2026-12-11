#include <iostream>
#include <string>
#include <cmath>
using namespace std;

int main() {
    int n;
    string s;
    cin >> n >> s;
    int partiyiK = 0, partiyiV = 0;
    int ochkyK = 0, ochkyV = 0;
    int i = 0;
    //9. Використано цикл while для посимвольного перебору результатів розіграшів
    while (true) {
        //11. Використано оператори break для виходу після кінця рядка та continue для пропуску зайвих символів
        if (i >= n) break;
        if (s[i] != 'K' && s[i] != 'V') {
            i++;
            continue;
        }
        //5. Використані умовні оператори та розгалуження для нарахування очок Колі або Васі
        if (s[i] == 'K') ochkyK++;
        else ochkyV++;

        if ((ochkyK >= 11 || ochkyV >= 11) && abs(ochkyK - ochkyV) >= 2) {
            if (ochkyK > ochkyV) partiyiK++;
            else partiyiV++;
            ochkyK = 0;
            ochkyV = 0;
        }
        i++;
    }
    cout << partiyiK << ":" << partiyiV << endl;
    if (ochkyK > 0 || ochkyV > 0) {
        cout << ochkyK << ":" << ochkyV << endl;
    }
    return 0;
}