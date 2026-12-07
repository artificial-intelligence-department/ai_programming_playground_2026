//Кредитні картки

#include <iostream>
#include <string>

using namespace std;


int main (){
    string card;

    cin >> card;
    if(card[0] != '5'){
        cout << "BAD" << endl;
        return 0;
    }
    if(card[1] == '0' ||  card[1] == '6' || card[1] == '7' || card[1] == '8' || card[1] == '9' ){
        cout << "BAD" << endl;
        return 0;
    }

    long long res = 0;
    int currNum = 0;
    for(int i = 1; i < 17; i++){
        if(i % 2 == 1){
            currNum = (card[i - 1] - '0') * 2;
            res += currNum % 10;
            res += static_cast<int> (currNum /10);
        }else{
            res += (card[i - 1] - '0');
        }
    }
    if(res % 10 == 0){
        cout << "VALID" << endl;
        return 0;
    }else{
        cout << "BAD" << endl;
        return 0;
    }

}


