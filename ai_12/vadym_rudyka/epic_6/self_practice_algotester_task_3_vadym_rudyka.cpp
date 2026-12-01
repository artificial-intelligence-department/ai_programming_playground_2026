#include <iostream>

using namespace std;

const int N = 256;

bool matchBrackets(const string &text, int pairOf[]) {
    int opened[N];   
    int top = 0;

    for (int i = 0; i < (int)text.size(); i++) {
        switch (text[i]) {
            case '(':
            case '[':
                opened[top++] = i;
                break;

            case ')':
                if (top == 0 || text[opened[top - 1]] != '(') return false;
                pairOf[opened[--top]] = i;
                break;

            case ']':
                if (top == 0 || text[opened[top - 1]] != '[') return false;
                pairOf[opened[--top]] = i;
                break;
        }
    }
    return top == 0;
}

void showOrder(const string &text, int pairOf[], int from, int to);

void showType(const string &text, int pairOf[], int from, int to, char bracket) {
    int i = from;
    while (i < to) {
        if (text[i] == bracket && pairOf[i] > 0) {
            int end = pairOf[i];
            showOrder(text, pairOf, i + 1, end); 
            cout << i + 1 << " " << end + 1 << endl;
            pairOf[i] = 0;                       
            i = end;
        }
        i++;
    }
}

void showOrder(const string &text, int pairOf[], int from, int to) {
    showType(text, pairOf, from, to, '[');
    showType(text, pairOf, from, to, '(');
}

int main() {
    string text;
    getline(cin, text);

    int pairOf[N] = {};

    if (matchBrackets(text, pairOf)) {
        cout << "YES" << endl;
        showOrder(text, pairOf, 0, text.size());
    } else {
        cout << "NO" << endl;
    }
    return 0;
}