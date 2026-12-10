// Andrii Sachkovskyi AI-11 Algotester 0021
#include <iostream>

using namespace std;

// рекурсивна функція: бере найбільшу купюру і викликає себе для залишку суми з меншими купюрами
int count(const int notes[], int idx, int n){
    if (n == 0) return 0;
    return n / notes[idx] + count(notes, idx - 1, n % notes[idx]);
}
int main(){
    // одновимірний масив: зберігає всі номінали купюр від найменшого до найбільшого
    int notes[9] = {1, 2, 5, 10, 20, 50, 100, 200, 500};
    int n;
    cin >> n;
    cout << count(notes, 8, n);
}
