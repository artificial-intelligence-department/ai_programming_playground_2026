//Інтерактивне число
#include <iostream>
using namespace std;

int main() {
    int low= 1, hight = 1000000000;

    while (low <= hight) {
        int mid = low + (hight - low) / 2;
        cout << mid << endl;   

        char znak;
        cin >> znak;

        if (znak == '=') {
            return 0;
        } else if (znak == '<') {
            low = mid + 1;      
        } else {
            hight = mid - 1;      
        }
    }
    return 0;
}