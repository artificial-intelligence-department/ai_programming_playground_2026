#include <iostream>
using namespace std;
const int Max=4;
enum Choice{WhithoutGlut=1, WhithoutLact=2, Vegan=4, Organic=8};

int main(){
    int m, f;
    cin>>m;
    if(cin.fail()||m<=0){
        return 1;
    }
    cin>>f;
    if(cin.fail()|| f>15){
        return 1;
    }
    if(f==0){
        cout<<"YES"<<endl;
    }
    int bit=m;
    for(int i=3; i>=0; i--){
        bit=((m>>i)&1);
        cout<<bit;
    }
    cout<<endl;
    for(int i=3; i>-0; i--){

    }

    int count=0;
    if(m-8>=0){
        m=m-8;
        count++;
        if(m-4>=0){
            m=m-4;
            count++;
            if(m-2>=0){
                m=m-2;
                count++;
                if(m-1>=0){
                    m=m-1;
                    count++;
                }
            }
        }

    }
    cout<<count<<endl;
    return 0;
}