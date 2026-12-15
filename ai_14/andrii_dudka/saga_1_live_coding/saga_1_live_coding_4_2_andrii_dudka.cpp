#include <iostream>

using namespace std;

int main(){
    int n, B;
    cin >> n >> B;
    int p[2005];
    for (int i = 0; i < n; i++){
        cin >> p[i];
    }
    int max = -1; long long count = 0;
    for (int i = 0; i < n; i++){
        for (int j = i + 1; j< n; j++){
            int cSum = p[i] + p[j];
            if(cSum <= B){
                if(cSum > max){
                    max = cSum;
                    count = 1;
                }else if(cSum == max){
                    count++;
                }
            }
        }
        

    }
    if(max == -1) {
            cout << "NO";
            return 0;
        }
        cout << max << "\n" << count;
}