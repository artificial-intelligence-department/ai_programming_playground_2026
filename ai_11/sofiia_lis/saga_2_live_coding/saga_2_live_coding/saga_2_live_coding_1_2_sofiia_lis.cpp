#include <iostream> 
using namespace std;

int dose(int day, int a, int b, int M) {
    if(day == 1) {
        return a;
    }
    if(day == 2) {
        return b;
    }
    int sum = dose(day - 1, a, b, M) + dose(day - 2, a, b, M);
    if(sum > M) {
        return M;
    }
    return sum;
}

int main() {
    int a, b, M, n;
    cin >> a >> b >> M >> n;
    if(cin.fail() || a < 1 || b < 1 || a > M || b > M || M > 1000 || n < 1 || n > 30) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка" << endl;
        return 0;
    }

    int total = 0;
    int firstMax = 0;
    for(int day = 1; day <= n; day++) {
        int d = dose(day, a, b, M);
        total += d;
        if(d == M && firstMax == 0) {
            firstMax = day;
        }
    }

    cout << dose(n, a, b, M) << endl;
    cout << total << endl;
    cout << firstMax << endl;
    return 0;


}