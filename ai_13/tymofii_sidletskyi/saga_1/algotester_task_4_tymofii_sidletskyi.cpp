#include <iostream>
#include <string>
using namespace std;
// Критерій 12 рекурсивна функція - для підрахунку кількості слова у повідомленні
int countWords(const string& s, int i) {
    if (i > (int)s.length() - 6){
        return 0;
    }
    if (s.substr(i, 6) == "TOILET"){
        return 1 + countWords(s, i + 6);
    }
    else{
        return countWords(s, i + 1);
    }
}

int main() {
    int n;
    cin >> n;

    string s;
    cin >> s;

    int count = countWords(s, 0);

    if (count >= n) cout << "YES";
    else cout << "NO";

    return 0;
}