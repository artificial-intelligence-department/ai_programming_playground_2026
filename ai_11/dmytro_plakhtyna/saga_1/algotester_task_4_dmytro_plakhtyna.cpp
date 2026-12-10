#include <iostream>
#include <string>
using namespace std;
int main() {
    string s;
   
    cin >> s;
    string mn = s, mx = s;
    int i = 0;
// оператори break і continue — break зупиняє цикл в кінці рядка, continue пропускає цифри, які не треба міняти
    while(true) {
        if(i == s.size()) break;
          if(s[i] != '*') {
          i ++;
            continue;
        }
        mx[i] = '9';
      if(i == 0) mn[i] = '1';
        else mn[i] = '0';
        i ++;
    }
    
    cout << mn << " " << mx;
}