/*
Algotester task 4_2
Перерва Олександр
ШІ-11
*/
#include <iostream>

using namespace std;

void sortArr(int a[], int n){
    for(int i = 1; i < n; i++){
        int k = a[i];
        int j = i - 1;
        while(j >= 0 && a[j] > k){
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = k;
    }
}

int subtract(int a[], int n, int b[], int m, int res[]){
    int i = 0, j = 0, k = 0;
    while(i < n && j < m){
        if(a[i] < b[j]) res[k++] = a[i++];
        else if(b[j] < a[i]) j++;
        else { i++; j++; }
    }
    while(i < n) res[k++] = a[i++];
    return k;
}

int peretyn(int a[], int n, int b[], int m, int res[]){
    int i = 0, j = 0, k = 0;
    while(i < n && j < m){
        if(a[i] < b[j]) i++;
        else if(b[j] < a[i]) j++;
        else { res[k++] = a[i]; i++; j++; }
    }
    return k;
}

int un(int a[], int n, int b[], int m, int res[]){
    int i = 0, j = 0, k = 0;
    while(i < n && j < m){
        if(a[i] < b[j]) res[k++] = a[i++];
        else if(b[j] < a[i]) res[k++] = b[j++];
        else { res[k++] = a[i]; i++; j++; }
    }
    while(i < n) res[k++] = a[i++];
    while(j < m) res[k++] = b[j++];
    return k;
}

int symSubtr(int a[], int n, int b[], int m, int res[]){
    int i = 0, j = 0, k = 0;
    while(i < n && j < m){
        if(a[i] < b[j]) res[k++] = a[i++];
        else if(b[j] < a[i]) res[k++] = b[j++];
        else { i++; j++; }
    }
    while(i < n) res[k++] = a[i++];
    while(j < m) res[k++] = b[j++];
    return k;
}

void c_out(int a[], int cnt, bool last){
    cout << cnt << endl;
    for(int i = 0; i < cnt; i++){
        if(i != 0) cout << " ";
        cout << a[i];
    }
    cout << endl;
    if(!last) cout << endl;
}

int main(){
    int n, m;
    int arr1[100], arr2[100];
    int res[200];

    cin >> n;
    for(int i = 0; i < n; i++) cin >> arr1[i];
    cin >> m;
    for(int i = 0; i < m; i++) cin >> arr2[i];
    sortArr(arr1, n);
    sortArr(arr2, m);
    int count = subtract(arr1, n, arr2, m, res);
    c_out(res, count, false);
    count = subtract(arr2, m, arr1, n, res);
    c_out(res, count, false);
    count = peretyn(arr1, n, arr2, m, res);
    c_out(res, count, false);
    count = un(arr1, n, arr2, m, res);
    c_out(res, count, false);
    count = symSubtr(arr1, n, arr2, m, res);
    c_out(res, count, true);
}