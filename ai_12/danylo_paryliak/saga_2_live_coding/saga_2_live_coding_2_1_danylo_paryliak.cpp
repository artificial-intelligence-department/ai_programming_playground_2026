#include<iostream>

using namespace std;

int main(){
    char s[9];
    cin >> s;

    int number = 0;

    for(int i = 0;i < 0;i++){
        int digit;
        if(s[i] >= '0' && s[i] <= '9'){
            digit = s[i] - '0';
        }
        else{
            digit = s[i] - 'A'; 
        }
    nuumber = number * 16 + digit;
    }
}