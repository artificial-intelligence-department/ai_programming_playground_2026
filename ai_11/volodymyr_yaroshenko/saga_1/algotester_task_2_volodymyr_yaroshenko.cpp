#include <iostream>
#include <string>
using namespace std; 

int main() {
int n, K =0, V=0;
int scoreV = 0, scoreK = 0;
string s;
cin >> n >> s;
for(int i =0; i<s.size(); i++) {
    if(s[i] == 'V') V++;
    else K++;
    if((V >= 11 && V-K >=2) || (K >= 11 && K-V >=2)) {
        if(V > K) {scoreV++;}
        else {scoreK++;}
        V = 0, K = 0;
    } 
}
cout << scoreK << ":" << scoreV << endl;
if(K != 0 || V != 0) cout << K << ":" << V;
    return 0;
}