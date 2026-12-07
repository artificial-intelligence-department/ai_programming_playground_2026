#include <iostream>
#include <algorithm>
using namespace std;

//Критерій 16: власна структура Office зберігає довжину та номер офісу
struct Office {
    int length;
    int number;
};

bool compare(Office a, Office b) {
    return a.length < b.length;
}

int main() {
    int n;
    cin >> n;

    //Критерій 17: вказівник offices використаний для роботи з динамічним масивом офісів
    Office* offices = new Office[n];

    for (int i = 0; i < n; i++) {
        cin >> offices[i].length;
        offices[i].number = i + 1;
    }

    sort(offices, offices + n, compare);

    for (int i = 0; i < n; i++) {
        cout << offices[i].number << " ";
    }

    cout << endl;

    delete[] offices;

    return 0;
}