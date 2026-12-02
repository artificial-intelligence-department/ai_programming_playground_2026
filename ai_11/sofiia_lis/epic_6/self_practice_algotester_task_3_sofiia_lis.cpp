/*
Епік 6. Algotester self-practice task 3 "Відрізки на прямій"
Авторка: Софія Ліс
Група: ші-11
*/

#include <iostream>

using namespace std;

struct Point {
    int x;
    int y;
};

bool lessPoint(Point a, Point b) {
    if (a.x != b.x) {
        return a.x < b.x;
    }
    return a.y < b.y;
}

void merge(Point* arr, Point* tmp, int left, int mid, int right) {
    int i = left;
    int j = mid;
    int t = left;

    while (i < mid && j < right) {
        if (!lessPoint(arr[j], arr[i])) {
            tmp[t] = arr[i];
            i++;
        } else {
            tmp[t] = arr[j];
            j++;
        }
        t++;
    }

    while (i < mid) {
        tmp[t] = arr[i];
        i++;
        t++;
    }

    while (j < right) {
        tmp[t] = arr[j];
        j++;
        t++;
    }

    for (int p = left; p < right; p++) {
        arr[p] = tmp[p];
    }
}

void mergeSort(Point* arr, Point* tmp, int left, int right) {
    if (right - left <= 1) {
        return;
    }

    int mid = (left + right) / 2;
    mergeSort(arr, tmp, left, mid);
    mergeSort(arr, tmp, mid, right);
    merge(arr, tmp, left, mid, right);
}

int main() {
    int n;
    cin >> n;

    Point* points = new Point[n];
    Point* tmp = new Point[n];

    for (int i = 0; i < n; i++) {
        cin >> points[i].x >> points[i].y;
    }

    mergeSort(points, tmp, 0, n);

    int unique = 0;
    for (int i = 0; i < n; i++) {
        if (unique == 0 || points[i].x != points[unique - 1].x || points[i].y != points[unique - 1].y) {
            points[unique] = points[i];
            unique++;
        }
    }

    int maxPairs = unique * (unique - 1) / 2 + 1;
    Point* sides = new Point[maxPairs];
    Point* tmpSides = new Point[maxPairs];
    int count = 0;

    for (int i = 0; i < unique; i++) {
        for (int j = i + 1; j < unique; j++) {
            if (points[j].x != points[i].x) {
                break;
            }

            sides[count].x = points[i].y;
            sides[count].y = points[j].y;
            count++;
        }
    }

    mergeSort(sides, tmpSides, 0, count);

    long long answer = 0;
    int i = 0;

    while (i < count) {
        int j = i;

        while (j < count && sides[j].x == sides[i].x && sides[j].y == sides[i].y) {
            j++;
        }

        long long c = j - i;
        answer += c * (c - 1) / 2;
        i = j;
    }

    cout << answer << '\n';

    delete[] points;
    delete[] tmp;
    delete[] sides;
    delete[] tmpSides;

    return 0;
}
