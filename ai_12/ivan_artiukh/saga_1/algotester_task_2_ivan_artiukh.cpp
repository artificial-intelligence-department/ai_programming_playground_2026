#include <iostream>

using namespace std;

int main() {
  int n, m;
  cin >> n >> m;
  long long sum = 0;
  for (int i = 0; i < n; i++) {
    long long k;
    cin >> k;
    long long r1 = k % m;
    long long r2 = r1 * r1 % m;
    sum = (sum + r2) % m;
  }
  if (sum % m == 0) {
    cout << "Yes" << endl;
  } else
    cout << "No" << endl;
  return 0;
}
