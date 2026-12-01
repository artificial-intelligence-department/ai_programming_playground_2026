/*
Задача: Self Practice Task 1 (Яблука)
Виконав: Сукач Андрій (ШІ-14)
*/
#include <iostream>

using namespace std;

struct Basket{
    long long apple, price, min;
};

Basket baskets[2001];

int main(){
    int n;
    cin >> n;

    
    for (int i = 0; i < n; i++){
        cin >> baskets[i].apple;
    }

     long long b;
    cin >> b;

    for (int i = 0; i < n; i++){
        cin >> baskets[i].price;
        baskets[i].min = baskets[i].price;
    }
long long sum;
for (int i = 0; i < n ; i++){
    long long curr_cost = i * b;
    for (int j = 0; j < n; j++){
        int pos = (i + j) % n; // корзина  у якій зараз опинилася j-та купка яблук після i зсувів
        if (baskets[pos].price < baskets[j].min){
            baskets[j].min = baskets[pos].price;
        }
        curr_cost = curr_cost + (baskets[j].apple * baskets[j].min);
    }
    if(i == 0 || curr_cost < sum){
        sum = curr_cost;
    }
}
cout << sum;
}