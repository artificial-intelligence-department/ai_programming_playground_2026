#include <iostream>
#include <cctype>

using namespace std;

int main() {
    // n - number
    /*
    char buffer[256];
    cin.getline(buffer, 255);
    if (cin.fail()) {
        cin.clear();
        cin.ignore(256, '\n');
        cout << "Помилка: некоректний ввід.\n";
        return 0;
    }

    int inputNum = 0;
    bool isInput = false;
    long long inputValue = 0;
    long long n, b;
    bool valid = true;
    for (int i = 0; i < 255; ++i) {
        char c = buffer[i];
        if (buffer[i] == '\0') { break; }
        if (c == ' ' || c == '\n' || c == '\t') {
            if (isInput) {
                cout << "ADDED " << inputValue; 
                if (inputNum == 0) {
                    n = inputValue;
                } else if (inputNum == 1) {
                    b = inputValue;
                } else {
                    valid = false; break;
                }
                isInput = false;
                ++inputNum;
                if (inputNum == 2) { break; }
            }
            continue; 
        }
        if (isdigit((unsigned char)c) == false) { cout << "INVALDASLD"; valid = false; break; }
        if (isInput) { inputValue = inputValue * 10LL + (c - '0'); }
        else { cout << "SET"; isInput = true; inputValue = (c - '0'); }
    }
    cout << "IMASDWGE";
    if (valid == false) {
        cout << "Помилка: некоректний ввід.\n";
        return 0;
    }
    */
    long long n, b;
    cin >> n;
    if (cin.fail() || n < 0 || n > 1000000000) {
        cin.clear();
        cin.ignore(256, '\n');
        cout << "Помилка: некоректний ввід.\n";
        return 0;
    }
    cin >> b;
    if (cin.fail() || n < 0 || n > 1000000000) {
        cin.clear();
        cin.ignore(256, '\n');
        cout << "Помилка: некоректний ввід.\n";
        return 0;
    }

    char chars[] = {'0','1','2','3','4','5','6','7','8','9','A','B','C','D','E','F'};
    char output[65];
    long long  size = 0;
    
    long long baseCur = b; while (baseCur <= n) {baseCur *= b;} baseCur /= b;
    while (baseCur > 0) {
        long long k = n / baseCur;
        output[size++] = chars[k];
        n -= k * baseCur;
        baseCur /= b;
    }
    output[size] = '\0';

    bool isPolydrom = true;

    for (int i = 0; i < size / 2; ++i) {
        if (output[i] != output[size-i-1]) {
            isPolydrom = false;
            break;
        }
    }

    cout << output << '\n';
    cout << size << '\n';
    if (isPolydrom) {
        cout << "YES\n";
    } else {
        cout << "NO\n";
    }

    return 0;
}