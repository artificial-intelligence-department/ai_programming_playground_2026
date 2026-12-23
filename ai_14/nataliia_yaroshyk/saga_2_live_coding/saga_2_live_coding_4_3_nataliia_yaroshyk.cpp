#include <iostream>
#include <cstdio>
using namespace std;

int stysnenya(char* start, char*end){
    int i = 0;
    int pos = 0;
    while(start[i] != '\0'){
        char ch = start[i];
        int count = 0;
        while(start[i] == ch){
            i++;
            count++;
        }
        end[pos++] = ch;
    }
    return pos;
}

int main(){
    char* start = new char[1001];
    char* end = new char[1001];
    scanf("%s", start);

    stysnenya(start, end);
    printf("%s\n", end);
    


    delete[] start;
    delete[] end;
    return 0;
}