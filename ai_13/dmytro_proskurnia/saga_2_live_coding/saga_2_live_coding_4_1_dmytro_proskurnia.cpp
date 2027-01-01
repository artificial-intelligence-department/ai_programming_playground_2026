#include <iostream>

using namespace std;

void zBogom() {
    int numb, w;
    scanf("%X %d", &numb, &w);
    int prib = numb % 65536, vid = numb / 65536;
    int cnt = (abs(prib - vid) / 1000);
    int cost = 0;
    switch (cnt) {
    case 0:
        cost = 3000;
        break;
    case 1:
        cost = 5000;
        break;
    case 2:
        cost = 8000;
        break;
    case 3:
        cost = 8000;
        break;
    default:
        cost = 12000;
    }

    cost += w * 200;
    cost += (prib / 1000 == vid / 1000 ? 0 : 1500);
    cout << vid << " " << prib << "\n";
    cout << cnt << "\n";
    cout << cost << "\n";

    printf("%d", numb);

}

int main() {
    int t = 1;
    while (t--) {
        zBogom();
    }

    return 0;
}