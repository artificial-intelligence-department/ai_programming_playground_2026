//Допоможе чи заб'є?

#include <iostream>
#include <string>
using namespace std;

int main(){
    long long k;
    string s;
    cin >> k >> s;

    const string pattern = "TOILET";
    int patLen = pattern.size();
    long long count = 0;

    for (int i = 0; i + patLen <= (int)s.size(); ){
        if (s.substr(i, patLen) == pattern){
            count++;
            i += patLen; // не перетинаються — одразу перестрибуємо
        } else {
            i++;
        }
    }

    cout << (count >= k ? "YES" : "NO") << endl;
    return 0;
}
