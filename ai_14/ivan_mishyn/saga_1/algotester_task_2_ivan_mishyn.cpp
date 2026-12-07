#include <iostream>
#include <string>
#include <cmath>
using namespace std;

int main(){
    int n;
    if(!(cin >> n) || n < 0){
        return 0;
    }
    string s = "";
    if(n > 0 && !(cin >> s)){
        return 0;
    }

    int setsK = 0, setsV = 0;
    int scoreK = 0, scoreV = 0;
    int i = 0;

    // Критерій 8: do while цикл, перебір подач
    do{
        // Критерій 11: оператори break і continue, вихід та пропуск незавершеної партії
        if(i >= n || i >= (int)s.size()){
            break;
        }

        if(s[i] == 'K'){
            scoreK++;
        }
        else if(s[i] == 'V'){
            scoreV++;
        }
        i++;

        if((scoreK < 11 && scoreV < 11) || abs(scoreK - scoreV) < 2){
            continue;
        }

        if(scoreK > scoreV){
            setsK++;
        }
        else{
            setsV++;
        }
        scoreK = 0;
        scoreV = 0;
    } while(i < n);

    cout << setsK << ":" << setsV << "\n";
    if(scoreK > 0 || scoreV > 0){
        cout << scoreK << ":" << scoreV << "\n";
    }

    return 0;
}
