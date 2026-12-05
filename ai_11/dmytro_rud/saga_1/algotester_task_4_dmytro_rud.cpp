#include <iostream>
#include <string>

using namespace std;

struct Party {
    string name;
    bool selected = false;
};

int main() {
    const int MAX_PARTIES = 47;
    Party parties[MAX_PARTIES];
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i) {
        char left, right;
        cin >> left >> right >> parties[i].name;
    }
    string choice;
    cin >> choice;
    for (int i = 0; i < n; ++i) {
        Party* current = &parties[i];
        if (current->name == choice) {
            current->selected = true;
            break;
        }
    }
    for (int i = 0; i < n; ++i) {
        if (parties[i].selected) {
            cout << "[/] ";
        } else {
            cout << "[ ] ";
        }
        cout << parties[i].name << '\n';
    }
    return 0;
}
