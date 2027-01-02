#include <iostream>
#include <cmath>
using namespace std;


//Логіка: за модулем шукаю найменшу на кожному кроці відстань і виписую i(індекс),
//який мені потрібен. Булевий масив перевіряє чи було перевірене це число
void findMinAdress(int* row, int n, int p) {
    long long minValue = 1000000000000000;
    bool alreadyBeen[1000001] = {false};
    int now;
    for (int i = 0; i < n; i++) {
        now = -1;
        for (int j = 0; j < n; j++){
            if (abs(row[j] - p) < minValue && alreadyBeen[row[j] == false]) {
                now = j;
                alreadyBeen[row[j]] = true;
            }
       }
    cout << now << " "; 
    }
}
int main() {
    int n, p;
    cin >> n >> p;

    int* row = new int[n];
    int* nums = new int[n];
    for (int i = 0; i < n; i++) {
        cin >> row[i];
        nums[i] = i + 1;
    }

    findMinAdress(row, n, p);

    delete[] row;
    delete[] nums;
}