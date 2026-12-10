#include <iostream>
using namespace std;

//використано структуру для позначеня клітинки шахматної дошки
struct Horses {
    char v;
    int h;
};

int main() {
    int n;
    cin >> n;
    //використано вказівник для задання динамічного масиву
    Horses *horses = new Horses[n];
    for (int i = 0; i < n; i++) {
        cin >> horses[i].v >> horses[i].h;
    }
    bool arr[8][8];
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            arr[i][j] = false;
        }
    }
    for(int i = 0; i < n; i++) {
        int x = horses[i].v - 'a';
        int y = 8 - horses[i].h;
        if(y > 0 && x > 1)
        arr[y - 1][x - 2] = true;
        if(y < 7 && x > 1)
        arr[y + 1][x - 2] = true;
        if(y > 0 && x < 6)
        arr[y - 1][x + 2] = true;
        if(y < 7 && x < 6)
        arr[y + 1][x + 2] = true;
        if(y > 1 && x > 0)
        arr[y - 2][x - 1] = true;
        if(y > 1 && x < 7)
        arr[y - 2][x + 1] = true;
        if(y < 6 && x > 0)
        arr[y + 2][x - 1] = true;
        if(y < 6 && x < 7)
        arr[y + 2][x + 1] = true;
    }

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            //використано умовний оператор та розгалудження для виводу можливих позицій для коней
            if(arr[i][j]) {
                cout << "K";
            } else {
                cout << ".";
            }
        }
        cout << endl;
    }
    return 0;
}