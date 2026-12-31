#include <iostream>
#include <cstring>
using namespace std;

void shorts(char* line, char* &short_line) {
    for(int i =0; i<strlen(line)-1; i++) {
        int j =1;
        int count =1;
        if(line[i] == line[i+1]) {
            count++;
        }
        else {
            short_line[j] = line[i];
            short_line[j++] = count;
            count = 1;
            j++;
        }

    }
}


int main() {
    char* line = new char[1001];
    scanf("%s", line);
    char* short_line = new char[1001];
    shorts(line, short_line);
    printf("%s", short_line);
    return 0;
}