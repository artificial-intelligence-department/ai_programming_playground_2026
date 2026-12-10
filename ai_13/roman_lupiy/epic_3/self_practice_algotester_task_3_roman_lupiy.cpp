/*
Задача: Щаслива генерація
Автор: Roman Lupiy
Група: ШІ-13
*/
#include <iostream>
#include <string>
using namespace std;

// Рекурсивний факторіал
long long factorial(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n - 1);
}

int main() {
    string s;
    cin >> s;

    int fours = 0;
    int sevens = 0;
    for (int i = 0; i < s.length(); i++) {
        if (s[i] == '4') {
            fours++;
        } else if (s[i] == '7') {
            sevens++;
        }
    }

    // Обмін сусідніх цифр дозволяє отримати будь-яку перестановку,
    // тому кількість різних рядків = n! / (fours! * sevens!)
    long long result = factorial(fours + sevens) / (factorial(fours) * factorial(sevens));

    cout << result << endl;
    return 0;
}