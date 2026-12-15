#include <iostream>
#include <cstdio>
#include <cstring>

using namespace std;

void toBinary(int n, int& onesCont, char* txt) {
    char result[32] = "";
    int cnt = 0;
    for (int i = 31; i >= 0; i--) {
        if (n>>i & 1) {
            cnt++;
            result = '1' + result;
        }
        else
    }
    
}

int main() {
    int v;
    while (scanf("%d", &v) != 1) {
        int c;
        while((c = getchar()) != '\n' && c != EOF);
    };
    printf("%04X", v);



}