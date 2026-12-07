#include <iostream>
using namespace std;

int n, cnt = 0;
bool colUsed[8], diag1[15], diag2[15];

// Критерій 12: рекурсивна функція - ставить ферзя в рядок row і переходить до наступного
void place(int row) {
    if(row == n){
        cnt++;
        return;
    }
    for(int c = 0; c < n; c++){  // Критерій 11: оператор continue - пропуск клітинки, яку б'є вже поставлений ферзь (break використано в завданні 4)
        if (colUsed[c] || diag1[row + c] || diag2[row - c + n - 1]) continue;
        colUsed[c] = diag1[row + c] = diag2[row - c + n - 1] = true;
        place(row + 1);
        colUsed[c] = diag1[row + c] = diag2[row - c + n - 1] = false;
    }
}

int main(){

    cin >> n;
    place(0);
    cout << cnt << endl;

    return 0;

}