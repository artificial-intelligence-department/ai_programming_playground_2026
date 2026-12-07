// Sofiia Lis AI-11 Saga 1, task 5 "Вітряк"
#include <iostream>
#include <cmath>
using namespace std;
// 16. Використала свою структуру даних
// 1. Використала цілочисельні змінні
struct point {
    int x;
    int y;
};

int main() {
    point zenyk;
    cin >> zenyk.x >> zenyk.y;
    
    point vitryak;
    cin >> vitryak.x >> vitryak.y;

    int n;
    cin >> n;

    double zl = sqrt(pow(vitryak.x - zenyk.x, 2) + pow(vitryak.y - zenyk.y, 2));
    double maxR = 0;
    for(int i = 0; i < n; i++) {
        point polygon;
        cin >> polygon.x >> polygon.y;
        double pl = sqrt(pow(vitryak.x - polygon.x, 2) + pow(vitryak.y - polygon.y, 2));
        if(pl > maxR) maxR = pl;
    }
    if(zl > maxR) cout << "NO" << endl;
    else cout << "YES" << endl;
    return 0;
}