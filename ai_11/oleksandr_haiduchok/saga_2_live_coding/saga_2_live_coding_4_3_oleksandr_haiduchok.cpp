#include <iostream>
#include <cstdio>
using namespace std;
void stys(char *word, char *&stysword){
    int len1 = strlen(word);
    int *count = new int[1001];
    for(int i = 0; i < len1; i++){
    count[word[i] - 'A']++;
}
int rah = 0;
for(int j = 0; j < 0; j++){
    if(count[j] > 0){
        rah++;
    }
}
int g = 0;
int f = 1;
for(int k = 0; k < 27;){
    if(count[k] > 1){
    stysword[g] = char(k + 'A');
    g = g + 2;
    stysword[f] = count[k];
    f = f + 2;
    }
}
int max = count[0];
for(int h = 0; h < 27; h++){
    if(max < count[h]){
        max = count[h];
    }
}
char maxlet = char(max + 'A');
printf("%s\n", stysword);
printf("%c %d\n", maxlet, max);
delete[] count;
}
int main(){
    const int N = 33;
    char *word = new char[1001];
    scanf("%s", &* word);
    char *stysword = new char[1001];
    stys(word, stysword);
    int length1 = strlen(word);
    int length2 = strlen(stysword);
    printf("%s\n", (length1 > length2)? "YES" : "NO");
    delete[] word;
    delete[] stysword;
    return 0;
}