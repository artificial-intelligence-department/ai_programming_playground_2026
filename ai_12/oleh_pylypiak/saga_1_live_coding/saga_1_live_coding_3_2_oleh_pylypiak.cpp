/* #include <iostream>
using namespace std;

int NSD(int a[], int n, int min,int m, int k, int NSDchysel, int index){
    if(index>min) return;
    if(a[m]%index==0 && a[k]%index==0){
        NSDchysel=index;
    }
    return NSD(a, n, min, m, k, NSDchysel, index+1);
}
int NSDdlyausih(char NSD2chysel[], int N, int minNSD int index){
    if(index>minNSD) return;
    if(NSD2chysel[])
}

int main(){
    int n;
    if(!(cin >> n) || n<1 || n>100){
    cout << "Кількість видів печива має бути ціле число не менше 1 і не більше 100" << endl;
    return 0;
    }
    int a[n];
    int min=2000000;
    for(int i=0; i<n; i++){
        cin >> a[i];
        if(a[i]<min){
            min=a[i];
        }
    }
    int index=0;
    int m, k;
    int NSDchysel=1;
    int N=n-1;
    char NSD2chysel[N];
    int minNSD=2000000;
    for(int i=0; i<n-1; i++){
        m=0+i;
        k=1+i;
        NSD2chysel[i]=NSD(a, n, min, m, k, NSDchysel, index);
        if(NSD2chysel[i]<minNSD){
            minNSD=NSD2chysel[i];
        }
    }
    NSDusih=1;
} */