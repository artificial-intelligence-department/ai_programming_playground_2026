#include <iostream>
#include <string>
using namespace std;

int main(){
    int n;
    string s;
    cin >> n >> s;

    // Критерій 17: вказівник для доступу до символів рядка.
    const char* p = s.c_str();

    int length = 1, best = 1;

    // Критерій 11: break і continue для керування циклом.
    for (int i = 1; i < n; i++){
        if (p[i] <= p[i - 1]){
            length = 1;
            continue;
        }

        length++;

        if (length > best){
            best = length;
        }

        if (best == 26){
            break;
        }
    }

    cout << best << endl;

    return 0;
}