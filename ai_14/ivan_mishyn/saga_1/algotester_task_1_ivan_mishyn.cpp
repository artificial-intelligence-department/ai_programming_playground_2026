#include <iostream>
using namespace std;

int main(){
    long long n;
    cin >> n;

    // Критерій 4: цілочисельна константа, кількість номіналів
    const int COUNT = 9;
    int bills[COUNT] = {500, 200, 100, 50, 20, 10, 5, 2, 1};

    long long ans = 0;
    for(int i = 0; i < COUNT; i++){
        // Критерій 9: while цикл, віднімання купюр
        while(n >= bills[i]){
            n -= bills[i];
            ans++;
        }
    }

    cout << ans << "\n";
    return 0;
}
