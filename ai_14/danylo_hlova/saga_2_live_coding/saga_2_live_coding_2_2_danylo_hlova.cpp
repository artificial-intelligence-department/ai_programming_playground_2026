#include<iostream>
using namespace std;
int main(){
   int n,l;
   int a[2000];
   while(!(cin>>n>>l)||n<1||n>2000||l<1||l>1000000){
    cout<<"помилка вводу. спробуйте ще раз"<<endl;
    cin.clear();
    cin.ignore(10000,'\n');
   }
   for(int i=0;i<n;i++){
    while(!(cin>>a[i])||a[i]<1||a[i]>10000){
        cout<<"помилка вводу масиву чисел. спробуйте ще раз"<<endl;
        cin.clear();
        cin.ignore(10000,'\n');
    }
   }
   int start=0;
   int sum=0;
   int maxleng=0;
   int maxsum=0;
   int j=0;
   for(int i=0;i<n;i++){
        while(sum+a[i+j]<=l){
        sum+=a[i+j];
        if(i+j<n) j++;
        else break;

        }
        if(j>maxleng){
            maxleng=j;
            start=i;
            maxsum=sum;
        }
        sum=0;
        j=0;
   }
   if (start!=0){
    start++;
   }
   cout<<maxleng<<" "<<start<<endl;
   cout<<maxsum<<endl;
}