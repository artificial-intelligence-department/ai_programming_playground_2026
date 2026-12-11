/* 
Petro Stetsiuk 
AI-12 
Task - Ім'я судженого
*/
#include <iostream>
#include <string>
using namespace std;
int main() {
    string word, name;
    cin >> word >> name;

    int cnt[128] = {0};     // одновимірний масив: скільки разів є кожна літера

    // Цикл while рахує літери сказаного слова
    int i = 0;
    while (i < word.length()) {
        cnt[word[i]]++;
        i++;
    }

    string res = "YES";
    // Цикл for перевіряє, чи вистачає літер для кожного символу імені
    for (int j = 0; j < name.length(); j++) {
        char c = name[j];
        if (cnt[c] > 0) {
            cnt[c]--;           // використали одну літеру
            continue;           // переходимо до наступної
        }
        res = "NO";             // літери не вистачило
        break;                  // далі перевіряти немає сенсу
    }

    cout << res << endl;
}