#include <iostream>
using namespace std;
int main(){
    char a[8];
    int w, zone, price;
    int digit=0;
    int decimal;
    for(int i=0; i<8; i++){
        cin>>a[i];
    }
    if(!(cin>>w) || w<1 || w>1000){
        return 1;
    }
    for(int i=0; i<8; i++){
        char el=a[i];
        if(el>='0' && el<='9'){
            digit = el-'0';
        }
        else if(el>='A' && el<='F'){
            digit=10+(el-'A');
        }
        else return 1;
        decimal=decimal*16+digit;
    }

    int vidpr=decimal/(0xFFFF);
    int reciever=decimal%(0xFFFF);
    reciever-=vidpr;
    cout<<vidpr<<" "<<reciever;
    int diff=0;
    if(reciever>vidpr) diff=reciever-vidpr;
    else diff=vidpr-reciever;
    zone=diff/1000;
    int oblVid=vidpr/1000;
    int oblrec=reciever/1000;
    if(zone<0) return 1;
    cout<<endl<<zone;
    switch(zone){
        case 0: price=1000; break;
        case 1: price=5000; break;
        case 2: price=8000; break;
        case 3: price=8000; break;
        default: price=12000; break;
    }
    if(oblVid !=oblrec) price+=1500;
    cout<<endl<<price+w*200<<endl;
    return 0;
}