#include <iostream>
#include <cmath>
using namespace std;
int NSD(int a,int b){
    int r=b;
    b=abs(a%b);
    a=r;
    if(b==0){
        return a;
    }
    
    return NSD(a,b);
    
}

int main(){

    int n;
    if(!(cin>>n)||n<1||n>100){
        return 0;
    }
    int *arr=new int[n];
    int x;
    for (int i = 0; i < n; i++)
    {
         if(!(cin>>x)||x<1||x>1000000000){
        return 0;
        }else{
            arr[i]=x;
        }       
    }
    int currentNSD=0;
    for (int i = 0; i < n; i++)
    {
        
        if(currentNSD==0){
            currentNSD=(arr[i],arr[i+1]);
        }else{
            currentNSD=(currentNSD,arr[i+1]);
        }
        
    }
    cout<<currentNSD;
    
    
    delete[] arr;
}