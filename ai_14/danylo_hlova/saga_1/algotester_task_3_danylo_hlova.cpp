#include <iostream>
#include <cstdlib>
using namespace std;

const int MAX_Q = 100000;
//Критерій 7: в коді використаний двовимірний масив
long long answer[MAX_Q][2];

int main() {
    int q;
    cin >> q;

    int i = 0;
    //Критерій 8: в коді використаний do while цикл
    do {
        long long a, b;
        cin >> a >> b;
        answer[i][0] = a + b;
        answer[i][1] = llabs(a - b);
        i++;
    } while (i < q);

    for (int j = 0; j < q; j++) {
        cout << answer[j][0] << " " << answer[j][1] << "\n";
    }
    return 0;
}