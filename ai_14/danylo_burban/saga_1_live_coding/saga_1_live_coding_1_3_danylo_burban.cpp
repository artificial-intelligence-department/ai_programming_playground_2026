#include <iostream>

using namespace std;

int main(){
    long long sum;
    int age;
    int isCard;
    int day;
    if(!(cin>>sum)||sum<0||sum>1000000){
        return 0;
    }
    if(!(cin>>age)||age<0||age>120){
        return 0;
    }
    if(!(cin>>isCard)||isCard<0||isCard>1){
        return 0;
    }
    if(!(cin>>day)||day<1||day>7){
        return 0;
    }
    int discSum=0;
    if(age<=12||age>=60){
        discSum+=10;
    }
    switch (day)
    {
    case 6:
    case 7:
        discSum+=5;
        break;
    
    default:
        break;
    }
    if(isCard==1){
        discSum+=3;
    }
    if((sum/100)>=1000){
        discSum+=2;
    }
    if(discSum>=15){
        discSum=15;
    }
    cout<<discSum<<endl<<sum*discSum/100<<endl<<sum-sum*discSum/100;
    return 0;
}