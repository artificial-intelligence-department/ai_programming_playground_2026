#include<iostream>

using namespace std;

int main(){
    int n , L;
    cin >> n;
    cin >> L;

    int a[2000];

    for(int i = 0;i < n;i++){
        cin >> a[i];
    }

    int maxSum = 0;
    int maxCount = 0;
    int start = 0;

    for(int i = 0; i < n;i++){
        int sum = 0;
        int count = 0;

        for(int j = i;j < n;j++){
            sum += a[j];

            if(sum > L){
                break;
            }

            count++;

            if(count > maxCount){
                maxCount = count;
                start = i + 1;
                maxSum = sum;
            }
        }
    }

    cout << maxCount << " " << start << endl;
    cout << maxSum <<endl;

    return 0;
}