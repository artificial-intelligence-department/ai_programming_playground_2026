#include <iostream>
using namespace std;

int main() {
    int n = 0;
    int L = 0;
    int t[2000];

    cin >> n;
    if (n < 1 or n > 2000 or cin.fail()) {
        cout << "Error. n must be between 1 and 2000\n";
        return 0;
    }

    cin >> L;
    if (L < 1 or L > 1000000 or cin.fail()) {
    cout << "Error. L must be between 1 and 1000000\n";
    }

    for (int i = 0; i < n; ++i) {
        cin >> t[i];
        if (t[i] < 1 or t[i] > 1000 or cin.fail()) {
            cout << "Error. t must be between 1 and 1000\n";
            return 0;
        }
    }
    
    int max_count = 0;
    int curr_count = 0;
    int len_curr = 0;
    int len_max = 0;
    int i_best = 0;

    for (int i = 0; i < n; ++i) {
        len_curr = 0;
        curr_count = 0;
        for (int j = i; j < n; ++j) {
            if ((len_curr += t[j]) <= L) {
                curr_count++;
            }
            else {
                len_curr -= t[j];
                break;
            }
            if (curr_count > max_count) {
                max_count = curr_count;
                i_best = i+1;
            }
            if (len_curr > len_max) {
                len_max = len_curr;
            }
        }
    }
    cout << max_count << " " << i_best << "\n" << len_max << "\n";
    return 0;
}