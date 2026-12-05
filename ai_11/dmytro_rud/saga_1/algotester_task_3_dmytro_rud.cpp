#include <algorithm>
#include <iostream>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    const int MAX_SIZE = 1000;
    static int matrix[MAX_SIZE][MAX_SIZE];
    const int total = n * m;
    int* values = new int[total];
    int* answer = new int[total];
    int count = 0;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            cin >> matrix[i][j];
            values[count] = matrix[i][j];
            ++count;
        }
    }

    sort(values, values + total);

    int answerCount = 0;
    int i = 1;
    while (i < total) {
        if (values[i] == values[i - 1]) {
            answer[answerCount] = values[i];
            ++answerCount;
            i += 2;
        } else {
            ++i;
        }
    }

    cout << answerCount << '\n';
    for (int j = 0; j < answerCount; ++j) {
        if (j != 0) {
            cout << ' ';
        }
        cout << answer[j];
    }
    cout << '\n';
    delete[] values;
    delete[] answer;
    return 0;
}
