#include <iostream>
using namespace std;

int main(){
int sum,age,card,day;
cin>>sum>>age>>card>>day;
if((sum>1000000||sum<0)||(age<0||age>120)||(day<1||day>7)){
    cout<<"неправильний ввід";
    return 0;
}
int discount1=0;
if(age>=60 || age<=12){
discount1=10;
}
int discount2=0;
switch(day){
    case 6:
    discount2=5;
    break;
    case 7: 
    discount2=5;
    break;
    default:
    break;
}
int discount3=0;
switch (card){
    case 1:
    discount3=3;
    break;
    case 0:
    break;
}
int discount4=0;
if(sum>=1000){
discount4=2;
}
int discount=discount1+discount2+discount3+discount4;
if(discount>15){
    discount=15;
}
cout<<discount<<endl;
int sumDiscount=sum*discount/100;
cout<<sumDiscount<<endl;
int finalSum=sum-sumDiscount;
cout<<finalSum<<endl;
return 0;
}