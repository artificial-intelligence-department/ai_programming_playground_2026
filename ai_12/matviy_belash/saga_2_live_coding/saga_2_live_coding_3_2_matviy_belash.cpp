#include <iostream>

using namespace std;

int lic(int* x, int a, int min){

    if(x[a-1] >= min){
        return 1;
    }
    return (a/2) + lic(x, a/2, min);

}

int main(){

    int n = 0, X = 0;
    cin >> n;
    if(cin.fail() || n < 1 || n > 2000) return 0;
    cin >> X;
    if(cin.fail() || X < 1 || X > 1000) return 0;

    int w[n];
    for(int i =0; i < n; i ++){
        cin >> w[i];
        if(cin.fail() || w[i] < 1 || w[i] > 1000) return 0;
    }



    return 0;
}