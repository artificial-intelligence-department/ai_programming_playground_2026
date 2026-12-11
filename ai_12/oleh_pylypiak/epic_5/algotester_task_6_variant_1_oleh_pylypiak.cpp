/*  AlgotesterLab 6v1
    group: ShI-12,team 3
    Pylypiak Oleh*/
#include <iostream>
#include <string>
using namespace std;

void quickSort(string a[], int start, int end){
    string pivot =a[(start+end)/2];
    int i=start;
    int j=end;
    while(i <=j){
        while(a[i] < pivot){i++;}
        while(a[j] > pivot){j--;}
        if(i <= j){
            string temp=a[i];
            a[i]=a[j];
            a[j]=temp;
            i++;
            j--;
        }
    }
    if(start < j) quickSort(a, start, j);
    if(end > i) quickSort(a, i, end);
}

void quickSortChars(string &s, int start, int end) {
    char pivot = s[(start + end) / 2];
    int i = start;
    int j = end;
    while (i <= j) {
        while (s[i] > pivot) { i++; }
        while (s[j] < pivot) { j--; }
        if (i <= j) {
            char temp = s[i];
            s[i] = s[j];
            s[j] = temp;
            i++;
            j--;
        }
    }
    if (start < j) quickSortChars(s, start, j);
    if (end > i) quickSortChars(s, i, end);
}

void povtorySliv(string slova[],int N, int K){
    string symvoly="";
    int count=1;
    for(int i=0; i<N; i++){
        if(i < N-1 && slova[i] == slova[i+1]){
            count++;
        }
        else{
            if(count>=K){
                symvoly+=slova[i];
            }
            count=1;
        }
    }
    if(symvoly.length() == 0){
        cout << "Empty!";
    }
    else{
        quickSortChars(symvoly, 0, (symvoly.length()-1));
        int NePovtorka=1;
        for(int i=1; i<(symvoly.length()); i++){
            if(symvoly[i] != symvoly[i-1]){
                NePovtorka++;
            }
        }
        cout << NePovtorka << endl;
        cout << symvoly[0];
        for(int i=1; i<(symvoly.length()); i++){
            if(symvoly[i] != symvoly[i-1]){
                cout << " " << symvoly[i];
            }
        }
    }
    cout << endl;
}

int main(){
    string slova[100004];
    int N,K;
    cin >> N >> K;
    for(int i=0; i<N; i++){
        cin >> slova[i];
    }
    for(int i=0; i<N; i++){
        for(int j=0; j<slova[i].length(); j++){
            if(slova[i][j] >= 'A' && slova[i][j] <= 'Z'){
                slova[i][j]+=32;
            }
        }
    }
    quickSort(slova, 0, N-1);
    povtorySliv(slova, N, K);
    return 0;
}