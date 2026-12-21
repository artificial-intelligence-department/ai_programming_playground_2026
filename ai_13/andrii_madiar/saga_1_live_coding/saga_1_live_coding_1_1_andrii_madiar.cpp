#include <iostream>
using std::cin;
int toBin(int num, int &count){
    if(num == 0)return 0;
    int bin = 0;
    while(num != 0){
        bin = bin * 10 + num % 2;
        if((num % 2) == 1)count++;
        num /= 2;
    }//по факту лише не працює логіка бо треба розворот, чогось коли працював вдома виходило через %2, /=2...
    return bin;
}
int main(){
    int m, f;
    if(!(cin >> m) || m < 0 || m > 15)return 0;
    if(!(cin >> f) || f < 0 || f > 15)return 0;
    int countM = 0, binM = toBin(m, countM);
    int countF = 0, binF = toBin(f, countF);
    int un = (m & f);
    bool apreciated = (un >= f);
    int diff = f - un;
    int countDiff = 0, binDiff = toBin(diff, countDiff);
    printf("%04b\n", m);
    (printf("%d\n", (countF-countDiff)));
    (apreciated) ? (printf("YES\n")) : (printf("NO\n"));
    printf("%04b\n", diff);
    return 0;
}