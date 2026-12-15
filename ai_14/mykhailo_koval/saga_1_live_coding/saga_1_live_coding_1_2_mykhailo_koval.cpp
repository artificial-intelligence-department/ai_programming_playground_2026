#include <iostream>

using namespace std;

int main(){
    int n, s;
    while(true){
        cin >> n >> s;
        if(!cin.fail() && n >= 1 && n <= 20 && s >= 0 && s <= 2000){
            break;
        }
        cin.clear();
        cin.ignore(10000, '\n');
    }

    int *prices = new int[n];
    while(true){
        bool isValid = true;
        for(int i = 0; i < n; i++){
            cin >> prices[i];
            if(prices[i] < 1 || prices[i] > 500){
                isValid = false;
                break;
            }
        }
        if(isValid){
            break;
        }
    }


    delete[] prices;
    return 0;    
}