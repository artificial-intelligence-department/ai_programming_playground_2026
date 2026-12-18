#include<iostream>
using namespace std;

int main(){
    int m = 0;
    int f = 0;
    cin >> m >> f;
    if(cin.fail() || m < 0 || m > 15 || f < 0 || f > 15){
        cout << "incorrect input\n";
        return 0;
    }
    for(int i = 0; i < 4; i++){
        cout << ((m >> (3 - i)) & 1);
    }
    cout << endl;
        int sum = 0;
        for(int i = 0; i < 4; i++){
            sum += ((m & f) >> (3 - i)) & 1;
        }    
    cout <<  sum << endl;
    if(m & f == f){
        cout << "YES\n";
    }
    else cout <<"NO\n";
    for(int i = 0; i < 4; i++){
        cout << ((((m^f)&f) >> (3 - i)) & 1);
    }
    cout << endl;
}