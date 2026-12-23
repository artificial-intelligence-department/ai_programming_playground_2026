#include <iostream>
#include <cstdio>
using namespace std;
int sum(long long a){
    int res = 0;
    while (a > 0){
        res+= a % 16;
        a /= 16;
    }
    return res;
}
int main(){
    long long pr, b;
    while (!(cin >> pr) || pr < 1 || pr >65535){
        cout << "Введіть число >= 1 та <= 65535\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    while (!(cin >> b) || b < 1 || b >65535){
        cout << "Введіть число >= 1 та <= 65535\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
    long long a = pr * b / 1000;
    printf("%04X %04X %06X\n", pr, b, a);
    int sum1  = sum(pr) + sum(b) + sum(a);
    printf("%X\n", (sum1 % 16));
    int c = (pr < 20000 ? 1: (pr < 40000 ? 2: 3));
    switch(c){
        case 1:
            printf("BAG");
            break;
        case 2:
            printf("BOX");
            break;
        case 3:
            printf("CRATE");
            break;
    }
    return 0;

}