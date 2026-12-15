#include <iostream>

using namespace std;

int main(){
    int m, f;
    while(true){
        cin >> m >> f;
        if(!cin.fail() & m >= 0 && m <= 15 && f >= 0 && f <= 15){
            break;
        }
        cin.clear();
        cin.ignore(10000, '\n');
    }

    int bitsM[33] = {0};
    int index = 0;
    int tempM = m;
    do{
        bitsM[index] = tempM % 2;
        tempM /= 2;
        index++; 
    } while(tempM > 0);

    for(int i = 3; i >= 0; i--){
        cout << bitsM[i];
    }
    cout << '\n';

    index = 0;
    int marksNeeded[4] = {0};
    int tempF = f;
    do{
        marksNeeded[index] = tempF % 2;
        tempF /= 2;
        index++;
    } while (tempF > 0);

    int cmp[4] = {0};
    for(int i = 0; i < 4; i++){
        if(bitsM[i] & marksNeeded[i]){
            cmp[i] = 1;
        }
    }

    bool isOk = true;
    int cntMarks = 0;
    for(int i = 0; i < 4; i++){
        if((cmp[i] ^ marksNeeded[i]) == 1){
            isOk = false;
        } else if((cmp[i] & marksNeeded[i] == 1)){
            cntMarks++;
        }
    }
    cout << cntMarks << endl;
    if(isOk){
        cout << "YES";
    } else {
        cout << "NO";
    }
    cout << '\n';

    int codMarks[4] = {0};
    for(int i = 0; i < 4; i++){
        codMarks[i] = (marksNeeded[i] ^ cmp[i]);
    }
    for(int i = 3; i >= 0; i--){
        cout << codMarks[i];
    }
    cout << endl;
    
    return 0;
}