#include <iostream>

using namespace std;

int main(){
    int n;
    int B;
    if(!(cin >> n) || n < 1 || n > 2000){
        cout << "Помилка вводу" << endl;
        return 1;
    }
    if(!(cin >> B) || B < 1 || B > 2000000){
        cout << "Помилка вводу" << endl;
        return 1;
    }
    const int MAX = 2000;
    int a[MAX];
    for(int i = 0; i < n; i++){
        if(!(cin >> a[i]) || a[i] < 1 || a[i] > 1000000){
        cout << "Помилка вводу" << endl;
        return 1;
        }
    }
    int max_price = 0;
    int count = 0;
    for(int i = 0; i < n-1; i++){
        for(int j = 0; j < n - 1; j++){
            int price = a[i] + a[j + 1 + i];
            if(price <= B){
                if(price > max_price){
                    max_price = price;
                    count = 1;
                } else if(max_price == price){
                    count++;
                }
            }
        }
    }
    
    if(count == 0){
        cout<<"NO"<<endl;
        return 0;
    }
    cout<<max_price<<endl;
    cout<<count<<endl;
}