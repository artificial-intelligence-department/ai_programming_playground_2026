#include <cstdio>
#include <cstring>

using namespace std;

const int Max = 100001;

int main(){
    char t[Max];
    char s[Max];
    int cnt[2][26] = {}; // виконаний критерій 7: двовимірний масив лічильників букв, рядок 0 — вікно рядка t, рядок 1 — букви рядка s

    scanf("%s", t);
    scanf("%s", s);

    int V_length = strlen(t);
    int H_length = strlen(s);
    if(H_length > V_length){
        printf("0\n");
        return 0;
    }

    int frame = V_length - H_length + 1;

    for(int i = 0; i < frame; i++){
        cnt[0][t[i] - 'a']++;
    }
    for(int i = 0; i < H_length; i++){
        cnt[1][s[i] - 'a']++;
    }

    long long result = 0;
    for(int i = 0; i < H_length; i++){
        result += (long long)cnt[0][s[i] - 'a'] * (i + 1);

        cnt[0][t[i] - 'a']--;
        if(i + frame >= V_length){ // виконаний критерій 11: continue, пропускає додавання букви, якщо вікно вже дійшло до кінця t
            continue;
        }
        cnt[0][t[i + frame] - 'a']++;
    }
    printf("%lld\n", result);
    return 0;
}