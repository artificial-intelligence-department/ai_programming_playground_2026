// Andrii Stekhnovych AI-11 Task 4 variant 8
#include <iostream>
using namespace std;

// Використання параметрів та аргументів функцій
// Використання рекурсивної функції
double SeriesSum (int curr, int n) {
    if (curr>n) {
        return 0;
    } else {
        return 1.0/double(curr) + SeriesSum(curr+1, n);
    }
}

int main() {
    // Ініціалізація цілочисельної змінної
    int n;
    bool isEntered=false;
    while(!isEntered) {
        cout << "Enter n: ";
        cin >> n;
        if(cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Помилка: n - ціле натуральне число." << endl;
        } else if (n<1 || cin.peek()!='\n' ) {
            cin.ignore(10000, '\n');
            cout << "Помилка: n - ціле натуральне число." << endl;
        } else {
            isEntered=true;
        }

    }

    

    int sum =0;
    cout << "Series Sum (n = "<<n<<"): "<<SeriesSum(1, n)<<endl;
    return 0;

}