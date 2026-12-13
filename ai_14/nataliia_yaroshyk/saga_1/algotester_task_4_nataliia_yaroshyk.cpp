#include <iostream>
using namespace std;

int main(){
    long long m, n, k;
    cin >> n >> m >> k;

    long long usedMembers = 1;
    long long currentSum = 0;
    long long i = 0;

    // 8. В коді використаний do while цикл - для гарантованої обробки першої урни та обходу всіх m урн
    do{
        long long a;
        cin >> a;

        if(currentSum + a <= k){
            currentSum += a;
        }else{
            usedMembers++;
            currentSum = a;
        }
        i++;
    }while(i < m);

    if(usedMembers <= n){
        cout << n - usedMembers;
    }else{
        cout << "-1";
    }
    return 0;
}