#include <iostream>
#include <string>
using namespace std;
    // [Вимога 6] Одновимірні масиви: стек позицій "(" та списки позицій пар дужок
int pos[100001], open[100001], close[100001];  
int main() {
string s;
int count = 0, top = -1;
cin >> s;
for (int i = 0; i < s.size(); i++) {
    if (s[i] == '(') {
        top++;
        pos[top] = i + 1;
        } else if (s[i] == ')') {
        // [Вимога 11]  break: зайва ')' без пари, далі рахувати не можна
            if (top < 0) break;
            open[count] = pos[top];
            close[count] = i + 1;
            top--;
            count++;
        }
    }
cout << count << endl;
for (int i = 0; i < count; i++)
    cout << open[i] << " " << close[i] << endl;
return 0;
}