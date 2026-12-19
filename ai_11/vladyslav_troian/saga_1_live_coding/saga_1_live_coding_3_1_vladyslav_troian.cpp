#include <iostream>
using namespace std;

bool valid(int &num)
{
    cin >> num;
    if (cin.fail()){
        cout << "Неправильний ввід" << endl;
        return false;
    }
    return true;
}

int main()
{
    int sum;
    int age;
    int card;
    int day;
    int percent = 0;
    int result;
    if (valid(sum)){
        if (sum < 0 || sum > 1000000){
            cout << "Неправильний ввід" << endl;
            return 0;
        }
    }
    if (valid(age)){
        if (age < 0 || age > 120){
            cout << "Неправильний ввід" << endl;
            return 0;
        }
    }
    if (valid(card)){
        if (card != 1 && card != 0){
            cout << "Неправильний ввід" << endl;
            return 0;
        }
    }
    if (valid(day)){
        if (day < 1 || day > 7){
            cout << "Неправильний ввід" << endl;
            return 0;
        }
    }
    
    if (age <= 12 || age >= 60){
        percent += 10;
    }
    if (day == 6 || day == 7){
        percent += 5;
    }
    if (card == 1){
        percent += 3;
    }
    if (percent > 15){
        percent = 15;
    }
    if (sum >= 1000){
        percent += 2;
    }
    if (percent != 0){
        result = sum*percent/100;
    }
    cout << percent << endl;
    cout << result << endl;
    cout << sum-result << endl;
    return 0;
}