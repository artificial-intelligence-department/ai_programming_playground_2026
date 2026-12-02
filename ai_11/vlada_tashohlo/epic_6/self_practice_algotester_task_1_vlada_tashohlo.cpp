#include <iostream>
#include <cstring>

using namespace std;

const int MAX_NAME_LENGTH = 21;

// Опис однієї команди; команди подані у рейтинговому порядку.
struct Team {
    char name[MAX_NAME_LENGTH];
    char region[MAX_NAME_LENGTH];
    char university[MAX_NAME_LENGTH];
    bool advanced;
};

int countQualifiedTeams(Team* teams, int n, int topCount, int perUniversityLimit);

int main() {
    int n, m, k;
    cin >> n >> m >> k;

    Team* teams = new Team[n];
    for (int i = 0; i < n; ++i) {
        cin >> teams[i].name >> teams[i].region >> teams[i].university;
        teams[i].advanced = false;
    }

    cout << countQualifiedTeams(teams, n, m, k) << '\n';

    delete[] teams;
    return 0;
}

// Спершу відбираємо дозволені команди з топу, потім додаємо
// найкращу команду з кожного регіону без представника.
int countQualifiedTeams(Team* teams, int n, int topCount, int perUniversityLimit) {
    int topLimit = (topCount < n) ? topCount : n;
    int qualified = 0;

    for (int i = 0; i < topLimit; ++i) {
        int universityCount = 0;
        for (int j = 0; j < i; ++j) {
            if (teams[j].advanced &&
                strcmp(teams[j].university, teams[i].university) == 0) {
                ++universityCount;
            }
        }

        if (universityCount < perUniversityLimit) {
            teams[i].advanced = true;
            ++qualified;
        }
    }

    for (int i = topLimit; i < n; ++i) {
        bool regionAlreadyRepresented = false;

        for (int j = 0; j < i; ++j) {
            if (teams[j].advanced &&
                strcmp(teams[j].region, teams[i].region) == 0) {
                regionAlreadyRepresented = true;
                break;
            }
        }

        if (!regionAlreadyRepresented) {
            teams[i].advanced = true;
            ++qualified;
        }
    }

    return qualified;
}
