#include <iostream>
#include <cmath>
using namespace::std;
int main () {
    int indexMat[8][8];
    int stateMat[8][8];
    int RC[1000][2];
    unsigned long long a,b = 0;
    int N;
    int count = 0;
    int req;
    unsigned long long moveBit = 1;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            indexMat[i][j] = count++;
        }
    }
    cin >> a;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++){
            stateMat[i][j] = (a >> indexMat[i][j]) & moveBit;
        }
    }
    cin >> req;
    for (int p = 0; p < req; p++) {
        cin >> RC[p][0] >> RC[p][1];
    }
    int x,y;
    int count1 = 0;
    for (int i = 0; i < req; i++) {
        x = RC[i][0] - 1;
        y = RC[i][1] - 1;
        for (int j = 0; j < 8; j++) {
            if (stateMat[x][j] == 1) {
                stateMat[x][j] = 0;
            } else stateMat[x][j] = 1;
            if (j != x) {
                if (stateMat[j][y] == 1) {
                    stateMat[j][y] = 0;
                } else stateMat[j][y] = 1;
            }
        }
    }
    for (int i = 0; i < 8; i++) {
        for(int j = 0;j < 8; j++) {
            if (stateMat[i][j] == 1) b |= (moveBit << indexMat[i][j]);
            else continue;
        }
    }
    cout << b;
    return 0;
}