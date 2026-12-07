#include <iostream>

using namespace std;

int main(){
    // Критерій 4 - використання цілочисельної константи для задання розміру масиву
    const int max_n = 100000;
    int n;
    // Критерій 6 - використано одновимірний масив для створення алгоритму який з ним працює
    int a[max_n];
    int amount=1, max_amount=1;
    if(!(cin>>n) || n < 1 || n>max_n){
        cout<<"Помилка вводу"<<endl;
        return 1;
    }
    for(int i = 0; i < n; i++){
        if(!(cin>>a[i]) || a[i] < 1 || a[i]>1000000000){
        cout<<"Помилка вводу"<<endl;
        return 1;
        }
    }
    if(n==1){
        cout<<1;
    }
    for(int i = 1; i < n; i++){
        if(a[i-1] < a[i] ){
            amount++;
            if(max_amount < amount){
                max_amount = amount;
            }
        }
        else{
            amount = 1;
        }
    }
    cout<<max_amount;
}