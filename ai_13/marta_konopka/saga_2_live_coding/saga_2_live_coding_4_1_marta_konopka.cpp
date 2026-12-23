#include <iostream>
using namespace std;


int main(){
    char chars[9];
    int w;

    cin >> chars >> w;

    int from = 0;
    int to = 0;

    for(int i = 0; i < 4; i++){
        int digit = 0;
        if(chars[i] >= '0' && chars[i] <= '9'){
            digit = chars[i] - '0';
        }
        else if(chars[i] >= 'A' && chars[i] <= 'F')
         digit = chars[i] - 'A' + 10;

          from = from * 16 + digit;
    }
    for(int i = 4; i < 8; i++){
       int digit = 0;
        if(chars[i] >= '0' && chars[i] <= '9'){
            digit = chars[i] - '0';
        }
        else if(chars[i] >= 'A' && chars[i] <= 'F')
         digit = chars[i] - 'A' + 10;

          to = to * 16 + digit;
    }

    int zon = abs((to - from)) / 1000;

    int price;

    switch(zon){
        case 0 : {
            price = 3000;
            break;
        }
        case 1:{
            price = 5000;
            break;
        }
        case 2:{
            price = 8000;
            break;
        }
        case 3: {
            price = 8000;
            break;
        }
        default: {
            price = 12000;
        }
    }
    price += w * 200;

    if(from / 1000 != to / 1000){
        price += 1500;
    }

    cout << from << " " << to << endl;
    cout << zon << endl;

    cout << price;

    return 0;
}