/*  AlgotesterLab 4v1(1)
    group: ShI-12,team 3
    Pylypiak Oleh*/
#include <iostream>
#include <algorithm>
using namespace std;

void vyvid(int a[], int size){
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
    int sizeRizn = (set_difference(n, n+N, m, m+M, rizn) - rizn);
    vyvid(rizn, sizeRizn);
}

void peretyn(int n[], int N, int m[], int M){
    int spilne[100];
    int sizeSpilne=set_intersection(n, n + N, m, m + M, spilne) - spilne;
    vyvid(spilne, sizeSpilne);
}

void obyednannya(int n[], int N, int m[], int M){
    int razom[200];
    int sizeRazom=set_union(n, n + N, m, m + M, razom) - razom;
    vyvid(razom, sizeRazom);
}

void symRiznytsya(int n[], int N, int m[], int M){
    int symRizn[200];
    int sizeSym=set_symmetric_difference(n, n + N, m, m + M, symRizn) - symRizn;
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