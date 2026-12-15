#include<iostream>
#include<cstring>

using namespace std;

void frm(int n,int base,char rs[]){
    int a = 0;
    int i = 0;

    while(n > 0){

    a = n%base;
    cout << a;

    if(a >= 1 || a <= 9){
        rs[i]= a - '0';
    }
    else if( a >= 10 || a <= 16){
        rs[i]= 'A' + (a - 10);
    }
    i++;
    cout<< rs[i];
    }
}

int main(){
int n = 0;
int b = 0;

cin >> n;
cin >> b;
if(n < 0 || n > 1000000000){
    return 0;
}
if(b < 2 || b > 16){
    return 0;
}

frm(n,b,rs[]);



    return 0;
}