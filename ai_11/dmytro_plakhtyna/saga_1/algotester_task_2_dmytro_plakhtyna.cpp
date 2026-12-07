#include <iostream>
using namespace std;
// рекурсивна функція — сума цифр числа = остання цифра + сума цифр решти числа
    int sum(int x) {
    if(x == 0) return 0;
        return x % 10 + sum(x / 10);
}
// параметри та аргументи функції — число s передається у функцію для перевірки, чи воно щасливе
bool lucky(int s) {
      return s == 4 || s == 7 || s == 44 || s == 47;
    }
int main() {
    int n;
    cin >> n;
    int count = 0;
    for(int i = 1; i <= n; i ++) {
          if(lucky(sum(i)))
          count++;
    }
    
    cout << count;
}