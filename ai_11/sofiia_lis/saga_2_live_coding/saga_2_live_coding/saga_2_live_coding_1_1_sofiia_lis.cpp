#include <iostream>
using namespace std;

int main() {
    int h, y, m;
    cin >> hex >> h >> dec >> y >> m;
    if (cin.fail() || h < 0 || y < 2000 || y > 2300 || m < 1 || m > 12) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка" << endl;
        return 0;
    }

    int year = 2000 + h / (16 * 16 * 16 * 16);
    int month = h / (16 * 16) % (16 * 16);
    int term = h % (16 * 16);
    if(month < 1 || month > 12) {
        cout << "Помилка" << endl;
        return 0;
    }

    int endTotal = year * 12 + (month - 1) + term;
    int endYear = endTotal / 12;
    int endMonth = endTotal % 12 + 1;
    int newTotal = y * 12 + (m - 1);
    if(month < 10) {
        cout << '0';
    }
    cout << month << '.' << year << endl;
    if(endMonth < 10) {
        cout << '0';
    }
    cout << endMonth << '.' << endYear << endl;

    if(newTotal <= endTotal) {
        cout << "OK" << endl;
    }

    else {
        cout << "EXPIRED" << endl;
    }

    switch(month) {
        case 12: 
        case 1:
        case 2: 
            cout << "WINTER" << endl;
            break;
        case 3:
        case 4:
        case 5:
            cout << "SPRING" << endl;
            break;
        case 6:
        case 7:
        case 8:
            cout << "SUMMER" << endl;
            break;
        case 9:
        case 10:
        case 11:
            cout << "AUTUMN" << endl;
            break;
    }
    return 0;
    
}