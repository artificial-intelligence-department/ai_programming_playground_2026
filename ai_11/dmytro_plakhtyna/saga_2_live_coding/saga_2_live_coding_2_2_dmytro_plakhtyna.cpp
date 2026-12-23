#include <iostream>
using namespace std;

int main() {
    int n, l;
    cin >> n >> l;
    if (n < 1 || n > 2000 || l < 1 || l > 1000000) {
        cout << "WRONG";
        return 1;
    }
    int arr[2000];
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
        if (arr[i] < 1 || arr[i] > 10000) {
            cout << "WRONG";
            return 1;
        }
    }
    for (int i = 0; i < n; i++) {
        int sum = 0;
        int start = i;
        int count = 1;
        for (int j = 0; j < n; j++) {
            sum += arr[j];
            count ++;
            if (sum == l) {
                break;
            }
        }
    }

}