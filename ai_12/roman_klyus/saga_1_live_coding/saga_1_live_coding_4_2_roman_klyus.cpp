#include <iostream>

using namespace std;

int read_int(int min, int max) {
    int value;

    if (!(cin >> value) || value < min || value > max) {
        cout << "Error\n";
        exit(1);  
    }
    
    return value;
}

int main() {
    int n {read_int(1, 2000)}, b{read_int(1, 2000000)};
    int count {0}, sum{0}, max_sum {0};
    int arr[2000];

    for (int i {0}; i < n; i++) {
        arr[i] = read_int(1, 1000000);
    }

    for (int i {0}; i < n - 1; i++) {
        for (int j {i}; j < n; j++) {
            if (i != j && (arr[i] + arr[j] == b)) {
                count++;
                sum = arr[i] + arr[j];
                if (sum > max_sum) max_sum = sum;
            }
        }
    }

    if (count == 0) cout << "NO" << endl;
    else cout << max_sum << '\n' << count << endl;
}