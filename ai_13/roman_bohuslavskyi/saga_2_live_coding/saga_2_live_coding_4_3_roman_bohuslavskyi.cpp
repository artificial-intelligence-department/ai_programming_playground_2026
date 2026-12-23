#include <iostream>
#include <cstdio>
#include <cstring>

using namespace std;

int main() {
    char* word = new char[1001];
    char* final = new char[1001];

    scanf("%s",word);

    int startLen = 0;
    int i = 0;
    while (word[i]) {
        i++;
        startLen++;
    }

    i = 0;
    while (word[i]) {
        char current;
        int count=1;

        current = word[i];

        printf("%c", word[i]);
        final[i] = word[i];
        int j = i;
        while (word[j] == word[j+1]) {
            count++;
            j++;
        }
        printf("%d", count);
        
        strcat(final, );
        i += count;
    }
    printf("\n");


    int finalLen = 0;
    i = 0;
    while (word[i]) {
        i++;
        finalLen++;
    }

    (startLen == finalLen) ? printf("NO") : printf("YES");


    delete[] word;
    delete[] final;
}