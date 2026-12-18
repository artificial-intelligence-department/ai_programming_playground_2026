#include <iostream>
using namespace std;

int cheapest(int n, char p[]){ 
    int sum = 0; 
    for(int i = 0; i < n; i++){
        int min = p[i];
        if(p[i+1] < p[i]){
            min = p[i+1];
        }
        sum += p[i];
    }
    return sum;
}

int main(){
    int sum = 0;
    int n;
    cin >> n;
    char p[n];

    for(int i = 0; i < n; i++){
        cin >> p[i];
    }

    cout << cheapest(n, p) << '\n';
    return 0;
}