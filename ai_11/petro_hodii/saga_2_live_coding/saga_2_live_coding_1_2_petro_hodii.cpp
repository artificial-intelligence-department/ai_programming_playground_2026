#include <cstdio>
#include <iostream>

using namespace std;

void calcDosa(int* mas, int M, int n, int idx){
    if(idx == n){return;}
    if((mas[idx-2]+mas[idx-1]) >= M){
        mas[idx] = M;
        calcDosa(mas, M, n, idx+1);
    }
    else{
        mas[idx] = (mas[idx-2]+mas[idx-1]);
        calcDosa(mas, M, n, idx+1);
    }
}

int main(){
    int a,b,M,n;
    if(!scanf("%d", &a)){return 1;}
    if(!scanf("%d", &b)){return 1;}
    if(!scanf("%d", &M)){return 1;}
    if(!scanf("%d", &n)){return 1;}

    int* mas = new int[n];
    mas[0] = a;
    mas[1] = b;

    if(n == 1){
        cout << a << endl << a << endl;
        if(a == M){
            cout << 1 << endl;
            return 0;
        }
        else{
            cout << 0 << endl;
            return 0;
        }
    }

    calcDosa(mas, M, n, 2);
    cout << mas[n-1] << endl;
    int sum = 0;
    int dayInd = 0;
    for(int i = 0; i < n; i++){
        sum+=mas[i];
    }
    for(int i = 0; i < n; i++){
        if(mas[i] == M){
            dayInd = i+1;
            break;
        }
    }
    cout << sum << endl << dayInd << endl;

    delete[] mas;
    return 0;
}