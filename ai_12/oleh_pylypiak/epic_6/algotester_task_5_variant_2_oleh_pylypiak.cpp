/*  AlgotesterLab 5v2
    group: ShI-12,team 3
    Pylypiak Oleh*/
#include <iostream>
using namespace std;

const int MAX_N=1005;
const int MAX_M=1005;

struct Cave{
    int n;
    int m;
    char pechera[MAX_N][MAX_M];
};

void readCave(Cave &cave) {
    cin >> cave.n >> cave.m;
    for (int i = 0; i < cave.n; i++) {
        for (int j = 0; j < cave.m; j++) {
            cin >> cave.pechera[i][j];
        }
    }
}

void Earthquake(Cave &cave) {
    for (int col = 0; col < cave.m; col++) {
        int dropRow = cave.n - 1;

        for (int row = cave.n - 1; row >= 0; row--) {
            if (cave.pechera[row][col] == 'X') {
                dropRow = row - 1;
            } else if (cave.pechera[row][col] == 'S') {
                cave.pechera[row][col] = 'O';
                cave.pechera[dropRow][col] = 'S';
                dropRow--;
            }
        }
    }
    cout << endl;
}

void printCave(const Cave &cave) {
    for (int i = 0; i < cave.n; i++) {
        for (int j = 0; j < cave.m; j++) {
            cout << cave.pechera[i][j];
        }
        cout << endl;
    }
}

Cave cave;

int main() {
    readCave(cave);
    Earthquake(cave);
    printCave(cave);
    return 0;
}