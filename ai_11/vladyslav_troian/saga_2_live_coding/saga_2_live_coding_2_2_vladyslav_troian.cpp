#include <iostream>
using namespace std;

int main()
{
    int n;
    int L;
    cin >> n;
    if (cin.fail()){
        cout << "Неприпустиме значення" << endl;
        return 0;
    } else if (n < 1 || n > 2000){
        cout << "Неприпустиме значення" << endl;
        return 0;
    }
    cin >> L;
    if (cin.fail()){
        cout << "Неприпустиме значення" << endl;
        return 0;
    } else if (L < 1 || L > 1000000){
        cout << "Неприпустиме значення" << endl;
        return 0;
    }
    int *t = new int[n];
    for (int i = 0; i < n; i++){
        cin >> t[i];
        if (cin.fail()){
            cout << "Неприпустиме значення" << endl;
            delete[] t;
            return 0;
        } else if (t[i] < 1 || t[i] > 10000){
            cout << "Неприпустиме значення" << endl;
            delete[] t;
            return 0;
        }
    }

    int max_count = 1;
    int sum = 0;
    int MAX = 0;
    int pos = 0;
    int cur_L = 0;
    for (int i = 0; i < n; i++){
        sum = t[i];
        for (int j = i+1; j < n; j++){
            if (sum > L){
                break;
            }
            sum += t[j];
            if (sum < L){
                max_count++;
            } else if (sum == L){
                max_count++;
                if (MAX < max_count){
                    MAX = max_count;
                    pos = i+1;
                    cur_L = sum;
                }
                max_count = 1;
                sum = t[i];
            } else if (sum > L){
                if (MAX < max_count){
                    MAX = max_count;
                    pos = i+1;
                    cur_L = sum - t[j];
                }
                max_count = 1;
                sum = t[i]+t[j];
            }
        }
    }

    cout << MAX << " ";
    cout << pos << endl;
    cout << cur_L << endl;
    delete[] t;
    return 0;
}