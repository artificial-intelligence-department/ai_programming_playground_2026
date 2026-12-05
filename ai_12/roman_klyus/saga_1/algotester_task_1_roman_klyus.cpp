#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;

    int grades[7]; // одновимірний масив
    int is_excellent {1};
    int is_passed {1};

    for (int i {0}; i < n; i++) {
        cin >> grades[i];

        if (grades[i] < 90) is_excellent = 0;
        if (grades[i] < 51) is_passed = 0;
    }

    if (is_excellent == 1) cout << "Pidvyshchena";
    else if (is_passed == 1) cout << "Zvychaina";
    else cout << "Zabud pro stypendiiu";
}