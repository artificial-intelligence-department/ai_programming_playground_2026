#include <iostream>

using namespace std;

int findMin(int a, int b, int c){
    if(a < b && a < c){
        return a;
    }
    if(b < c && b < a){
        return b;
    }
    if(c < b && c < a){
        return c;
    }
    if(a == b && b == c){
        return a;
    }
    return 0;
}

int main(){
    int n;
    cin >> n;
    if(cin.fail() || n < 1 || n > 5000){
        cout << "Неприпустимий ввід (ціле число від 1 до 5000)";
        return 0;
    }
    int prices[n];
    for(int i = 0; i < n; i++){
        cin >> prices[i];
        if(cin.fail() || prices[i] < 1 || prices[i] > 1000000){
            cout << "Неприпустимий ввід (ціле число від 1 до 1000000)";
            return 0;
        }
    }
    int before = 0;
    for(int i = 0; i < n; i++){
        before = before + prices[i];
    }
    int discount = 0;
    for(int i = 0; (i + 3) <= n; i = i + 3){
        int min = findMin(prices[i], prices[i+1], prices[i+2]);
        if(min >= 10000){
            before = before - 10000;
            discount = discount + 10000;
        } else{
            before = before - findMin(prices[i], prices[i+1], prices[i+2]);
            discount = discount + findMin(prices[i], prices[i+1], prices[i+2]);
        }
    }
    int price = before;
    cout << price << endl;
    cout << discount << endl;
}