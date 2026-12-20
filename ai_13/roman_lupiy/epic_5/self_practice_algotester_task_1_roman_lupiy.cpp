#include <iostream>
#include <string>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    char ch;
    if (!(cin >> n >> ch)) {
        return 0;
    }

    string answer;
    for (int i = 0; i < n; ++i) {
        string current;
        cin >> current;

        string candidate;
        candidate.reserve(current.size() + 1);

        bool placed = false;
        for (char symbol : current) {
            if (!placed && symbol > ch) {
                candidate.push_back(ch);
                placed = true;
            }
            candidate.push_back(symbol);
        }
        if (!placed) {
            candidate.push_back(ch);
        }

        if (i == 0 || candidate < answer) {
            answer = move(candidate);
        }
    }

    cout << answer << '\n';
    return 0;
}