#include <iostream>

using namespace std;


int main(){
    int n, t[2001], l;  
    int quantityOfbooks = 0, firstbook = 0, totalwidth = 0;
    cin >> n >> l;
    if(cin.fail()||cin.bad() || cin.eof() || cin.peek() != '\n'){
        cout << "Помилка";
        return 1;
    }
    if(n < 1 || n > 2000 || l < 1 || l > 1000000)
    for(int i = 0; i<n; i++){
        cin >> t[i];
        if(cin.fail()||cin.bad() || cin.eof() || cin.peek() != '\n'){
            cout << "Помилка";
            return 1;
        }
        if(t[i] < 1 || t[i > 10000]){
            cout <<"Помилка";
            return 1;
        }
    }
    for(int i = 0; i<n; i++){
        int sequence = i+1;
        int currentBiggest = 1;
        int sumOfNum = t[i] < l ? t[i] : l;
        if(t[i] > l) break;
        for(int q = i+1; q < n; q++){
            sumOfNum += t[q];
            if(sumOfNum > l || sequence != q){ 
                sumOfNum -= t[q];
                continue;
            }
            sequence ++;
            currentBiggest++;
        
        }
        if(currentBiggest > quantityOfbooks && sumOfNum <= l && sumOfNum >= totalwidth){
            quantityOfbooks = currentBiggest;
            firstbook = i+1;
            totalwidth = sumOfNum;
        }
    }
    cout <<quantityOfbooks<<" "<<firstbook <<"\n";
    cout << totalwidth;
    return 0;
}