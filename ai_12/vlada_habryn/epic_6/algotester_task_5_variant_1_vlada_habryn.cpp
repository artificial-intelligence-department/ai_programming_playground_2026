#include <iostream>
using namespace std;
int main(){
    unsigned long long a;
    int n;
    cin>>a>>n;
    for(int i=0;i<n;i++){
        int r,c;
        cin>>r>>c;
        r-=1;
        c-=1;
        for(int j=0;j<8;j++){
            int pos=r*8+j;
            a=a^(1ULL<<pos);
        }
        for(int j=0;j<8;j++){
            if(j!=r){
                int pos=j*8+c;
                a=a^(1ULL<<pos);
            }
        }
    }
    cout<<a;
    return 0;
}
