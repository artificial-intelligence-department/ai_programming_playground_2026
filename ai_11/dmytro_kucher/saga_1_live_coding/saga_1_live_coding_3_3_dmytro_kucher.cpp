#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;

int main () {

    char s[1000];

    fgets(s, sizeof(s), stdin);
    s[strcspn(s, "\n")] = '\0';

    char copy[1000];
    strcpy(copy, s);

    char* p = strtok(s, ",");
    int count = 0;
    while (p != nullptr) {
        count++;
        p = strtok(nullptr, ",");
    }

    char** words = new char*[count];
    for (int i = 0; i<count; i++) {
        words[i] = new char[100];
    }

    //Переписати окремі словосполучення в динамічний двовирний масив.

    

    cout << count << "\n";

    //Коли j = 0 першу букву пишем велику, далі всі інші маленькі

    for (int i = 0; i<count; i++) {
        cout << i+1 << ". ";
        for (int j = 0; j<100; j++) {
            cout << words[i][j];
        }
        cout << "\n";
    }


    for (int i = 0; i<count; i++) {
        delete[] words[i];
    }
    delete[] words;
    words = nullptr;



    return 0;
}