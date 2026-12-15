#include <iostream>

using namespace std;

int main(){
    int n;
    cin >> n;
    int prices[n];
    int sum = 0;
    int groups[n / 3];
    for(int i = 0; i < n; i++){
        cin >> prices[i];
        //поділити на групи по 3 елемента і для кожної знайти мінімальне
    int minimal = prices[0];
    int current = prices[1];
    int discount = 0;
    if(current < minimal){
        minimal = current;
    }
    if(prices[i] == minimal){
        prices[i] = 0;
        discount += minimal;

    }
    sum += prices[i];
}
    return 0;
}