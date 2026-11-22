#include <iostream>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string latin = "abcdefghijklmnopqrstuvwxyz";
    string wierd = "!@#$%&*()_-+=[]{};:/?.>,<~";
    char symbol;
    cin >> symbol;
    tolower(symbol);
    if(latin.find(tolower(symbol)) != string::npos){
        cout << latin.find(tolower(symbol)) + 1;
    }
    else if(isdigit(symbol)){
        cout << "digit";

    }
    else if(wierd.find(symbol) != string::npos){
        cout << "weird symbol";
    }
    
    return 0;
}
