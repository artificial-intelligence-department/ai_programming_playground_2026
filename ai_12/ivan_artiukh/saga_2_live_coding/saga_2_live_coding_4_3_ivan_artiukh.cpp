#include <cstdio>
#include <cstring>
using namespace std;

void compress(char *input, char *final, char &max_digit, int &max_streak){
    int len = strlen(input);
    int streak = 1;
    char prev = input[0];
    for(int i = 1; i < len; i++){
        if(prev == input[i]){
            streak++;
        }
        else{
            if(streak > max_streak){
                max_streak = streak;
                max_digit = prev;
            }
            char tmp[6];
            sprintf(tmp, "%c%d", prev, streak);
            strcat(final, tmp);
            prev = input[i];
            streak = 1;
        }
    }
    if(streak > max_streak){
        max_streak = streak;
        max_digit = prev;
    }
    char tmp[6];
    sprintf(tmp, "%c%d%c", prev, streak, '\0');
    strcat(final, tmp);
}

int main(){
    char *input = new char[1001];
    char *final = new char[2001];
    scanf(" %1000s", input);
    int max_streak = 0;
    char max_digit;
    compress(input, final, max_digit, max_streak);
    printf("%s\n", final);
    printf("%c %d\n", max_digit,max_streak);
    if(strlen(input) > strlen(final)){
        printf("YES\n");
    }
    else printf("NO\n");
    delete[] input;
    delete[] final;
    return 0;
}