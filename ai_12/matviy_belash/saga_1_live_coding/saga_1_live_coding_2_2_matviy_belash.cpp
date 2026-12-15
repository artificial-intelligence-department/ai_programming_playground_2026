#include <iostream>

using namespace std;

int mind(int c[], int i){

    int min = 1000001;
    int limit = i+3;
    for(i; i < limit; i ++){
        if(c[i] < min) min = c[i];
    }
    return min;

}

int main(){

    int K = 0;
    cin >> K;
    if(cin.fail() || K > 5000 || K < 1) return 0;

    int cost[K];
    for(int i = 0; i < K; i ++){
        cin >> cost[i];
        if(cin.fail() || cost[i] < 1 || cost[i] > 1000000) return 0;
    }

    int count = 0;
    int min = 1000001;
    int sum = 0;
    int sum_z = 0;
    for(int i = 0; i < K; i ++){
        count ++;
        sum += cost[i];
        if(count == 3){
            min = mind(cost, i-3);
            if(min <= 10000){
                sum -= min;
                sum_z += min;
            }else{
                sum -= 10000;
                sum_z += 10000;
            }
            min = 1000001;
            count = 0;
        }
    }
    
    cout << sum << endl << sum_z << endl;



    return 0;
}