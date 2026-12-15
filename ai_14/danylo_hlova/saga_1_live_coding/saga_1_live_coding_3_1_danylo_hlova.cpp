#include<iostream>
using namespace std;

int main(){
    int n, age, day,card,lim=0,r=0;
    if(!(cin>>n)|| n>1000000){
        cout<<"неправильний ввід суми, спробуйте ще раз"<<endl;
        return 1;
    }

    if(!(cin>>age)|| age<0 || age>120){
        cout<<"неправильний ввід віку, спробуйте ще раз"<<endl;
        return 1;

    }
    if(!(cin>>card)|| card<0|| card>1){
        cout<<"неправильний ввід наявності карти, спробуйте ще раз"<<endl;
        return 1;
    }

     if(!(cin>>day)|| day<1 || day>7){
        cout<<"неправильний ввід дня тижня, спробуйте ще раз"<<endl;
        return 1;
    }

    if(age<12 || age>60){
        r+=n*10/100;
        lim+=10;
    }
    if(card==1){
        r+=n*3/100;
        lim+=3;
    }
    if(n>=100000){
        r+=n*2/100;
        lim+=2;
    }

    switch(day){
        case 6:
        
        if(lim+5<15){
            lim+=5;
            r+=n*5/100;
        }
        break;
        case 7:
 
        if(lim+5<15){
            lim+=5;
            r+=n*5/100;
        }
        break;

    }
    cout<<lim<<endl;
    cout<<r<<endl;
    cout<<n-r<<endl;
    

    

}