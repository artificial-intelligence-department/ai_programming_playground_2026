#include <iostream>
using namespace std;

int main () {

    int n, L;
    if (!(cin >> n) || !(cin >> L) || n<1 || n>2000 || L<1) {
        cout << "Error!\n";
        return 1;
    }

    int arr[10000]; 
    for (int i = 0; i<n; i++) {
        if (!(cin >> arr[i]) || arr[i]<1) {
            cout << "Error!\n";
            return 1;
        }
    }

    int maxCount = 0;
    int maxSum = 0;
    int index = 0;
    for (int i = 0; i<n; i++) {
        int sum = 0;
        int count = 0;
        for (int j = i; j != n; j++) {
            sum += arr[j];
            if (sum > L) {
                sum -= arr[j];
                break;
            }
            else count++;
        }
        if (count > maxCount) {
            maxCount = count;
            index = i+1;
            maxSum = sum;
        }
    }

    cout << maxCount << " " << index << "\n" << maxSum << "\n";

    return 0;
}