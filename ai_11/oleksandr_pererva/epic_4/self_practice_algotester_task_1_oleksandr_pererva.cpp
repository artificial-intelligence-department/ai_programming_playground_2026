/*
Цікавий масив
Перерва Олександр
ШІ-11
*/
#include <iostream>

bool checkParts(int* a, int n){
    for(int k = 0; k < n; k++){
        int sum1 = 0;
        int sum2 = 0;
        for(int i = 0; i < n; i++){
            if(i <= k) sum1+=*(a + i); 
            else sum2+=*(a + i);
        }
        if(sum1 == sum2) return true;
    }
    return false;
}

using namespace std;

int main(){
    int n;
    cin >> n;
    int* a = new int[n];
    for(int i = 0; i < n; i++){
        cin >> *(a + i);
    }
    if(checkParts(a, n)) cout<<"TAK";
    else cout<<"NI";
}