#include <iostream>
#include <cstring>
using namespace std;

// Критерій 13: параметри та аргументи функції для передачі послідовності дужок та її довжини
bool possible(char s[], int n){
    if(n%2 != 0){
        return false;
    }
    int balance[5001];
    int minRight[5001];
    balance[0] = 0;
    for(int i = 0; i<n; i++){
        if(s[i] == '('){
            balance[i+1] = balance[i]+1;
        }
        else{
            balance[i+1] = balance[i]-1;
        }
    }
    minRight[n] = balance[n];
    for(int i = n-1; i>=0; i--){
        if(balance[i]<minRight[i+1]){
            minRight[i] = balance[i];
        }
        else{
            minRight[i] = minRight[i+1];
        }
    }
    for(int l = 0; l<n; l++){
        if(balance[l]<0){
            break;
        }
        for(int r = l+1; r<=n; r++){
            if(2*balance[l]-balance[r]<0){
                break;
            }
            if(balance[n] == 2*(balance[r]-balance[l]) && minRight[r]>=balance[n]){
                return true;
            }
        }
    }
    return false;
}

int main(){
    char s[5001];
    cin>>s;
    int n = strlen(s);
    if(possible(s,n)){
        cout<<"possible"<<endl;
    }
    else{
        cout<<"impossible"<<endl;
    }
    return 0;
}
