#include <cstdio>

int toDec(char a, char b){
    int dec = 0;
    dec += ((a <= '9') ? (a - '0') : (a - 'A' + 10));
    dec = (dec * 16) + ((b <= '9') ? (b - '0') : (b - 'A' + 10));
    return dec;
}

int main(){
    char hex[9];
    if(scanf(" %s", hex) != 1)return 0;
    for(int i = 0; i<8; i++){
        if(!(hex[i] >= '0' && hex[i] <= '9') && !(hex[i] >= 'A' && hex[i] <= 'F'))return 0;
    }
    hex[8] = '\0';
    int shelf = toDec(hex[0], hex[1]);
    int amount = toDec(hex[2], hex[3]);
    long long kop = 256 * toDec(hex[4], hex[5]) + toDec(hex[6], hex[7]);
    double hrn = kop / 100.0;
    int choice = (kop/10000) % 10;
    
    printf("%d %d\n", shelf, amount);
    printf("%.2f\n%.2f\n", hrn, (hrn * amount));
    switch(choice){
        case 0:printf("%s\n", "CHEAP");
        break;
        case 1:
        case 2:printf("%s\n", "MEDIUM");
        break;
        case 3:
        case 4:
        case 5:printf("%s\n", "PREMIUM");
        break;
        default:printf("%s\n", "LUXURY");
        break;
    }
    return 0;
}