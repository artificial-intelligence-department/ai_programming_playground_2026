// в 3 і 4 тест-кейсах в файлі помилки
#include <iostream>
using namespace std;

int main() {
    int sum;
    int age;
    int card;
    int day;
    int discount = 0;
    int final_sum;

    cin >> sum;
    if (sum < 0 or sum > 1000000 or cin.fail()) {
        cout << "Помилка. Число має бути від 0 до 1000000\n";
        return 0;
    }
    cin >> age;
    if (age < 0 or age > 120 or cin.fail()) {
        cout << "Помилка. Число має бути від 0 до 120\n";
        return 0;
    }
    cin >> card;
    if (card < 0 or card > 1 or cin.fail()) {
        cout << "Помилка. Число має бути 0 або 1\n";
        return 0;
    }
    cin >> day;
    if (day < 1 or day > 7 or cin.fail()) {
        cout << "Помилка. Число має бути від 1 до 7\n";
        return 0;
    }
    
    if (age <= 12 or age >= 60) discount += 10;
    if (day == 6 or day == 7) discount += 5;
    if (card == 1) discount += 3;
    if (sum >= 1000) discount += 2;

    if (discount > 15) discount = 15;

    final_sum = (sum/100)*(100-discount);

    cout << discount << "\n";
    cout << sum - final_sum << "\n";
    cout << final_sum << "\n";

    return 0;
}