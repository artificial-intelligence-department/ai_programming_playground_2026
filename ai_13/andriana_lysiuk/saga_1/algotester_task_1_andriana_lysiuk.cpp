#include <iostream>

using namespace std;

int main(){
    int n;
    long long k;
    cin >> n >> k;

    //вимога 6: одновимірний масив для зберігання коефіцієнтів загостреності зубів
    long long a[100005];
    for(int i = 0; i < n; i++){
        cin >> a[i];
    }

    int maxStreak = 0;
    int currentStreak = 0;
    int i = 0;

    //вимога 9: цикл while для послідовного проходу по масиву зубів
    while(i < n){
        if(a[i] < k){
            currentStreak = 0;
            i++;
            //вимога 11: continue пропускає незагострений зуб і переходить до наступного
            continue;
        }
        currentStreak++;
        if(currentStreak > maxStreak){
            maxStreak = currentStreak;
        }
        i++;
    }
    cout << maxStreak;
    return 0;
}