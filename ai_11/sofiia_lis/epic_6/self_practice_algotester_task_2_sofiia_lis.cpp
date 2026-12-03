/*
Епік 6. Algotester self-practice task 2 "Спостерігачі"
Авторка: Софія Ліс
Група: ші-11
*/

#include <iostream>

using namespace std;

struct Voter {
    int start;
    int finish;
};

int toSeconds(int h, int m, int s) {
    return (h - 8) * 3600 + m * 60 + s;
}

int main() {
    const int DAY = 12 * 3600; 

    int n;
    cin >> n;

    Voter* voters = new Voter[n];
    int* diff = new int[DAY + 1](); 

    for (int i = 0; i < n; i++) {
        int h1, m1, s1, h2, m2, s2;
        cin >> h1 >> m1 >> s1 >> h2 >> m2 >> s2;
        voters[i].start = toSeconds(h1, m1, s1);
        voters[i].finish = toSeconds(h2, m2, s2);
    }

    for (int i = 0; i < n; i++) {
        diff[voters[i].start]++;
        diff[voters[i].finish]--;
    }

    int inside = 0;
    int emptySeconds = 0;

    for (int t = 0; t < DAY; t++) {
        inside += diff[t];

        if (inside == 0) {
            emptySeconds++;
        }
    }

    cout << emptySeconds << '\n';

    delete[] voters;
    delete[] diff;

    return 0;
}
