#include <iostream>
#include <string>

using namespace std;

int main() {
    string song;
    cin >> song;
    int variants = 1;
    for (size_t i = 1; i < song.size(); ++i) {
        if (song[i] != song[i - 1]) {
            ++variants;
        }
    }
    cout << variants << '\n';
    return 0;
}
