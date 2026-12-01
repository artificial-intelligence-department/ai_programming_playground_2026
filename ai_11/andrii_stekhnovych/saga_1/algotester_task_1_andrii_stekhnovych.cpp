//  Andrii Stekhnovych AI-11 Task 1 Algotester
// Ім'я судженого
#include <iostream>
using namespace std;

// Створення функції
void countChars(string& s, int* letters) {
    for (int i =0; i<s.size(); i++) {
        letters[int(s[i])-int('a')]++;
    }
}
int main() {
    // Використання одновимірного масиву для підрахунку входжень букв
    int letters1[27] ={0};
    int letters2[27] ={0};
    string s1, s2;
    cin >> s1;
    cin >> s2;
    countChars(s1, letters1);
    countChars(s2, letters2);
    bool possible = true;
    // Оператор for для почленного порівняння елементів масиву
    for (int i =0; i<27; i++) {
        // Використання вказівників
        if (*(letters1+i)<*(letters2+i)) {
            possible=false;
            // Оператор break для зупинки перербору, коли хоч одна невідповідність знайдена
            break;
        }
    }
    // Використання розгалуження if
    if (possible) {
        cout << "YES";
    } else {
        cout << "NO";
    }
}