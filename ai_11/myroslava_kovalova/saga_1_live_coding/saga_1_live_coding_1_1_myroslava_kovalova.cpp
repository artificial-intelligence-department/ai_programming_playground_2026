#include <iostream>

using namespace std;

int main(){
    int m, f;
    do{
        cin>>m>>f;
    }while(cin.fail());
    bool posible = 1;
    int arr_m[4]={};
    int arr_f[4]={};
    int count_good = 4;
    for (int i = 0; i<4; i++){
        if (((f>>i)&1)!=0){
            arr_f[3-i]=1;
        }else{
           arr_f[3-i]=0; 
        }
        if (((m>>i)&1)!=0){
            arr_m[3-i]=1;
        }else{
           arr_m[3-i]=0; 
        }
    }

    for (int i = 0; i<4; i++){
        if (((((f>>i)&1)!=0)&&(((m>>i)&1)==0)) || ((((f>>i)&1)==0)&&(((m>>i)&1)!=0))){
            posible = 0;
            count_good--;
        }
    }
    for (int i = 0; i<4; i++){
        cout<<arr_m[i];
    }
    cout<<"\n"<<count_good;
    if(posible){
        cout<<"\nYES\n";
    }else{
        cout<<"\nNO\n";
    }
    for (int i = 0; i<4; i++){
        cout<<arr_f[i];
    }

}