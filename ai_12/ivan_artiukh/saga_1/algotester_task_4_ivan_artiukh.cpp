#include <algorithm>
#include <iostream>

using namespace std;

struct office {
  int val = 0;
  int n = 0;
};

int main() {
  int n = 0;
  cin >> n;
  office *offices = new office[n];
  for (int i = 0; i < n; i++) {
    cin >> offices[i].val;
    offices[i].n = i + 1;
  }

  sort(offices, offices + n, [](const office a, const office b) {
    if (a.val != b.val) {
      return a.val < b.val;
    }
    return a.n < b.n;
  });

  for (int i = 0; i < n; i++) {
    cout << offices[i].n << " ";
  }
  delete[] offices;

  return 0;
}
