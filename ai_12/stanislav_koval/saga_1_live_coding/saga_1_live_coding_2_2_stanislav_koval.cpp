#include <iostream> 
using namespace std;

int search(int* p, int i){
    int min = p[i];
    int n = 2;
    i--;
    while (n>0){
        if(p[i]<min){
            min = p[i];
        }
        n--;
    }
    return min;
}

int main() {
    int n;
    cout << "Введіть n: ";
    cin >> n;
    if (n<1 || n>5000){
        return 0;
    }
    cout << "Введіть n цін: ";
    int p[n];
    for (int i = 0; i<n; i++){
        cin>>p[i];
        if (p[i]>1000000 || p[i]<1){
            return 0;
        }
    }

    int sum = 0;
    int disc = 0;
    for (int i = 1; i < n+1; i++){
        sum+=p[i-1];
        if (i%3==0){
            if (search(p,i-1)>10000){
                disc+=10000;
            }
            else {
                disc +=search(p, i-1);
            }
        }
    }
    cout << sum-disc << endl;
    cout << disc << endl;
}