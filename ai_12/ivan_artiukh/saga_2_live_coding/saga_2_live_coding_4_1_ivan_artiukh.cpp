#include<iostream>
#include<cctype>
#include <cmath>
using namespace std;

int valid(char c){
    if(isalpha(c)){
        toupper(c);
        switch(c){
            case 'A': return 10;
            case 'B': return 11;
            case 'C': return 12;
            case 'D': return 13;
            case 'E': return 14;
            case 'F': return 15;
            default: return -1;
        }
    }
    else return c - '0';
}

int main(){
    char num[8];
    for(int i = 0; i < 8; i++){
        cin >> num[i];
    }
    int sender = 0;
    for(int i = 0; i < 4; i++){
        sender = sender*16 + valid(num[i]);
    }
    int reciever = 0;
    for(int i = 4; i < 8; i++){
        reciever = reciever*16 + valid(num[i]);
    }
    int w = 0;
    cin >> w;
    cout << sender << " " << reciever << endl;
    int zones = abs((sender - reciever)/1000);
    cout << zones << endl;
    int price = 0;
    switch (zones)
    {
    case 0:
        price = 3000;
        break;
    case 1:
        price = 5000;
        break;
    case 2: 
        price = 8000;
        break;
    case 3:
        price = 8000;
        break;
    
    default:
        price = 12000;
        break;
    }
    price += w*200;
    if(sender/1000 != reciever/1000) price += 1500;
    cout << price << endl;
}