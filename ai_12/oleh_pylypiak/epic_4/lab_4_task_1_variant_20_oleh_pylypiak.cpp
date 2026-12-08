/*  Lab 4 variant: 20
    group: ShI-12,team 3
    Pylypiak Oleh*/
#include <iostream>
using namespace std;

void ruhvlivo(int *a, int n, int k){
    int i=k;
    cout << "Масив по кільцю вліво: ";
    cout << a[i] << " ";
    for(i=k; i>k+1-n; i--){
        cout << a[(i+n-1)%n] << " ";
    }
    cout << endl;
}
void addZeros(int *a, int &n, const int N){
    for(int i=n-1; i>=0; i--){
        if(i%5 == 0 && n< N){
            n++;
            for(int j=n-1; j> i+1; j--){
                a[j]=a[j-1];
            }
            a[i+1]=0;
        }
    }
}
void ruhvpravo(int *a, int &n, int k){
    int i=k;
    cout << "Масив по кільцю вправо(після додавання 0): ";
    cout << a[i] << " ";
    for(i=k; i<k+n-1; i++){
        cout << a[(i+1)%n] << " ";
    }
    cout << endl;
}
int main () {
    const int N=100;
    int a[N];
    int n,k;
    cout << "Введіть розмір масиву: " << endl;
    if (!(cin>>n) || n<=0 || n>N){
        cout << "Введіть додатній розмір масиву,не більший ніж " << N << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        return 1;
    }
    cout << "Введіть значення комірок масиву: " << endl;
    for (int i=0; i<n; i++){
        cin >> a[i];
    }
    cout << "Вкажіть з якого елементу почати: " << endl;
    if (!(cin>>k) || k<0 || k>=n){
        cout << "Введіть значення не менше 0,не більший ніж " << n << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        return 1;
    }
    ruhvlivo(a, n, k);
    addZeros(a, n, N);
    ruhvpravo(a, n, k);
    return 0;
}