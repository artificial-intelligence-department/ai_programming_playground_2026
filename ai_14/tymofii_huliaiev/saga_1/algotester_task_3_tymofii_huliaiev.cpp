#include <iostream>
#include <string>

using namespace std;

// Своя структура даних: рахунок двох гравців зберігається разом в одному об'єкті
struct Score {
    int kolya;
    int vasya;
};

bool isSetFinished(const Score &score) {
    int leader = max(score.kolya, score.vasya);
    int diff = score.kolya - score.vasya;
    if (diff < 0) {
        diff = -diff;
    }
    return leader >= 11 && diff >= 2;
}

void addPoint(Score &current, char winner) {
    if (winner == 'K') {
        current.kolya++;
    } else {
        current.vasya++;
    }
}

int main() {
    int n;
    string serves;
    cin >> n >> serves;

    Score sets = {0, 0};
    Score current = {0, 0};

    // For цикл: перебираємо всі подачі по черзі
    for (int i = 0; i < n; i++) {
        addPoint(current, serves[i]);
        if (isSetFinished(current)) {
            if (current.kolya > current.vasya) {
                sets.kolya++;
            } else {
                sets.vasya++;
            }
            current = {0, 0};
        }
    }

    cout << sets.kolya << ":" << sets.vasya << endl;
    if (current.kolya != 0 || current.vasya != 0) {
        cout << current.kolya << ":" << current.vasya << endl;
    }
    return 0;
}