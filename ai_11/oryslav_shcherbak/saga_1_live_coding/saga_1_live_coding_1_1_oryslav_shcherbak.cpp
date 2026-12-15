#include <iostream>
using namespace std;

int main(){
    int m, f;
    cin >> m >> f;
    if(m < 0 || m > 15 || f < 0 || f > 15){
        cout << "Error." << endl;
        return 1;
    }
    char bits[4];
    int bit;
    int i = 0;
    while(m>0){
        bit = m % 2;
        bits[i] = bit + '0';
        i++;
        m /= 2;
    }
    for(int i = 3; i>=0;i--){
        cout << bits[i];
    }
    char bits2[4];
    i=0;
    while(f>0){
        bit = f % 2;
        bits2[i] = bit;
        i++;
        f /= 2;
    }
    bool type = true;
    char bits3[4];
    for(int i = 0; i<4;i++){
        bits3[i] = '0';
    }
    int count = 0;
    for(int i = 0; i<4;i++){
        bits[i] = bits[i] - '0';
        if(bits[i] == 1 && bits2[i] == 1){
            count++;
        }
        if(bits[i]==0 && bits2[i] == 1){
            type = false;
            bits3[i] = '1';
        }
    }
    cout << endl << count;
    if(type == false){
        cout << endl << "NO" << endl;
        
    }
    else{
        cout << endl << "YES" << endl;
    }
    for(int i = 0; i<4;i++){
        cout << bits3[i];
    }
    return 0;
}