#include <iostream>
using namespace std;

int main(){
    int sum;
    int age;
    int card;
    int day;
    if(!(cin >> sum) || sum<0 || sum>1000000){
        cout << "Значення суми має бути цілим числом не менше 0 і не більше 1000000" << endl;
        return 0; 
    }
    if(!(cin >> age) || age<0 || age>120){
        cout << "" << endl;
        return 0;
    }
    if(!(cin >> card) || (card !=1 && card !=0)){
        cout << "" << endl;
        return 0;
    }
    if(!(cin >> day) || day<1 || day>7){
        cout << "" << endl;
        return 0;
    }

    int znyzhka=0;
    if(sum>=100000){
        if(znyzhka<15){
            znyzhka+=2;
        }
        else{
            znyzhka=15;
        }
    }
    if(age <= 12 || age>60){
        if(znyzhka<15){
            znyzhka+=10;
        }
        else{
            znyzhka=15;
        }
    }
    if(card == 1){
        if(znyzhka<15){
            znyzhka+=3;
        }
        else{
            znyzhka=15;
        }
    }
    const int punkt=day;
    switch(punkt)
    {
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        case 4:
            break;
        case 5:
            break;
        case 6:
            if(znyzhka<15){
                znyzhka+=5;
            }
            else{
                znyzhka=15;
            }
            break;
        case 7:
            if(znyzhka<15){
                znyzhka+=5;
            }
            else{
                znyzhka=15;
            }
            break;
    }
            
    int sumaznyzhky=(int)sum*znyzhka/100;
    int splatyty=sum-sumaznyzhky;
    cout << znyzhka << endl;
    cout << sumaznyzhky << endl;
    cout << splatyty << endl;
    return 0;
}