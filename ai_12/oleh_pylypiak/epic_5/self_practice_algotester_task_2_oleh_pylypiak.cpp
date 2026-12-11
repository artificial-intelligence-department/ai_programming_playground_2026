//2023
//Найкращий акумулятор
#include <iostream>
#include <string>
using namespace std;

int main(){
    int n;
    char c;
    cin >> n >> c;
    string naymRyadok="";
    string s;
    for(int i=0; i<n; i++){
        cin >> s;
        string utvoreneSlovo="";
        bool dodalyC=false;
        for(int j=0; j<s.length(); j++){
            if(!dodalyC && c<s[j]){
                utvoreneSlovo+=c;
                dodalyC=true;
            }
            utvoreneSlovo+=s[j];
        }
        if(!dodalyC){
            utvoreneSlovo+=c;
        }
        if(i==0 || utvoreneSlovo<naymRyadok){
            naymRyadok=utvoreneSlovo;
        }
    }
    cout << naymRyadok;
    return 0;
}