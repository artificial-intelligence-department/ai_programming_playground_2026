#include <iostream>
using namespace std;

const int MAXN = 100000;

struct Node {
    int vertex;
    Node* next;
};

Node* head[MAXN];

//використано одновимірні масиви для позначення статусу поточної вершини, її "батька", та чи належить вона циклу
int state[MAXN];
int parent[MAXN];
bool inCycle[MAXN];

bool found = false;
int cycleCount = 0;

void addEdge(int a, int b) {
    Node* newNode = new Node;

    newNode->vertex = b;
    newNode->next = head[a];

    head[a] = newNode;
}

//використано рекурсивну функцію для пошуку вглиб
void dfs(int v, int p) {
    state[v] = 1;
    parent[v] = p;

    Node* current = head[v];

    //використано цикл while для перегляду усіх сусідніх вершин
    while (current != nullptr && !found) {
        int u = current->vertex;

        if (u != p) {
            if (state[u] == 0) {
                dfs(u, v);
            }
            else if (state[u] == 1) {
                int x = v;

                while (x != u) {
                    inCycle[x] = true;
                    cycleCount++;
                    x = parent[x];
                }

                inCycle[u] = true;
                cycleCount++;

                found = true;
            }
        }

        current = current->next;
    }

    state[v] = 2;
}

void deleteList(int v) {
    Node* current = head[v];

    while (current != nullptr) {
        Node* temp = current;
        current = current->next;
        delete temp;
    }

    head[v] = nullptr;
}

int main() {
    int n;
    cin >> n;

    for (int i = 1; i <= n; i++) {
        head[i] = nullptr;
        state[i] = 0;
        parent[i] = 0;
        inCycle[i] = false;
    }

    for (int i = 0; i < n; i++) {
        int a, b;
        cin >> a >> b;

        addEdge(a, b);
        addEdge(b, a);
    }

    dfs(1, 0);

    cout << cycleCount << endl;

    for (int i = 1; i <= n; i++) {
        if (inCycle[i]) {
            cout << i << " ";
        }
    }

    cout << endl;

    for (int i = 1; i <= n; i++) {
        deleteList(i);
    }

    return 0;
}