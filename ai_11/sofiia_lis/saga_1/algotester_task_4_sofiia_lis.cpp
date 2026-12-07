// Sofiia Lis AI-11 Saga 1, task 8 "Задача Архімеда"
#include <iostream>
#include <cmath>
#include <iomanip>
#include <string>

using namespace std;

int main() {
    string s;
    cin >> s;

    // 14. Використала математичні функції
    const double PI = acos(-1.0);

    if (s.length() > 9) {
        cout << fixed << setprecision(10) << PI << "\n";
    } else {
        int n = stoi(s);
        double area = 0.5 * n * sin(2.0 * PI / n);
        cout << fixed << setprecision(10) << area << "\n";
    }

    return 0;
}