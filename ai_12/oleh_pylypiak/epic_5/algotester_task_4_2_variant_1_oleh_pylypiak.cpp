/*  AlgotesterLab 4v1(2)
    group: ShI-12,team 3
    Pylypiak Oleh*/
#include <iostream>
#include <algorithm>
using namespace std;

void vyvid(int a[], int size){
    sort(a, a+size);
    cout << size << endl;
    for(int i=0; i<size; i++){
        if(i>0){
            cout << " ";
        }
        cout << a[i];
    }
    cout << endl;
}
void riznytsya(int n[], int N, int m[], int M){
    int rizn[100];
    int sizeRizn=0;
    int i=0;
    int j=0;
    while(i<N && j<M){
        if(n[i]<m[j]){
            rizn[sizeRizn]=n[i];
            sizeRizn++;
            i++;
        }
        else if(n[i]>m[j]){
            j++;
        }
        else if(n[i] == m[j]){
            i++;
            j++;
        }
    }
    while(i<N){
        rizn[sizeRizn]=n[i];
        sizeRizn++;
        i++;
    }
    vyvid(rizn, sizeRizn);
}

void peretyn(int n[], int N, int m[], int M){
    int spilne[100];
    int sizeSpilne=0;
    int i=0;
    int j=0;
    while(i<N && j<M){
        if(n[i]<m[j]){
            i++;
        }
        else if(n[i]>m[j]){
            j++;
        }
        else if(n[i] == m[j]){
            spilne[sizeSpilne]=n[i];
            sizeSpilne++;
            i++;
            j++;
        }
    }
    vyvid(spilne, sizeSpilne);
}

void obyednannya(int n[], int N, int m[], int M){
    int razom[200];
    int sizeRazom=0;
    int i=0;
    int j=0;
    while(i<N && j<M){
        if(n[i]<m[j]){
            razom[sizeRazom]=n[i];
            sizeRazom++;
            i++;
        }
        else if(n[i]>m[j]){
            razom[sizeRazom]=m[j];
            sizeRazom++;
            j++;
        }
        else if(n[i] == m[j]){
            razom[sizeRazom]=n[i];
            sizeRazom++;
            i++;
            j++;
        }
    }
    while(i<N){
        razom[sizeRazom]=n[i];
        sizeRazom++;
        i++;
    }
    while(j<M){
        razom[sizeRazom]=m[j];
        sizeRazom++;
        j++;   
    }
    vyvid(razom, sizeRazom);
}

void symRiznytsya(int n[], int N, int m[], int M){
    int symRizn[200];
    int sizeSym=0;
    int i=0;
    int j=0;
    while(i<N && j<M){
        if(n[i]<m[j]){
            symRizn[sizeSym]=n[i];
            sizeSym++;
            i++;
        }
        else if(n[i]>m[j]){
            symRizn[sizeSym]=m[j];
            sizeSym++;
            j++;
        }
        else if(n[i] == m[j]){
            i++;
            j++;
        }
    }
    while(i<N){
        symRizn[sizeSym]=n[i];
        sizeSym++;
        i++;
    }
    while(j<M){
        symRizn[sizeSym]=m[j];
        sizeSym++;
        j++;   
    }
    vyvid(symRizn, sizeSym);
}

int main(){
    int N, M;
    int n[100];
    int m[100];
    cin >> N;
    for(int i=0; i<N; i++){
        cin >> n[i];
    }
    cin >> M;
    for(int i=0; i<M; i++){
        cin >> m[i];
    }
    sort(n, n+N);
    sort(m, m+M);
    
    riznytsya(n, N, m, M);
    riznytsya(m, M, n, N);
    peretyn(n, N, m, M);
    obyednannya(n, N, m, M);
    symRiznytsya(n, N, m, M);
    return 0;
}