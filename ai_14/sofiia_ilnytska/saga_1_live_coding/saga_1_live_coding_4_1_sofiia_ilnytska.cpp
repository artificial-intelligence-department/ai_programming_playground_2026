#include <iostream>
using namespace std;

int intoBinary(int n) {
    int result = 0;
    int power = 1;
    while (n > 0) {
        int rest = n % 2;
        result += rest * power;
        n = n / 2;
        power *= 10;
    }
    return result;
}
int intoSeventh(int n) {
    int result = 0;
    int power = 1;
    while (n > 0) {
        int rest = n % 7;
        result += rest * power;
        n = n / 7;
        power *= 10;
    }
    return result;
}
int intoEighth(int n) {
    int result = 0;
    int power = 1;
    while (n > 0) {
        int rest = n % 8;
        result += rest * power;
        n = n / 8;
        power *= 10;
    }
    return result;
}
int main() {
    int n, b;
    cin >> n >> b;
    if (cin.fail() || n < 0 || n > 1000000000) {
        cout << "Неправильні дані!" << endl;
        return 0;
    }
    if (cin.fail() || b < 2 || b > 16) {
        cout << "Неправильні дані!" << endl;
        return 0;
    }
    switch (b) {
        case 2: cout << intoBinary(n) << endl; break;
        case 7: cout << intoSeventh(n) << endl; break;
        case 8: cout << intoEighth(n) << endl; break;
    }
    int count = 0;
    while (n > 0) {
        count++;
        n /= 10;
    }
    cout << count << endl;
    // Ввести наше переведене значення в масив char і порівняти в циклі перший елемент і останній через ltngth - i - 1;
    return 0;
}