#include <iostream>

using namespace std;

int** createmap (int rows, int column){
    
    int** map = new int*[rows];
        for (int i = 0; i < rows; i++){
            map[i] = new int[column];
        }
    return map;
}

void freemap(int**& map, int rows){
    for (int i = 0; i < rows; i++){
        delete[] map[i];
        map[i] = nullptr;
        }
    
        delete[] map;
        map = nullptr;
}

int main() {

    int rows, column;
    int x,y; 

    cin >> rows >> column;
    cin >> x >> y;

    int** map = createmap(rows, column);

    int farRow = x - 1;  // перевірка до якого краю далі для стовпця
        if (rows - x > farRow) {
            farRow = rows - x;
        }
    int farCol = y - 1; // перевірка до якого краю далі для рядка
        if (column - y > farCol) {
            farCol = column - y;
        }
    int top = farRow + farCol;

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < column; j++) {
                int dx = i - (x - 1); // відстань по горизонталі від точки (x, y)
                int dy = j - (y - 1); // відстань по вертикалі від точки (x, y)
                if (dx < 0) {
                    dx = -dx;
                }
                if (dy < 0) {
                    dy = -dy;
                }
                int value = top - (dx + dy); // відстань від точки (x, y) до поточної клітинки
                if (value < 0) value = 0;

                map[i][j] = value;
         }
    }


for (int i = 0; i < rows; i++) {
    for (int j = 0; j < column; j++) {
        cout << map[i][j] << " ";
    }
    cout << endl;
}
    freemap(map, rows);
return 0;
}