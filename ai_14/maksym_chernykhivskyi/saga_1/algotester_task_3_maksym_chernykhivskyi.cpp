#include <iostream>
#include <string>

using namespace std;

int main() {
    int k;
    cin >> k;
    
    int count = 0;
    string str;
    cin >> str;
    
    size_t pos = 0;
    
    // Критерій 9: цикл while - шукає всі входження рядка "TOILET" у str
    while ((pos = str.find("TOILET", pos)) != string::npos) {
        count ++;
        pos += 6;
    }
    
    string output = count >= k ? "YES" : "NO";
    cout << output;
    return 0;
}