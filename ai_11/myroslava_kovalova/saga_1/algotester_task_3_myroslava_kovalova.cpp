#include <iostream>
#include <string>
using namespace std;
int main(){

    int sum =0;
    string card;
    cin>>card;

    for(int i = 1; i<16; i+=2){
        sum+=card[i]-'0';
    }
    for(int i =0; i<16;i+=2){
        sum+=((card[i]-'0')*2)/10;
        sum+=((card[i]-'0')*2)%10;
    }
    if(sum%10==0 && (card.substr(0,2)=="51" || card.substr(0,2)=="52" || card.substr(0,2)=="53" || card.substr(0,2)=="54" || card.substr(0,2)=="55")){
        cout<<"VALID";
    }else cout<<"BAD";
    return 0;
}