#include <iostream>
#include <cstdio>
#include <cstring>

using namespace std;


char* f(const char* s, int len, int& out_len, char& max_char, int& max_count);

int main(){

    char buf[1200];
    if (scanf("%s", buf) != 1) return 0;

    int origin_len = strlen(buf);
    char* origin = new char[origin_len +1];
    for (int i = 0; i <= origin_len; i++) origin[i] = buf[i];

    int comp_len = 0;
    char max_c = 0;
    int max_cnt = 0;

    char* comp = f(origin, origin_len, comp_len, max_c, max_cnt);
    printf("%s\n", comp);
    printf("%c %d\n", max_c, max_cnt);
    if (comp_len < origin_len){
        printf("YES\n");
    }
    else printf("NO\n");

    delete[] origin;
    delete[] comp;

    return 0;
}

char* f(const char* s, int len, int& out_len, char& max_char, int& max_count){
    char* temp = new char[len * 2 + 10];
    int t_idx = 0;
    
    max_count = 0;
    max_char = s[0];

    int i = 0;
    while (i < len){
        char c = s[i];
        int count  =0;
        while ( i < len && s[i] == c){
            count++;
            i++;
        }

        if (count > max_count){
            max_count = count;
            max_char = c;
        }
        temp[t_idx++] = c;

        char digits[20];
        int d_idx = 0;
        int temp_count = count;
        if (temp_count  == 0) digits[d_idx++] = '0';
        else{
            while (temp_count > 0){
                digits[d_idx++] = (temp_count % 10) + '0';
                temp_count /= 10;
            }
        }   
        for ( int j = d_idx - 1; j >= 0; j--){
            temp[t_idx++] = digits[j];
        }
    }
    temp[t_idx] = '\0';
    out_len = t_idx;

    char* res = new char[out_len + 1];
    for (int k = 0; k <= out_len; k++){
        res[k] = temp[k];
    }
    delete[] temp;
    return res;
}