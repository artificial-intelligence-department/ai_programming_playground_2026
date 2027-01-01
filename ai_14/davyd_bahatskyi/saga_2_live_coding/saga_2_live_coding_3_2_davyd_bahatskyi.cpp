#include <iostream>
using namespace std;

int recSum(const int arr[], int X, int i=0) {
    int sum=0;
    if (arr[i]<X) {
        return 0;
    }

    sum+=arr[i];
    return sum+recSum(arr, X, i+1);
}
void binSearchFirst(const int arr[], int n, int X) {
    int diff=1,size=n;
    while ((float)diff<(float)n/2) {
        diff*=2;
    }
    while (diff>0) {
      if (arr[n]>X) {
        n = (n+diff>size)?size:n+diff;
      } else {
        n = (n-diff<0)?0:n-diff;
      }
        diff=diff/2;
    }

    if (arr[n]>X) {
        n += 1;
    }

    if (arr[n]!=X) {
        cout<<0<<'\n';
    } else {
        cout<<n+1<<'\n';
    }
}
void binSearchtotal(const int arr[], int n, const int X) {
    int diff=1;
    int size=n;
    while ((float)diff<(float)n/2) {
        diff*=2;
    }
    while (diff>0) {
        if (arr[n]<X) {
          n = (n - diff < 0) ? 0 : n - diff;
        } else {
          n = (n + diff > size) ? size : n + diff;
        }
        diff/=2;
    }
    if (arr[n-1]==X) {
        n -= 1;
    }
    if (arr[n]!=X) {
        cout<<0<<'\n';
    } else {
        cout<<n+1<<'\n';
    }
}

int main() {
    int n=1,X=1;
    while(!(cin>>n>>X)||n<1||n>2000||X<1||X>1000) {
        cout<<"Помилка введеня\n";
    }
    int arr[2000]={};

    for (int i=0; i<n; ++i) {
        while(!(cin>>arr[i])||arr[i]<1||arr[i]>1000) {
        cout<<"Помилка введеня\n";
        }
    }

    binSearchtotal(arr, n, X);
    binSearchFirst(arr, n, X);
    cout<<recSum(arr,X)<<"\n";

    return 0;
}