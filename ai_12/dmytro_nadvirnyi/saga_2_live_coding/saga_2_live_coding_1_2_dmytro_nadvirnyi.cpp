#include <iostream>
using namespace std;

int a,b,M,n;

int dose(int day){
    if(day==1){return a;}

    if(day==2){return b;}

    int sum=dose(day-1) + dose(day-2);
    if (sum>M){return M;}
    return sum;

}

int main(){
    int day,total=0;
    int firstmax=0;
    do{cin>>a>>b>>M>>n;
    } while(a<1||b<1||a>M||b>M||M>1000||n<1||n>30);

    for(day=1; day<=n; day++){
        total+=dose(day);
        if(firstmax==0 && dose(day)==M){firstmax=day;}
    }

    cout<<dose(n)<<"\n"<< total<<"\n"<< firstmax<<"\n";

    return 0;
}