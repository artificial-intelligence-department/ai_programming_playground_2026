#include <iostream>

using namespace std;



void enterNum(int &a){
    while (!(cin >> a) || a < 0 || a > 16){
        cout << "Введіть число більше-рівне за 0 та <=15\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

int main(){
    int a, b;
    enterNum(a);
    enterNum(b);
    enum bits {withoutGluten = 1, withoutLactose = 2, vegan = 4, organic = 8};

    int result = 0;
    if (a & 1){
        result += bits::withoutGluten;
    }
    a >>= 1;
    if (a & 1){
        result += bits::withoutLactose;
    }
    a >>= 1;
    if (a & 1){
        result += bits::vegan;
    }
    a >>= 1;
    if (a & 1){
        result += bits::organic;
    }
    int m[4];
    for ( int  i = 0; i < 4; i++){
        m[i] = (result >> i ) & 1;
    }
    for (int i = 3; i >= 0; i--){
        cout << m[i];
    }
    int n[4];
    for (int  i = 0; i < 4; i++){
        n[i] = (b >> i ) & 1;
    }
    int counter = 0;
    bool allGood = true;
    int same[4] = {0};
    for ( int i = 0; i < 4; i++){
        if (n[i] && m[i]) counter++;

        if ((n[i] & 1) && ((m[i] & 1) != 1)) allGood = false;
        if (n[i]) same[i] = n[i] ^ m[i];

    }

    cout << endl << counter << endl << (allGood ? "YES": "NO") << endl;
        for (int i = 3; i >= 0; i--){
        cout << same[i];
    }
    return 0;
}