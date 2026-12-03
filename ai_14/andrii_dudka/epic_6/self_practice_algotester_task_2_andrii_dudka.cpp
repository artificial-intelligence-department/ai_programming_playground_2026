#include <iostream>

using namespace std;

const int MAXN = 100005;

int a[MAXN], b[MAXN];
int sortedA[MAXN];
int cntA[MAXN], cntB[MAXN];

int main() {
  int n;
  cin >> n;
  long long sumA = 0, sumB = 0;
  for (int i = 0; i < n; i++) {
    cin >> a[i];
    sumA += a[i];
    cntA[a[i]]++;
  }
  for (int i = 0; i < n; i++) {
    cin >> b[i];
    sumB += b[i];
    cntB[b[i]]++;
  }

  if (sumA != sumB) {
    cout << "No" << endl;
    return 0;
  }

  int pos = 1;
  for (int v = n; v >= 0; v--) {
    for (int t = 0; t < cntA[v]; t++) {
      sortedA[pos++] = v;
    }
  }

  long long prefixA = 0;
  long long smallSum = 0;
  long long countBig = n - cntB[0];

  for (int k = 1; k <= n; k++) {
    if (k >= 2) {
      smallSum += (long long)(k - 1) * cntB[k - 1];
      countBig -= cntB[k - 1];
    }
    prefixA += sortedA[k];
    long long capacity = smallSum + (long long)k * countBig;
    if (prefixA > capacity) {
      cout << "No" << endl;
      return 0;
    }
  }

  cout << "Yes" << endl;
  return 0;
}
