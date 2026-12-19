#include <iostream>
using namespace std;
int main() {
    int sum, age, card, day;
    bool isCorrect = false;
    if(!(cin>>sum)) {
        cout << "Incorrect sum!";
        return 1;
    }
    if(!(cin>>age)) {
        cout << "Incorrect age!";
        return 1;
    }
    if(!(cin>>card)) {
        cout << "Incorrect card!";
        return 1;
    }
    if(!(cin>>day)) {
        cout << "Incorrect day!";
        return 1;
    }
    int percent =0;
    if (age<=12 || age>=60) {
        percent+=10;
    }
    switch (day) {
        case 6: {
            percent+=5;
            break;
        }
        case 7: {
            percent+=5;
            break;
        }
        default: {
            break;
        }
    }
    if (card==1) {
        percent+=3;
    }
    if (sum>=100000) {
        percent +=2;
    }

    if(percent>15) {
        percent = 15;
    }
    int price_decrease = sum*percent/100;
    int final_sum = sum - price_decrease;

    cout << percent << endl;
    cout << price_decrease << endl;
    cout << final_sum << endl;
}