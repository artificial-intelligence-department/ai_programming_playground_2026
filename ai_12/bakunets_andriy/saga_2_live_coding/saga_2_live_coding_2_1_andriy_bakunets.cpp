#include <iostream>
#include <cstdio>

using namespace std;

int main(){

    long long n = 0;

    if (scanf("%X", &n) == 0 || n <= 0){  // Не пам'ятаю як правильно оформити ввід, щоб число залишилося в 16-овій системі, а не одразу перевелося в 10-ову.
        cout << "Недопустима ціна!";
        return 0;
    }

    long long nomer = n / 1000000;

    long long count = (n / 10000) % 100;

    long long price = n % 10000;

    cout << nomer << " " << count << endl;

    int grn, kop;

    grn = price / 100;
    cout << grn << ".";

    kop = price % 100;
    if (kop < 10){
        cout << "0";
    }
    cout << kop << endl;

    int all = price * count;

    int grn2 = all / 100;
    cout << grn2 << ".";

    int kop2 = all % 100;
    if (kop2 < 10){
        cout << "0";
    }
    cout << kop2 << endl;

    int category = 0;

    if (grn < 100){
        category = 1;
    }
    else if (grn >= 100 && grn <= 299){
        category = 2;
    }
    else if (grn >= 300 && grn <= 599){
        category = 3;
    }
    else if (grn >= 600){
        category = 4;
    }

    switch (category){
        default: cout << "Ціна не коректна";
            
        case(1): {   
                cout << "CHEAP";
                    break;
            }

        case(2): {   
                cout << "MEDIUM";
                    break;
            }

        case(3): {   
                cout << "PREMIUM";
                    break;
            }

        case(4): {   
                cout << "LUXARY";
                    break;
            }
        }
        
return 0;
}