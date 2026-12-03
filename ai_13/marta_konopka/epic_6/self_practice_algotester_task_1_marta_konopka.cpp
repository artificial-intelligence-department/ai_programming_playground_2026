#include <iostream>
using namespace std;

struct Basket{
    long long apples;
    long long price;
    long long minPrice;
};

int main(){
    int n;
    cin >> n;
    Basket baskets[2005];
    for(int i = 0; i < n; i++){
        cin >> baskets[i].apples;
    }
    long long b;
    cin >> b;
    for(int i = 0; i < n; i++){
        cin >> baskets[i].price;
        baskets[i].minPrice = baskets[i].price;
    }
    long long answer = 9000000000000000000LL;
    for(int k = 0; k < n; k++){
        if(k > 0){
            for(int i = 0; i < n; i++){
                int pos = (i + k) % n;
                if(baskets[pos].price < baskets[i].minPrice){
                    baskets[i].minPrice = baskets[pos].price;
                }
            }
        }
        long long total = b * k;
        for(int i = 0; i < n; i++){
            total += baskets[i].apples * baskets[i].minPrice;
        }
        if(total < answer){
            answer = total;
        }
    }
    cout << answer << endl;
    return 0;
}