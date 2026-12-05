#include <iostream>
#include <string>
using namespace std;
 
long long memo[81][2];
bool seen[81][2];
 
// Критерій 12: рекурсивна функція підраховує, скільки існує допустимих продовжень заданої довжини
long long countWays(int len, int prevFour) {
    if (len == 0) {
        return 1;
    }
    if (seen[len][prevFour]) {
        return memo[len][prevFour];
    }
    long long result = countWays(len - 1, 0);
    if (!prevFour) {
        result += countWays(len - 1, 1);
    }
    seen[len][prevFour] = true;
    memo[len][prevFour] = result;
    return result;
}
 
int main() {
    int n;
    long long k;
    cin >> n >> k;
 
    if (k > countWays(n, 0)) {
        cout << "Flowers" << endl;
        return 0;
    }
 
    string answer = "";
    int prevFour = 0;
    for (int i = 0; i < n; i++) {
        if (!prevFour) {
            long long withFour = countWays(n - i - 1, 1);
            if (k <= withFour) {
                answer += '4';
                prevFour = 1;
                continue;
            }
            k -= withFour;
        }
        answer += '7';
        prevFour = 0;
    }
    cout << answer << endl;
    return 0;
}