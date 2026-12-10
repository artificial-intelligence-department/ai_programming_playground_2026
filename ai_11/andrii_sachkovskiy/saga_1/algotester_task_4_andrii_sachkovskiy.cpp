// Andrii Sachkovskyi AI-11 Algotester 0031
#include <iostream>
#include <cmath>

using namespace std;

// своя структура Score: зберігає очки Колі і Васі разом
struct Score{
    int k;
    int v;
};
int main(){
    int n;
    cin >> n;
    Score game = {0, 0};
    Score match = {0, 0};
    int i = 0;
    char c;
    // цикл while: читає подачі по одній, поки не прочитає всі
    while (true){
        // break і continue: break виходить, коли подачі закінчились, continue пропускає підрахунок партії, поки вона не завершена
        if (i == n) break;
        cin >> c;
        i++;
        if (c == 'K'){
            game.k++;
        }
        else {
            game.v++;
        }
        if ((game.k < 11 && game.v < 11) || abs(game.k - game.v) < 2) continue;
        if (game.k > game.v){
            match.k++;
        }
        else {
            match.v++;
        }
        game.k = 0;
        game.v = 0;
    }
    cout << match.k << ":" << match.v << endl;
    if (game.k != 0 || game.v != 0){
        cout << game.k << ":" << game.v << endl;
    }
}