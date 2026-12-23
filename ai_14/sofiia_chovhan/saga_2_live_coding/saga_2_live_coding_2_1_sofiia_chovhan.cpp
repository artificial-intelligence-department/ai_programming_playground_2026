#include <iostream>
#include <iomanip>
using namespace std;

int main(){
unsigned long long n;

if(!(cin  >> hex >> n) || n > 0xFFFFFFFF){
    return 1;

}
int shelf = n / 0x1000000;
int quan = (n / 0x10000) % 0x100;
int price = n % 0x10000;
cout << shelf << " " << quan << endl;
cout << fixed << setprecision(2);
cout << price / 100.0 << endl;
cout << price * quan / 100.0  << endl;

int type = (price / 100) / 100;
switch (type){
    case 0:
    cout << "CHEAP";
    break;
    case 1:
    case 2:
    cout << "MEDIUM";
    break;
    case 3:
    case 4:
    case 5:
    cout << "PREMIUM";
    break;
    case 6:
    cout << "LUXURY";
    break;
    default:
    cout << "LUXURY";
}
    return 0;
}