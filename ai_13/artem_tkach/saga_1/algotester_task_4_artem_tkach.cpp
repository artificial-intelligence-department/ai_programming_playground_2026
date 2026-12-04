#include <iostream>
using namespace std;

struct Pos {
    int r;
    int c;
};

void findStart(char field[][101], int n, int m, Pos& start) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (field[i][j] == 'M') {
                start.r = i;
                start.c = j;
            }
        }
    }
}

int turn(char sign, int dir) {
    if (sign == 'U') {
        return 0;
    } else if (sign == 'R') {
        return 1;
    } else if (sign == 'D') {
        return 2;
    } else if (sign == 'L') {
        return 3;
    }
    return dir;
}

int walk(char field[][101], int n, int m, Pos pos) {
    int dr[4] = {-1, 0, 1, 0};
    int dc[4] = {0, 1, 0, -1};
    int dir = 1;
    int steps = 0;
    int answer = -1;
    int limit = 4 * n * m + 2;
    bool moving = true;
    // do-while: перший крок виконується завжди
    do {
        pos.r = pos.r + dr[dir];
        pos.c = pos.c + dc[dir];
        steps++;
        if (pos.r < 0 || pos.r >= n || pos.c < 0 || pos.c >= m) {
            answer = steps;
            moving = false;
        } else if (steps > limit) {
            moving = false;
        } else {
            char sign = field[pos.r][pos.c];
            dir = turn(sign, dir);
        }
    } while (moving);
    return answer;
}

int main() {
    int n = 0;
    int m = 0;
    cin >> n >> m;
    char field[100][101];
    for (int i = 0; i < n; i++) {
        cin >> field[i];
    }
    Pos start;
    start.r = 0;
    start.c = 0;
    findStart(field, n, m, start);
    int answer = walk(field, n, m, start);
    cout << answer << endl;
    return 0;
}
