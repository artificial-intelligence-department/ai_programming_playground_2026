#include <iostream>

using namespace std;

int main(){
    int c;
    cin >> c;

    if(cin.fail() || c < 0 || c > 65535){
        cout << "Неприпустимий ввід (ціле число від 0 до 65535)";
        return 0;
    }
    printf("%04X\n", c);

    int a, b;
    a = (c >> 8);
    b = c - a*16*16;
    int control;
    control = a ^ b;
    printf("%02X\n", control);

    int sum = 0;
    for(int i = 0; i < 16; i++){
        sum = sum + ((c >> i) & 1);
    }
    if(sum%2 == 0){
        cout << "EVEN" << endl;
    } else {
        cout << "ODD" << endl;
    }

    printf("%02X%02X\n", b, a);
}