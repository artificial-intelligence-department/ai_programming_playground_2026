#include <iostream>

using namespace std;

int main(){
    int n, L;
    cin >> n >> L;
    int t[2001];

    for (int i = 0; i<n; i++){
        cin >> t[i];
    }

    int bestlen = 0;
    int bestStart = 0;
    long long bestSum = 0;

    for (int i = 0; i<n; i++){
        long long curSum = 0;
        int curLen = 0;
        for (int j = i; j<n; j++){
            curSum += t[j];
            if (curSum > L){
                break;
            }
                curLen = j - i + 1;
            if (curLen > bestlen){
                bestlen=curLen;
                bestStart = i;
                bestSum = curSum;
            }
        }
    }
    if (bestStart == 0 && bestlen == 0){
        cout << 0 << " " << 0 << endl;
    }
    else{
        cout << bestlen << " " << bestStart + 1 << endl;
    }
    cout << bestSum;

    return 0;
}