#include <iostream>

using namespace std;

const int MAXN = 200005;

long long a[MAXN], b[MAXN];
long long ra[MAXN], rb[MAXN];

bool findBlock(const long long* arr, int len, int pos, long long& need, long long& gain, int& endPos) {
    long long sum = 0;
    long long minSum = 0;
    for (int i = pos; i < len; i++) {
        sum += arr[i];
        if (sum < minSum) minSum = sum;
        if (sum >= 0) {
            need = -minSum;
            gain = sum;
            endPos = i + 1;
            return true;
        }
    }
    return false;
}

bool eatBlocks(const long long* x, int n, const long long* y, int m,
               long long& balance, int& posX, int& posY) {
    posX = 0;
    posY = 0;
    long long needX = 0, gainX = 0, needY = 0, gainY = 0;
    int endX = 0, endY = 0;
    bool hasX = findBlock(x, n, posX, needX, gainX, endX);
    bool hasY = findBlock(y, m, posY, needY, gainY, endY);

    while (true) {
        if (hasX && needX <= balance) {
            balance += gainX;
            posX = endX;
            hasX = findBlock(x, n, posX, needX, gainX, endX);
        } else if (hasY && needY <= balance) {
            balance += gainY;
            posY = endY;
            hasY = findBlock(y, m, posY, needY, gainY, endY);
        } else {
            break;
        }
    }
    return hasX || hasY;
}

int main() {
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < m; i++) cin >> b[i];

    long long balance = 0;
    int tailA, tailB;
    if (eatBlocks(a, n, b, m, balance, tailA, tailB)) {
        cout << "NI\n";
        return 0;
    }

    long long finalBalance = balance;
    for (int i = tailA; i < n; i++) finalBalance += a[i];
    for (int i = tailB; i < m; i++) finalBalance += b[i];
    if (finalBalance < 0) {
        cout << "NI\n";
        return 0;
    }

    int lenA = n - tailA, lenB = m - tailB;
    for (int i = 0; i < lenA; i++) ra[i] = -a[n - 1 - i];
    for (int i = 0; i < lenB; i++) rb[i] = -b[m - 1 - i];

    int pa, pb;
    if (eatBlocks(ra, lenA, rb, lenB, finalBalance, pa, pb) || pa != lenA || pb != lenB) {
        cout << "NI\n";
        return 0;
    }

    cout << "TAK\n";
    return 0;
}
