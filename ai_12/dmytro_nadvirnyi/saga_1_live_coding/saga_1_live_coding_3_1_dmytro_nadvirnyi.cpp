//git add saga_1_live_coding
//git commit -m "Saga 1 - live coding - Dmytro Nadvirnyi"
//git push -u origin saga_1_live_coding_dmytro_nadvirnyi 


#include <iostream> 
using namespace std;
int main(){
    int sum,age,card,day;
    cin>> sum>> age>>card>> day;
    if( sum > 1000000||sum <0||  age<0|| age> 120||  day<1|| day> 7){return 0;}
    
    int percent=0;

    if(age<=12||age>60){percent+=10;}


    switch (day)
    {
    case 6:
        percent+=5;
        break;
    
    case 7:
        percent+=5;
        break;


    default:
        break;
    }


    if(card==1){percent+=3;}
    if(sum>= 100000){percent+=2;}

    if(percent>15){percent=15;}

    cout<<percent<<endl;
    int sumOFdiscount= sum*percent/100;
    int change= sum-sumOFdiscount;
    cout<< sumOFdiscount<<endl;
    cout<<change<<endl;


    return 0;
}