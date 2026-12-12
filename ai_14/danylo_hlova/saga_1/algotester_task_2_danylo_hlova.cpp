#include <iostream>
using namespace std;

const int MAX_N = 100000;

struct Room {
    int firstPassage;
    int degree;
    bool removed;
};

struct Passage {
    int to;
    int next;
};

Room rooms[MAX_N + 1];
Passage passages[2 * MAX_N + 1];
int passageCount = 0;
int deadEnds[MAX_N];

//Критерій 17: в коді використано вказівники
void addPassage(Room* all, int from, int to) {
    passageCount++;
    passages[passageCount].to = to;
    passages[passageCount].next = all[from].firstPassage;
    all[from].firstPassage = passageCount;
    all[from].degree++;
}

int main() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        int a, b;
        cin >> a >> b;
        addPassage(rooms, a, b);
        addPassage(rooms, b, a);
    }

    int size = 0;
    for (int i = 1; i <= n; i++) {
        if (rooms[i].degree == 1) {
            deadEnds[size] = i;
            size++;
        }
    }

    int removedCount = 0;
    while (size > 0) {
        size--;
        int current = deadEnds[size];
        rooms[current].removed = true;
        removedCount++;

        for (int p = rooms[current].firstPassage; p != 0; p = passages[p].next) {
            int neighbour = passages[p].to;
            if (rooms[neighbour].removed) continue;
            rooms[neighbour].degree--;
            if (rooms[neighbour].degree == 1) {
                deadEnds[size] = neighbour;
                size++;
            }
        }
    }

    int left = n - removedCount;
    cout << left << endl;
    for (int i = 1; i <= n; i++) {
        //Критерій 11: в коді використано оператори break і continue
        if (rooms[i].removed) continue;
        cout << i << " ";
        left--;
        if (left == 0) break;
    }
    cout << endl;
    return 0;
}