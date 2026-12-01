/*Epic 6 - Сет
Франчук Андрій
Ші - 14*/
#include <iostream>
#include <string>

using namespace std;

enum Number  { ONE, TWO, THREE};
enum Color   { RED, GREEN, BLUE};
enum Texture { FILLED, PARTIAL, EMPTY};
enum Shape   { DIAMOND, SQUIGGLE, OVAL};

struct Card {
    Number number;
    Color color;
    Texture texture;
    Shape shape;
};

Card parseCard(const string& s) {
    Card c;

    if (s[0] == '1') c.number = ONE;
    else if (s[0] == '2') c.number = TWO;
    else c.number = THREE;

    if (s[1] == 'R') c.color = RED;
    else if (s[1] == 'G') c.color = GREEN;
    else c.color = BLUE;

    if (s[2] == 'F') c.texture = FILLED;
    else if (s[2] == 'P') c.texture = PARTIAL;
    else c.texture = EMPTY;

    if (s[3] == 'D') c.shape = DIAMOND;
    else if (s[3] == 'S') c.shape = SQUIGGLE;
    else c.shape = OVAL;

    return c;
}

int encode(const Card& c) {
    return ((c.number * 3 + c.color) * 3 + c.texture) * 3 + c.shape;
}

int thirdValue(int a, int b) {
    if (a == b) return a;
    return 3 - a - b;
}

int thirdCard(int x, int y) {
    int result = 0;
    int mul = 1;
    for (int i = 0; i < 4; i++) {
        int a = x % 3;
        int b = y % 3;
        x /= 3;
        y /= 3;
        result += thirdValue(a, b) * mul;
        mul *= 3;
    }
    return result;
}

int main() {
    int n;
    cin >> n;

    long long cnt[81];
    for (int i = 0; i < 81; i++) cnt[i] = 0;

    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        Card c = parseCard(s);
        cnt[encode(c)]++;
    }

    long long answer = 0;

    for (int i = 0; i < 81; i++) {
        long long m = cnt[i];
        if (m >= 3) {
            answer += m * (m - 1) * (m - 2) / 6;
        }
    }

    for (int i = 0; i < 81; i++) {
        if (cnt[i] == 0) continue;
        for (int j = i + 1; j < 81; j++) {
            if (cnt[j] == 0) continue;
            int k = thirdCard(i, j);
            if (k > j) {
                answer += cnt[i] * cnt[j] * cnt[k];
            }
        }
    }

    cout << answer << endl;
    return 0;
}