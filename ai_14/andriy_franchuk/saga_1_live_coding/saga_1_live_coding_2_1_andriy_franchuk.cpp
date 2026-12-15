#include <iostream>
#include <iomanip>

using namespace std;

int main(){
    int c;
    while(!(cin >> c) || c < 0 || c > 65535){
        cout << "Неправильний ввід" << endl;
        cin.clear();
        cin.ignore(100000, '\n');
    }

    int d1, d2;
    d1 = c/(2*2*2*2*2*2*2*2);
    d2 = c%(2*2*2*2*2*2*2*2);

    int count = 0;
    while(c!=0){
        if(c%2 == 1){
            count += 1;
        }
        c/=2;
    }

    cout << hex << setfill('0') << uppercase << setw(2) << d1 << setw(2) << d2 << endl;
    cout << (d1 ^ d2) << endl;
    if(count%2==0){
        cout << "EVEN" << endl;
    }else{
        cout << "ODD" << endl;
    }
    cout << hex << setfill('0') << uppercase << setw(2) << d2 << setw(2) << d1 << endl;
}