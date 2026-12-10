/*
Задача: Поле чудес
Автор: Roman Lupiy
Група: ШІ-13
*/
#include <iostream>
#include <string>
using namespace std;

int main() {
    string word;
    cin >> word;

    // Тут зберігаємо різні літери, які вже зустрілися у слові.
    // Кожна така літера - це один хід Марічки.
    char usedLetters[256];
    int moves = 0;

    for (int i = 0; i < word.length(); i++) {
        int k = 0;
        // Шукаємо поточну літеру серед уже названих
        while (k < moves && usedLetters[k] != word[i]) {
            k++;
        }
        // Якщо дійшли до кінця списку, то літера нова
        if (k == moves) {
            usedLetters[moves] = word[i];
            moves++;
        }
    }

    cout << moves << endl;
    return 0;
}