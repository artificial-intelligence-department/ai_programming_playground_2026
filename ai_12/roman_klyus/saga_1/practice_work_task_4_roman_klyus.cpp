#include <iostream>

using namespace std;

int main() {
    double sum {0}, num {0};
    cout << "Введіть 5 дробових чисел.\n";
    for (int i {1}; i <= 5; i++) {
        cout << "Число " << i << " > ";
        cin >> num;
        sum += num;
        cout << "Середнє арифметичне " << i << " чисел: " << sum / i << endl;
    }
}