#include <iostream>

using namespace std;

bool is_in(int x, int x0, int x1) {
    return x >= x0 && x < x1;
}

int main() {
    int n, m;
    scanf("%d %d", &m, &n);

    int data_count = 0;
    int data[36][3];

    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            int v;
            scanf(" %d", &v);
            if (v != 0) {
                data[data_count][0] = i;
                data[data_count][1] = j;
                data[data_count++][2] = v;
            }
        }
    }
    
    int possible_count[36] = {};
    int possible[36][9][4];
    for (int i = 0; i < data_count; ++i) {
        int y = data[i][0];
        int x = data[i][1];
        int v = data[i][2];
        
        for (int size_y = 1; size_y <= v; ++size_y) {
            int size_x = v / size_y;
            if (size_x * size_y == v) {
                if (size_y > m || size_x > n) continue;

                int y0 = y - size_y + 1; if (y0 < 0) y0 = 0;
                int y1 = (y + size_y - 1 > m-1) ? m - size_y : y;
                int x0 = x - size_x + 1; if (x0 < 0) x0 = 0;
                int x1 = (x + size_x - 1 > n-1) ? n - size_x : x;
                
                //printf("Size: %d %d\n", size_y, size_x);
                //printf("POss: %d %d %d %d\n", y0, y1, x0, x1);

                for (int rect_y0 = y0; rect_y0 <= y1; ++rect_y0) {
                    for (int rect_x0 = x0; rect_x0 <= x1; ++rect_x0) {
                        bool okay = true;

                        for (int j = 0; j < data_count; ++j) {
                            if (j != i && (is_in(data[j][0], rect_y0, rect_y0 + size_y) && is_in(data[j][1], rect_x0, rect_x0 + size_x))) {
                                okay = false;
                                break;
                            }
                        }
                        if (okay) {
                            int count = possible_count[i]++;
                            possible[i][count][0] = rect_y0;
                            possible[i][count][1] = rect_x0;
                            possible[i][count][2] = rect_y0 + size_y;
                            possible[i][count][3] = rect_x0 + size_x;
                        }
                    }
                }
            }
        }
    }

    int positions[36] = {};
    int try_fill[36][36];

    while (true) {
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                try_fill[i][j] = 0;

        bool okay_fill = true;
        for (int i = 0; i < data_count; ++i) {
            int j = positions[i];
            for (int y = possible[i][j][0]; y < possible[i][j][2]; ++y) {
                for (int x = possible[i][j][1]; x < possible[i][j][3]; ++x) {
                    if (try_fill[y][x] == 0) {
                        try_fill[y][x] = i+1;
                    } else {
                        okay_fill = false;
                        break;
                    }
                }
                if (okay_fill == false) break;
            }
            if (okay_fill == false) break;
        }

        if (okay_fill) {
            for (int i = 0; i < m; ++i) {
                for (int j = 0; j < n; ++j) {
                    printf("%d ", try_fill[i][j]);
                }
                printf("\n");
            }
            break;
        }

        int index = 0;
        while (true)
        {
            if (++positions[index] >= possible_count[index]) {
                positions[index] = 0;
                ++index;
            } else {
                break;
            }
        }
        
    }

    return 0;
}