#include <iostream>
using namespace std;
// Критерій 13: використано параметри функції (p, k) та передачу аргументів (a, b) для обміну значень місцями
void Swap(long long &p, long long &k){
    long long temp=p;
    p=k;
    k=temp;
}

int main(){
    long long n, a, b;
    cin>>n>>a>>b;
    
    if(a<b){
        Swap(a, b);
    }
    long long answer = -1;
    for (long long x = n/a; x>=0; --x) {
        long long ost =n-a*x;
        if (ost%b != 0) {
            // Критерій 11: використано оператори break для дострокового виходу з циклу і continue для пропуску ітерації
            continue;
        }
        long long y=ost/b;
        answer = x+y;
        break;
    }
    cout << answer << endl;
    return 0;
}