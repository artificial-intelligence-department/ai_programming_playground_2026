#include <iostream>

using namespace std;

char grid[105][105];
bool rowHas[105], colHas[105];

int main(){

    int n = 0, m = 0;
    cin >> n >> m;
    for (int i = 0; i < n; i++){
        cin >> grid[i];
    }

    for (int i = 0; i < n; i++){
        for (int j = 0; j < m; j++){
            // Оператори break і continue — continue пропускає здорові клітинки '0', break нижче зупиняє перевірку після першого рядка/стовпця без вірусу
            if (grid[i][j] != '1'){
                continue;
            }
            rowHas[i] = true;
            colHas[j] = true;
        }
    }

    bool allRows = true;
    for (int i = 0; i < n; i++){
        if (!rowHas[i]){
            allRows = false;
            break;
        }
    }

    bool allCols = true;
    for (int j = 0; j < m; j++){
        if (!colHas[j]){
            allCols = false;
            break;
        }
    }

    if (allRows || allCols){
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }
    return 0;
}