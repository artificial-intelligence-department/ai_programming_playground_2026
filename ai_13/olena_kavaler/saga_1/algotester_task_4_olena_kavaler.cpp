
#include <iostream>
using namespace std;

const int MAX_LEN = 100000;
const int LETTERS = 26;

struct Node {
    int cube;
    Node *next;
};

char s[MAX_LEN + 1];
Node *neighbors[MAX_LEN];
int group[MAX_LEN];
int cubeQueue[MAX_LEN];
int letterCount[MAX_LEN][LETTERS];

void addNeighbor(int from, int to) {
    Node *node = new Node;
    node->cube = to;
    node->next = neighbors[from];
    neighbors[from] = node;
}

int main() {
    cin >> s;
    int len = 0;
    // Вимога 8: цикл do while, бо рядок непорожній і хоча б один символ точно є
    do {
        len++;
    } while (s[len] != '\0');
    for (int i = 0; i < len; i++) {
        if (s[i] < 'a' || s[i] > 'z') {
            cout << "Некоректні вхідні дані" << endl;
            return 0;
        }
        neighbors[i] = nullptr;
        group[i] = -1;
    }
    int m;
    cin >> m;
    for (int k = 0; k < m; k++) {
        int a, b;
        cin >> a >> b;
        if (a < 1 || a > len || b < 1 || b > len || a == b) {
            continue;
        }
        addNeighbor(a - 1, b - 1);
        addNeighbor(b - 1, a - 1);
    }
    int groups = 0;
    for (int start = 0; start < len; start++) {
        // Вимога 11: continue пропускає вже розфарбовані кубики, а break нижче зупиняє пошук найменшої букви
        if (group[start] != -1) {
            continue;
        }
        group[start] = groups;
        int head = 0;
        int tail = 0;
        cubeQueue[tail] = start;
        tail++;
        // Вимога 9: цикл while, бо невідомо наперед, скільки кубиків буде в групі
        while (head < tail) {
            int cube = cubeQueue[head];
            head++;
            for (Node *node = neighbors[cube]; node != nullptr; node = node->next) {
                if (group[node->cube] == -1) {
                    group[node->cube] = groups;
                    cubeQueue[tail] = node->cube;
                    tail++;
                }
            }
        }
        groups++;
    }
    for (int i = 0; i < len; i++) {
        letterCount[group[i]][s[i] - 'a']++;
    }
    for (int i = 0; i < len; i++) {
        int letter;
        for (letter = 0; letter < LETTERS; letter++) {
            if (letterCount[group[i]][letter] > 0) {
                break;
            }
        }
        s[i] = 'a' + letter;
        letterCount[group[i]][letter]--;
    }
    cout << s << endl;
    for (int i = 0; i < len; i++) {
        Node *node = neighbors[i];
        while (node != nullptr) {
            Node *nextNode = node->next;
            delete node;
            node = nextNode;
        }
    }
    return 0;
}