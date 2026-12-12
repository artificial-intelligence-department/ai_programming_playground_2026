/*
 * Завдання Алготестер №1301: "Непередбачувана погода"
 * Автор: Багацький Давид
 * Група: ШІ-14
 */

#include <iostream>
using namespace std;

int main() {
  int n;
  cin >> n;

  for (int i = 1; i <= n; i++) {
    int t;
    cin >> t;
    if (t > 0) {
      cout << i << " ";
    }
  }
  cout << endl;

  return 0;
}
