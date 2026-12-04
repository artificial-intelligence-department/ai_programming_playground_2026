#include <iostream>
#include <cmath>
using namespace std;
int main(){
int n;
cin>>n;
int a[n];
// Вимога 3: використання дійсної змінної з подвійною точністю
double sum=0;
for (int i=0; i<n; i++){
cin>> a[i];
}
double R=1000000.0;
double L=-1000000.0;
double ans=0.0;
// Вимога 9: використання циклу while
while (R-L>1e-7){
    double max=0;
    double maxsum=0;
    double min=0;
    double minsum=0;
    double x=(L+R)/2.0;
        for (int i=0; i<n; i++){
            double val=a[i]-x;
            max+=val;
            if (max<0){
                max=0;
            }
            if (max>maxsum){
                maxsum=max;
            }
            min+=val;
            if (min>0){
                min=0;
            }
            if (min<minsum){
                minsum=min;
            }
        }
    double absminsum=fabs(minsum);
    if (maxsum>absminsum){
        ans=maxsum;
        L=x;
    }else{
        ans=absminsum;
        R=x;
    }
}
cout<<ans;
    return 0;
}
