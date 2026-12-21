/*Saga 1 task 1 Variant 3 
Sofiia Chovhan*/
#include <iostream>

using namespace std;
int main(){
int sum, age, card, day;
int sale = 0;
int ksale;
cin >> sum >> age >> card >> day;
if(sum <0 ){
    return 1;
}
else if(age <0 || age >120 ){
    return 1;
}
else if(card <0 || card > 1 ){
    return 1;
}
else if(day < 1 || day > 7 ){
    return 1;
}
if(age <= 12 || age > 60){
    sale += 10;
}
switch(day){
    case 6:
    sale += 5;
    break;
    case 7:
    sale +=5;
    break;

}
if(card == 1){
    sale +=3;
}
if(sum >= 100000){
sale +=2;
}
if(sale > 15){
    sale = 15;
}
ksale = sum * sale / 100;
cout << sale << endl;
cout << ksale << endl;
cout << sum - ksale << endl;

    return 0;
}