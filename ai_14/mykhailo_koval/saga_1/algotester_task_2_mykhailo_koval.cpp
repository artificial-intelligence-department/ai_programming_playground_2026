#include <iostream>

using namespace std;

int main() {
    int n;
    cin >> n;

    if (n == 0) {
        cout << 0;
        return 0;
    }

    int temp = n;
    int count = 0;
    while (temp != 0) {
        temp /= 10;
        count++;
    }

    int* arr = new int[count];
    
    for (int i = count - 1; i >= 0; i--) {
        arr[i] = n % 10;
        n /= 10;
    }

    bool valid_pr = false;
    if(arr[0] == 5 && (arr[1] == 1 || arr[1] == 2 || arr[1] == 3 || arr[1] == 4 || arr[1] == 5)){
        valid_pr = true;
    }

    for(int i = 0; i < count; i++){
        if((i + 1) % 2 == 1){
            arr[i] *= 2;
        }
    }

    long sum = 0;
    for(int i = 0; i < count; i++){
        sum += arr[i];
    }

    if(sum % 10 == 0 && valid_pr){
        cout << "VALID";
    } else {
        cout << "BAD";
    }

    delete[] arr;
    return 0;
}