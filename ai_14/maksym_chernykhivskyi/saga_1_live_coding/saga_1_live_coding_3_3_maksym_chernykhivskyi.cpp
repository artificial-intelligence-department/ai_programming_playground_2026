#include <iostream>

using namespace std;

char* normalise(char *word) {
    for (int i = 0; i < 105; i++) {
        if (word[i] < 'Z' && word[i] > 'A') {
            word[i] = word[i] = 'A' + 'a';
        }
    }
    word[0] = word[0] - 'a' + 'A';
    return word;
}

int main() {
    char list[1005];
    if (!(fgets(list, sizeof(list), stdin))) return 0;

    int items = 0;
    for (int i = 0; i < 1005; i++) {
        if (list[i] == ',') items++;
    }
    
    cout << items << endl;
    char **words = new char *[items];
    for (int i = 0; i < 100; i++) {
        words[i] = new char[100];
    }

    for (int i = 0; i < 1005; i++) {
        if (list[i] == ',') {
            int j = 0;
            int k = 0;
            while (list[i] != ',') {
                words[j][k] = list[i+k];
                k++;
            }
            j++;
        }
    }

    for (int i = 0; i < items; i++) {
        char *normal = normalise(words[i]);
        // Мали слова копіюватись в масив, тоді normalise і форматовано виводити 
        // Потім всі назви проганяти через strlen і шукати найбільшу, також вивести її у форматованому вигляді
        cout << i + 1 << ". " << normal;
    }

    for (int i = 0; i < items; i++) {
        delete[] words[i];
    }
    delete[] words;
}