#include <iostream>
#include <string>
using namespace std;

int main() {
    int n;
    cin >> n;
    string line;
    getline(cin, line); 

    int cnt = 0;
    for (int i = 0; i < n; i++) {
        getline(cin, line);
        for (size_t j = 0; j < line.size(); j++) {
            if (line[j] == '#' && (j == 0 || line[j - 1] != '#')) {
                cnt++;
            }
        }
    }
    cout << cnt << endl;
    return 0;
}