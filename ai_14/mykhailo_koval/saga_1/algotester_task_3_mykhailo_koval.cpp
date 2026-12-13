#include <iostream>

using namespace std;

struct Team{ //16.в коді використано свою структуру даних для запису даних команд
    int number;
    int count = 0;
    int susp = 0;
};

int main(){
    int n, m;
    cin >> n >> m;

    char **placement = new char*[n];
    for(int i = 0; i < n; i++){
        placement[i] = new char[m];
    }
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            cin >> placement[i][j];
        }
    }

    Team teams[7];
    for(int i = 0; i < 7; i++){
        teams[i].number = (1 + i);   
    }

    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            int index = placement[i][j] - '1';
            teams[index].count++;

            bool susp = false;
            for(int x = -1; x <= 1; x++){
                for(int y = -1; y <= 1; y++){
                    if(x == 0 && y == 0){
                        continue;
                    }
                    int coord1 = i + x;
                    int coord2 = j + y;
                    if (coord1 < 0 || coord1 >= n || coord2 < 0 || coord2 >= m) {
                        continue;
                    }
                    if (placement[coord1][coord2] == placement[i][j]) {
                        susp = true;
                    }
                }
            } 
            if (susp) {
                teams[index].susp++;
            }
        }
    }

    for(int i = 0; i < 7; i++){
        cout << teams[i].number << " - " << teams[i].count << " " << teams[i].susp << '\n';
    }

    for(int i = 0; i < n; i++){
        delete[] placement[i];
    }
    delete[] placement;
    return 0;
}