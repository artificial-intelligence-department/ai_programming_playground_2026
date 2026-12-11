//0132
//Назва для покемона
#include <iostream>
#include <string>
using namespace std;

int main(){
    string t,s;
    cin >> t >> s;
    int dovzhT=t.length();
    int dovzhS=s.length();
    if(dovzhT < dovzhS){
        cout << "NO" << endl;
        return 0;
    }
    for(int i=0; i<= dovzhT-dovzhS; i++){
        bool pidhodyt=true;
        for(int j=0; j<dovzhS; j++){
            if(t[i+j] != s[j] && t[i+j] != '?'){
                pidhodyt=false;
                break;
            }
        }
        if(pidhodyt){
            cout << "YES" <<endl;
            return 0;
        }
    }
    cout << "NO" << endl;
    return 0;
}