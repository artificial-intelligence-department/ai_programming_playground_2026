#include <iostream>

using namespace std;

int main(){
    int maxSum = 0;
    int maxCount = 0;
    int start = 0;
    int n, L;
    cin >> n >> L;

    int t[2000];

    for(int i = 0; i < n; i++){
        cin >> t[i];
    }

    for(int i = 0; i < n; i++){
        int sum = 0;
        for(int j = i; j < n; j++){
            sum += t[j];
            if(sum > L){
                break;
            }
            int count = j - i + 1;
            if(count > maxCount){
                maxCount = count;
                start = i + 1;
                maxSum = sum;
            }
        }
    }

    cout << maxCount << " " << start << endl;
    cout << maxSum << endl;

    return 0;
}