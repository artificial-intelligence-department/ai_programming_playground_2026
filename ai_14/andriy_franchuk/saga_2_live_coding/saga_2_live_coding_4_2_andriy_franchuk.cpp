#include<iostream>

using namespace std;

int main(){
    int n;
    long long p;
    long long S[1000];
    bool check[1000];
    cin >> n >> p;
    if(n > 1000 || n < 1 || p < 0 || p > 1000000){
        return 0;
    }
    for(int i = 0; i < n; i++){
        long long x;
        cin >> x;
        if(x < 0 || x > 1000000){
            return 0;
        }
        S[i] = x;
        check[i] = 0;
    }
    long long sum = 0;
    for(int i = 0; i < n; i++){
        int min = 9999999;
        int ind = 0;
        for(int j = 0; j < n; j++){
            if(abs(S[j]-p) < min && !check[j]){
                min = abs(S[j]-p);
                ind = j;
            }
        }
        sum += abs(S[ind]-p);
        p = S[ind];
        cout << ind + 1 << " ";
        check[ind] = 1;
    }
    cout << endl;
    cout << sum << endl;
}