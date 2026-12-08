/*  Lab 3v3
    group: ShI-12,team 3
    Pylypiak Oleh*/
#include <iostream>
using namespace std;

int main(){
    string S;
    cin >> S;
    int count=1;
    int dovzhyna = S.length();
    for (int i=0; i<dovzhyna-1; i++){
        if(S[i]==S[i+1]){
            count++;
        }
        else{
            cout << S[i];
            if(count>1){
                cout << count;
                count=1;
            }
        }
    }
    cout << S[dovzhyna-count];
    if(count>1){
        cout << count;
    }
    return 0;
}