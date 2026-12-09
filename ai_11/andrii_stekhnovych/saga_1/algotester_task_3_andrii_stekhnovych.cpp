//  Andrii Stekhnovych AI-11 Task 3 Algotester
// Цікавий масив
#include <iostream>
#include <cmath>
using namespace std;
int main() {
    int n;
    cin >> n;
    // Викоритсання одновимірного масиву для вводу
    int array[n];
    int sum=0;
    // Викоритсання циклу для заповнення масиву та знаходження суми елементів
    for (int i=0; i<n; i++) {
        cin >> array[i];
        sum+=array[i];
    }
    bool isAnswer;
    // Розгалуження if для 
    if (sum%2==1) {
        isAnswer=false;
    } else {
        int curr=0;
        for (int i=0; i<n; i++) {
            curr+=array[i];
            if (curr==sum-curr) {
                isAnswer=true;
                break;
            }
            isAnswer=false;
        }
    }
    if(isAnswer) {
        cout << "TAK" << endl;
    } else {
        cout << "NI" << endl;
    }
}