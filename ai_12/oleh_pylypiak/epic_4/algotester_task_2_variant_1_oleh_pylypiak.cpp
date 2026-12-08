/*  Lab 2v1
    group: ShI-12,team 3
    Pylypiak Oleh*/
#include <iostream>
using namespace std;


int main (){
    int N, rizn, m, mmin, mmax;
    cin >> N;
    int r[N];
    for(int i=0; i<N; i++){
        cin >> r[i];
    }
    int min=r[0];
    int max=r[0];
    int min2=100001;
    int max2=-1;
    int countmin=0;
    int countmax=0;
    for(int i=0; i<N; i++){
        if(min>r[i]) min=r[i];
        if(max<r[i]) max=r[i];
    }
    for(int i=0; i<N; i++){
        if(min==r[i]) countmin++;
        if(max==r[i]) countmax++;
        if(min2>r[i] && r[i]>min) min2=r[i];
        if(max2<r[i] && r[i]<max) max2=r[i];
    }
    if (N==1){
        m=0;
        cout << m;
        return 0;
    }
    if(countmin==1) mmin=max-min2;
    else {mmin=max-min;}
    if(countmax==1) mmax=max2-min;
    else {mmax=max-min;}
    if(mmin<mmax) m=mmin;
    else {m=mmax;}
    cout << m;
    return 0;
}