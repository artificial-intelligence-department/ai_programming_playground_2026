#include <iostream>

using namespace std;

int int_size(int a) {
    int cnt = 0;
    while (a > 0) {
        a /= 10;
        cnt++;
    }
    return cnt;
}

void compress(char* s, char* new_s, int& i, int& curr_pos, int& max_cnt, char& best_char) {
    int cnt = 1;

    for (i = 1; s[i] != '\0'; i++) {
        if (s[i] != s[i - 1]) {
            if (cnt > max_cnt) { max_cnt = cnt; best_char = s[i - 1]; }
            new_s[curr_pos++] = s[i - 1];
            int is = int_size(cnt);
            for (int j = curr_pos + is - 1; j >= curr_pos; j--) {
                new_s[j] = cnt % 10 + '0';
                cnt /= 10;
            }
            curr_pos += is;
            cnt = 0;
        }
        cnt++;
    }

    if (cnt > max_cnt) { max_cnt = cnt; best_char = s[i - 1]; }
    new_s[curr_pos++] = s[i - 1];
    int is = int_size(cnt);
    for (int j = curr_pos + is - 1; j >= curr_pos; j--) {
        new_s[j] = cnt % 10 + '0';
        cnt /= 10;
    }
    curr_pos += is;
    cnt = 0;
}

void zBogom() {
    char* s = new char[1010];
    scanf("%s", s);

    char* new_s = new char[1010];
    int i;
    int curr_pos = 0;
    int max_cnt = 0;
    char best_char;

    compress(s, new_s, i, curr_pos, max_cnt, best_char);

    printf("%s\n", new_s);
    printf("%c %d\n", best_char, max_cnt);
    printf("%s\n", (curr_pos < i ? "YES" : "NO"));
    delete[] s;
    delete[] new_s;

}

int main() {
    int t = 1;
    while (t--) {
        zBogom();
    }

    return 0;
}