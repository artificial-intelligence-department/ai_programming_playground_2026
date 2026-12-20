#include<iostream>
using namespace std;



int main(){
    int s = 0;
    int n = 0;
    cin >> s >> n;
    if(cin.fail() || n < 1 || n > 20 || s < 0 || s > 2000){
        cout << "incorrect input\n";
        return 0;
    }
    int arr[20];
    for(int i = 0; i < n; i++){
        int tmp = 0;
        cin >> tmp;
        if(cin.fail() || tmp < 1 || tmp > 500){
            cout << "incorrect input\n";
            return 0;
        }
        arr[i] = tmp;
    }
    int baskets = 0;
    int min_basket = 0;
    for(int i = 0; i < n; i++){
        
    }
}