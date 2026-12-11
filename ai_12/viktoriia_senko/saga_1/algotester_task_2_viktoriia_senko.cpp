#include <iostream>
#include <string>
using namespace std;

int main(){
    string ribbon;
    cin>>ribbon;

    int change1=0;
    int change2=0;
    int a=ribbon.length();
    
    // Критерій 10: використано цикл for для послідовної перевірки кожного символу стрічки
    for(int i=0; i<a; i++){
        char expect1, expect2;

        /* Критерій 5: використано умовні оператори та розгалуження if/else для визначення 
        очікуваного кольору на парній і непарній позиції*/
        if(i%2==0){
           expect1='B';
           expect2='Y';
        } 
        else {
            expect1='Y';
            expect2='B';
        }
        if(ribbon[i] != expect1) change1++;
        if(ribbon[i] != expect2) change2++;
    }
    int min=change1;
    if(min>change2){
        min=change2;
    }
    cout<<min;
    return 0;
}