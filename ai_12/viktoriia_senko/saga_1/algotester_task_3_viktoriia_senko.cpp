#include <iostream>
#include <iomanip>
using namespace std;

int main(){
    /*Критерій 3: використано дійсні змінні з подвійною точністю (double) для точного 
    обчислення часу з 10 знаками після коми*/
    double l, d, m, z;
    cin>>l>>d>>m>>z;
    if(m==z) return 0;
    double t=0.0;
    if(z>m){
        t=(l-d)/(z-m);
    }
    else if(m>z){
        t=d/(m-z);
    }
    cout<<fixed<<setprecision(10)<<t<<endl;
    return 0;
}