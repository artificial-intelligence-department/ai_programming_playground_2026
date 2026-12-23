#include <iostream>
using namespace std;

int main(){
    int n ,L;
    cin>>n>>L;
    int a[2000];
    for(int i=0;i<n;i++){
        cin>>a[i];
    }
    int start=1;
    int bestStart=0;
    int max=0;
    int sum=0,count=0,maxCount=0;
    for(int i=0;i<n;i++){
        if(sum+a[i]<=L){
            sum+=a[i];
            if(max<sum){
            max=sum;
            bestStart=start;
        }
            count++;
            if(maxCount<count){
                maxCount=count;
            }
        }
        else if(sum+a[i]>L && a[i]<L){
            sum=a[i];
            start=i+1;
            count=1;
        }  
    }
    cout<<maxCount<<" "<<bestStart<<endl<<max;
    return 0;
}