/*
 * Завдання Алготестер №1302: "Загадкове число"
 * Автор: Багацький Давид
 * Група: ШІ-14
 */

#include <iostream>
#include <string>
using namespace std;

int main() {
  string s;
  cin >> s;

  string minNum = s;
  string maxNum = s;

  for (int i = 0; i < (int)s.size(); i++) {
    if (s[i] == '*') {
      if (i == 0) {
        minNum[i] = '1';
      } else {
        minNum[i] = '0';
      }
      maxNum[i] = '9';
    }
  }

  cout << minNum << " " << maxNum << endl;

  return 0;
}
