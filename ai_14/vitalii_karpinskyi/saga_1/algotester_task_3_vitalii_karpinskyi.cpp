#include <iostream>

using namespace std;

int main() {
    int n;
    cin >> n;
    // 17. В коді використано вказівник на масив при його створенні
    char *wins = new char[n];
    // 10. В коді використаний for цикл для введення даних хто переміг у i-подачі
    for (int i = 0; i < n; i++) {
        cin >> wins[i];
    }

    int winsV = 0;
    int winsK = 0;
    int curV, curK;
    curV = 0;
    curK = 0;

    for (int i = 0; i < n; i++) {

        if (wins[i] == 'V') curV++;
        else curK++;

        if (curK - curV >=2 || curV - curK >= 2) {
            if (curK >= 11 && curK - curV >= 2) {
                winsK++;
                curK = 0;
                curV = 0;
            } else if(curV >= 11 && curV - curK >= 2) {
                winsV++;
                curK = 0;
                curV = 0;
            }
        } 
        
    }
    cout << winsK << ":" << winsV << endl;
    if (curV != 0 || curK != 0) {
        cout << curK << ":" << curV << endl;
    }
    delete[] wins;
    return 0;
}