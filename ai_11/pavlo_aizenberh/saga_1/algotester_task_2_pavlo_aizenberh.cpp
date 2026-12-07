//Коля, Вася і лабіринт
#include <iostream>
using namespace std;

// Вимога 4: цілочисельна константа
const int N = 100001;

// Вимога 16: власна структура даних для зберігання ребра
struct Edge {
    int to;
    int next;
};

Edge edges[2 * N];
int head[N];
int degree[N];
int queue[N];
int edgeCount = 0;

// Вимога 13: функція з параметрами для додавання ребра
void addEdge(int a, int b) {
    edges[edgeCount].to = b;
    edges[edgeCount].next = head[a];
    head[a] = edgeCount;
    edgeCount++;
}

int main() {
    // Вимога 1: цілочисельні змінні
    int n, a, b;

    // Вимога 15: введення даних
    cin >> n;

    // Вимога 10: цикл for для ініціалізації масиву
    for (int i = 1; i <= n; i++) {
        head[i] = -1;
    }

    for (int i = 0; i < n; i++) {
        cin >> a >> b;

        addEdge(a, b);
        addEdge(b, a);

        degree[a]++;
        degree[b]++;
    }

    int first = 0;
    int last = 0;

    // Вимога 5: перевірка степеня вершини
    for (int i = 1; i <= n; i++) {
        if (degree[i] == 1) {
            queue[last++] = i;
        }
    }

    // Вимога 9: цикл while для видалення висячих вершин
    while (first < last) {
        int v = queue[first++];
        degree[v] = 0;

        int i = head[v];

        while (i != -1) {
            int u = edges[i].to;

            if (degree[u] > 0) {
                degree[u]--;

                if (degree[u] == 1) {
                    queue[last++] = u;
                }
            }

            i = edges[i].next;
        }
    }

    int count = 0;

    for (int i = 1; i <= n; i++) {
        if (degree[i] > 0)
            count++;
    }

    // Вимога 15: виведення результатів
    cout << count << endl;

    for (int i = 1; i <= n; i++) {
        if (degree[i] > 0)
            cout << i << " ";
    }

    return 0;
}