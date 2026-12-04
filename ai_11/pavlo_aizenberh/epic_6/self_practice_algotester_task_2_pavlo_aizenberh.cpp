#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

struct Point {
    int x;
    int y;
};

struct Node {
    int minY;
    int maxY;
    Node* left;
    Node* right;
};


void addPoint(Node*& node, int left, int right, const Point& p) {
    if (node == nullptr) {
        node = new Node{p.y, p.y, nullptr, nullptr};
    }

    if (p.y < node->minY) {
        node->minY = p.y;
    }

    if (p.y > node->maxY) {
        node->maxY = p.y;
    }

    if (left == right) {
        return;
    }

    int middle = left + (right - left) / 2;

    if (p.x <= middle) {
        addPoint(node->left, left, middle, p);
    } else {
        addPoint(node->right, middle + 1, right, p);
    }
}


void findLimits(const Node* node, int left, int right,
                int from, int to, int& minY, int& maxY) {
    if (node == nullptr || right < from || left > to) {
        return;
    }


    if (from <= left && right <= to) {
        if (node->minY < minY) {
            minY = node->minY;
        }

        if (node->maxY > maxY) {
            maxY = node->maxY;
        }

        return;
    }

    int middle = left + (right - left) / 2;

    findLimits(node->left, left, middle, from, to, minY, maxY);
    findLimits(node->right, middle + 1, right, from, to, minY, maxY);
}

long long distanceSquared(int dx, int height, int minY, int maxY) {
    int up = maxY;
    int down = height - minY;

    int dy = up;
    if (down < up) {
        dy = down;
    }

    return 1LL * dx * dx + 1LL * dy * dy;
}

void deleteTree(Node* node) {
    if (node == nullptr) {
        return;
    }

    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

int main() {

    int width, height, count;
    cin >> width >> height >> count;

    Point* points = new Point[count];
    Node* root = nullptr;

    for (int i = 0; i < count; i++) {
        cin >> points[i].x >> points[i].y;
        addPoint(root, 0, width, points[i]);
    }

    long long best = distanceSquared(0, height, root->minY, root->maxY);

    for (int i = 0; i < count; i++) {
        int x = points[i].x;


        int minY = height;
        int maxY = 0;
        findLimits(root, 0, width, x + 1, width, minY, maxY);

        long long current = distanceSquared(x, height, minY, maxY);
        if (current < best) {
            best = current;
        }


        minY = height;
        maxY = 0;
        findLimits(root, 0, width, 0, x - 1, minY, maxY);

        current = distanceSquared(width - x, height, minY, maxY);
        if (current < best) {
            best = current;
        }
    }

    cout << fixed << setprecision(10) << sqrt((long double)best) << '\n';

    deleteTree(root);
    delete[] points;
}