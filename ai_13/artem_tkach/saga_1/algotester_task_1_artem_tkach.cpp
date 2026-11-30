#include <iostream>
#include <cstring>
using namespace std;

// власна структура: назва й ціна разом
struct Name {
    char text[11];
    int price;
};

int calcPrice(const char* word, const int* cost, int budget) {
    // вказівник: прохід по символах слова
    const char* p = word;
    int sum = 0;
    // while: довжина слова невідома
    while (*p != '\0') {
        int idx = *p - 'a';
        sum += cost[idx];
        // break (і continue в chooseBest): бюджет перевищено
        if (sum > budget) {
            break;
        }
        p++;
    }
    return sum;
}

void readCosts(int cost[], int m) {
    for (int i = 0; i < 26; i++) {
        cost[i] = 0;
    }
    for (int i = 0; i < m; i++) {
        char letter;
        int value = 0;
        cin >> letter >> value;
        cost[letter - 'a'] = value;
    }
}

const Name* chooseBest(Name names[], int n, const int* cost, int k) {
    const Name* best = nullptr;
    int i = 0;
    while (i < n) {
        names[i].price = calcPrice(names[i].text, cost, k);
        if (names[i].price > k) {
            i++;
            continue;
        }
        if (best == nullptr) {
            best = &names[i];
        } else if (names[i].price > best->price) {
            best = &names[i];
        } else if (names[i].price == best->price) {
            int cmp = strcmp(names[i].text, best->text);
            if (cmp < 0) {
                best = &names[i];
            }
        }
        i++;
    }
    return best;
}

int main() {
    int m = 0;
    int n = 0;
    int k = 0;
    cin >> m >> n >> k;
    // одновимірний масив: ціна кожної літери
    int cost[26];
    readCosts(cost, m);
    Name names[1000];
    for (int i = 0; i < n; i++) {
        cin >> names[i].text;
    }
    const Name* best = chooseBest(names, n, cost, k);
    cout << best->text << endl;
    return 0;
}
