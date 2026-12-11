//1806
//ДНК реп'яховірусу
#include <iostream>
#include <string>
using namespace std;

int main(){
    int symvoly[100004];
    string t, s;
    cin >> t >> s;
    int dovzhynaT = t.length();
    int dovzhynaS = s.length();
    if(dovzhynaS > dovzhynaT){
        cout << 0 << endl;
        return 0;
    }
    long long vidpovid=0;
    for(char bukva='a'; bukva<='z'; bukva++){
        symvoly[0]=0;
        for(int j=1; j<=dovzhynaT; j++){
            symvoly[j]=symvoly[j-1];
            if(t[j-1] == bukva){
                symvoly[j]++;
            }
        }
        for(int i=0; i<dovzhynaS; i++){
            int start=1+i;
            int end=dovzhynaT-dovzhynaS+1+i;
            if(s[i] == bukva){
                int kilkistBukv=(symvoly[end] - symvoly[start - 1]);
                vidpovid+=1LL*(i+1)*kilkistBukv;
            }
        }
    }
    cout << vidpovid << endl;
    return 0;
}