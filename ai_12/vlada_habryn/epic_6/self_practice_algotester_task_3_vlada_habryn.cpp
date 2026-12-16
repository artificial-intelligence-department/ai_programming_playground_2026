#include <iostream>
using namespace std;
long long countSums(int n, int first, int second){
    int size = 2*n*n/4+1;
    unsigned short* counts = new unsigned short[size]();
    long long result = 0;
    for(int a=first; a<=n; a+=2){
        int start = second;
        if(first == second){
            start = a;
        }
        for(int b=start; b<=n; b+=2){
            int index = (a*a+b*b)/4;
            int add = 2;
            if(a == b){
                add = 1;
            }
            result += 2*counts[index]*add+add*add;
            counts[index] += add;
        }
    }
    delete[] counts;
    return result;
}
int main(){
    int n;
    cin>>n;
    long long result = countSums(n,2,2);
    result += countSums(n,1,2);
    result += countSums(n,1,1);
    cout<<result;
    return 0;
}

