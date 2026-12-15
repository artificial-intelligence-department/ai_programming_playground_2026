#include <iostream>
using namespace std;

int main() {
    long long B;
    int n;
    cin >> n;
    if(cin.fail()){
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: введіть правильне значення" << endl;
        return 0;
    }
    cin >> B;
    if(cin.fail()){
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: введіть правильне значення" << endl;
        return 0;
    }

    long long * arr = new long long[n];
    for(int i = 0; i < n; i++) {
        cin >> arr[i];
        if(cin.fail()){
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: введіть правильне значення" << endl;
        return 0;
    }
    }

    int count = 0;
    int SUM = 0;
    int summax = 0;

    for(int i = 0; i < n-1; i++) {
        for(int j = i+1; j < n; j++) {
            if((arr[i] + arr[j]) <= B) {
                SUM = arr[i] + arr[j];
                if(summax < SUM) {
                    summax = SUM;
                    count++;
                }
            }
        }
    }

    if(count == 0) {
        cout << "NO" << endl;
    }
    else{
        cout << summax << endl;
        cout << count << endl;
    }

    delete[] arr;

    return 0;
}
