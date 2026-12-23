#include <iostream>
#include <cstdlib>

using namespace std;

int read_int(int min, int max) {
    int value;
    cin >> value;
    if (cin.fail() || value < min || value > max) exit(1);
    return value;
}


int main() {
    int n{read_int(1, 2000)};
    int L{read_int(1, 1000000)};
    int count{0}, first_idx{0}, width{0};
    int max_count{0}, max_count_width{0}, min_first_idx{0};

    int widths[2000];

    for (int i{0}; i < n; i++) {
        widths[i] = read_int(1, 10000);
    }

    for (int i{0}; i < n; i++) {
        for (int j{i}; j < n; j++) {
            for (int q{i}; q < j; q++) {
                if (width + widths[q] > L) {
                    width = 0, count = 0, first_idx = 0;
                    break;
                }   
                
                width += widths[q];
                first_idx = i + 1;
                count++;  
                
            if (count > max_count) {
                max_count = count;
                count = 0;
                max_count_width = width;
                if (min_first_idx < first_idx) min_first_idx = first_idx;
            }
            }
        }
        if (max_count == 0) min_first_idx = 0;
    }

    cout << max_count << ' ' << min_first_idx << endl;
    cout << max_count_width << endl;

}
