#include <iostream>
#include <string>
using namespace std;

int main() {
const int WORD_LEN = 6;
const string WORD = "TOILET";
int n;
string s;
cin >> n >> s;
int count = 0;
size_t pos = 0;
while ((pos = s.find(WORD, pos)) != string::npos) {
    count++;
    pos += WORD_LEN;   
}
cout << (count >= n ? "YES" : "NO");
    return 0;
}