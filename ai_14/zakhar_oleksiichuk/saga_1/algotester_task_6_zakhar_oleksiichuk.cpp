#include <iostream>

using namespace std;

struct Rect {
    int ax;
    int ay;
    int bx;
    int by;
};

struct Seg {
    int l;
    int r;
};

int main() {
    int n, m, k;
    cin >> n >> m >> k;
    
    Rect rects[77];
    for (int i = 0; i < k; i++) {
        cin >> rects[i].ax >> rects[i].ay >> rects[i].bx >> rects[i].by;
    }
    
    long long covered = 0;
    Seg segments[100];
    
    for (int y = 0; y < m; y++) {
        int count = 0;
        
        for (int i = 0; i < k; i++) {
            if (rects[i].ax >= rects[i].bx || y < rects[i].ay || y >= rects[i].by) continue;
            segments[count].l = rects[i].ax;
            segments[count].r = rects[i].bx;
            count++;
        }
        // Критерій 11: в коді використано оператори break і continue
        if (count == 0) continue;
        
        for (int i = 0; i < count-1; i++) {
            for (int j = 0; j < count-1-i; j++) {
                if (segments[j].l > segments[j+1].l) {
                    Seg temp = segments[j];
                    segments[j] = segments[j+1];
                    segments[j+1] = temp;
                }
            }
        }
        
        long long rowCovered = 0;
        int curL = segments[0].l;
        int curR = segments[0].r;
        
        for (int i = 1; i < count; i++) {
            if (segments[i].l <= curR ) {
                if (segments[i].r > curR) curR = segments[i].r;
            }
            else {
                rowCovered += (curR - curL);
                curL = segments[i].l;
                curR = segments[i].r;
            }
            
            if (curL == 0 && curR == n) break;
        }
        rowCovered += (curR-curL);
        covered += rowCovered;
    }
    
    long long total = (long long)n*m;
    cout << (total - covered) << endl;
    return 0;
}