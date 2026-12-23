#include <iostream>
#include <cstring>

using namespace std;

long long f(const char* s, int len);

int main(){

    char track[20];
    long long w;

    if (!(cin >> track >> w)) return 0;

    int len = strlen(track);
    char s1[15], s2[15];
    int half = len / 2;
    
    for (int i = 0; i < half; i++) s1[i] = track[i];
    s1[half] = '\0';
    for (int i = 0; i < len - half; i++) s2[i] = track[half + i];
    s2[len - half] = '0';

    long long b1 = f(s1, half);
    long long b2 = f(s2, len - half);

    long long diff;
    if (b1 > b2) diff = b1 - b2;
    else diff = b2 - b1;

    long long zones = diff /1000;
    long long base_prise = 0;
    long long z_case = zones;
    if(z_case > 3) z_case = 3;

    switch (z_case) {
        case 0 : base_prise = 3000; break;
        case 1: base_prise = 5000; break;
        case 2: base_prise = 8000; break;
        case 3: default: base_prise = 12000; break;
    }

    long long reg1 = b1 / 1000;
    long long reg2 = b2 / 1000;
    long long reg_diff;
    if (reg1 != reg2 ) reg_diff = 1500;
    else reg_diff = 0;

    long long total = base_prise + w * 200 + reg_diff;

    cout << b1 << " " << b2 << "\n";
    cout << zones << "\n";
    cout << total<< "\n";

    return 0;
}

long long f(const char* s, int len){
    long long val = 0;
    for (int i = 0; i < len; i++){
        long long d = 0;
        char c = s[i];
        if (c >= '0' && c <= '9') d = c - '0';
        else if (c >= 'a' && c <= 'f') d = c - 'a' + 10;
        else if (c >= 'A' && c <= 'F') d = c - 'A' + 10;
        val = val * 16 + d;
    }
    return val;
}