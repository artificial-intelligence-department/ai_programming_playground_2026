#include <iostream>
using namespace std;

int recursive(int *prices, int n, int &count){
    for(int i = 0; i < n; i++){

    }
    return ;
}

int main(){
    int n, s;
    cin >> n >> s;
    if(n < 1 || n > 20 || s < 0 || s > 2000){
        cout << "Error" << endl;
        return 1;
    }
    int* prices = new int[n];
    for(int i = 0; i< n;i++){
        cin >> prices[i];
        if(prices[i] > 500 || prices[i] < 1){
            cout << "Error." << endl;
            return 1;
        }
    }   
    int count = 0;

}