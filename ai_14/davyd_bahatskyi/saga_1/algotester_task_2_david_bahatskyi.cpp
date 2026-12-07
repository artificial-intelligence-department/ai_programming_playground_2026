/*
 * Завдання Алготестер №0607: "Свічки на Halloween"
 * Автор: Багацький Давид
 * Група: ШІ-14
 */

#include <iomanip>
#include <iostream>
using namespace std;

int main() {
  int n, m;
  cin >> n >> m;

  double a[100005];
  double maxLen = 0;
  for (int i = 0; i < m; i++) {
    cin >> a[i];
    if (a[i] > maxLen) {
      maxLen = a[i];
    }
  }

  double left = 0, right = maxLen;
  for (int step = 0; step < 80; step++) {
    double mid = (left + right) / 2.0;
    long long count = 0;
    for (int i = 0; i < m; i++) {
      count += (long long)(a[i] / mid);
    }

    if (count >= n) {
      left = mid;
    } else {
      right = mid;
    }
  }

  cout << fixed << setprecision(7) << left << endl;

  return 0;
}
