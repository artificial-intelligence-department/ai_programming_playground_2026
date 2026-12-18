#include <iostream>
#include <cstdio>

using namespace std;

int main() {

    int n;

        if(!(cin >> n) || n < 0 || n > 1000000000){
            cout << "Не коректний ввід!" << endl;
            return 0;
        }

    int b;

        if(!(cin >> b) || b < 2 || b > 16){
            cout << "Не коректний ввід!" << endl;
            return 0;
        }

    if (n == 0){
        cout << "0" << endl;
        cout << "1" << endl;
        cout << "YES" << endl;
        return 0;
    }

    int temp = n;
    int ost[100000];
    int count = 0;

    while (temp != 0){
        ost[count] = temp % b;
        temp = temp/b;
        count++;
    }

    for (int j = 0; j < count; j++){
        int t = ost[j];
        ost[j] = ost[count-1];
        ost[count-1] = t;
    }

    for (int k = 0; k < count; k++){
        if (ost[k] == 10){
            printf("A");
        }
        else if (ost[k] == 11){
            printf("B");
        }
        else if (ost[k] == 12){
            printf("C");
        }
        else if (ost[k] == 13){
            printf("D");
        }
        else if (ost[k] == 14){
            printf("E");
        }
        else if (ost[k] == 15){
            printf("F");
        }
        else{
        cout << ost[k];      
        }
    }

    cout << endl;

    cout << count << endl;

    bool pal = true;

    for (int i = 0; i < count/2; i++){
        for (int j = count-1; j > i; j--){
            if (ost[i] == ost[j]){
                continue;
            }
            else{
                pal = false;
            }
        }
    }

    if(pal) {
        cout << "YES" << endl;
    }
    else{
        cout << "NO" << endl;
    }

    return 0;
}