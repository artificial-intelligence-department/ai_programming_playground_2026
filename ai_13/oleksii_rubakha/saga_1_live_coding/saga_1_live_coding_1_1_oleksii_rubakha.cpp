#include <iostream>
#include <string>
#include <algorithm>

std::string toBin(int n){
    std::string s;
    while(n!=0){
        s += n%2 + '0';
        n/=2;
    }
    std::reverse(s.begin(), s.end());
    return s;
}

int main(){

    int m, f; std::cin >> m >> f;
    std::string mBin = toBin(m);
    std::string fBin = toBin(f);
    std::cout<<mBin<<" "<<fBin;
    int count = 0;
    for (int i = 0; i<mBin.length(); i++) 
        if(mBin[i] == fBin[i]) count++;

    std::cout<<count;

    return 0;
}