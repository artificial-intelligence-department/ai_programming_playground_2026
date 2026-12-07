#include <iostream>
#include <string>
using namespace std;

string insertBest(const string& s, char c){
    int pos = s.size();
    for (int i = 0; i < (int)s.size(); i++){
        if (s[i] > c){
            pos = i;
            break;
        }
    }
    return s.substr(0, pos) + c + s.substr(pos);
}

int main(){
    int n;
    char c;
    cin >> n >> c;

    string best;
    for (int i = 0; i < n; i++){
        string s;
        cin >> s;
        string candidate = insertBest(s, c);
        if (i == 0 || candidate < best) best = candidate;
    }
    cout << best << endl;
    return 0;
}