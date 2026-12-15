#include <iostream>
using namespace std;

const char codes[6] = {'A', 'B', 'C', 'D', 'E', 'F'}; 

int convertToBase(char arr[], int n, int base){
    int counter = 0;

    if(n < base){
        arr[counter] = n + '0';
        return counter + 1;
    }

    do{
        arr[counter] = n % base + '0';
        n /= base;
        counter++;
    } while(n != 0);

    if(base == 16){
        for(int j = 0; j < counter; j++){
            if(arr[j] >= 'A' && arr[j] <= 'F'){
                arr[j] = codes[(int)arr[j] - 10];
            }
        }
    }
    return counter;
}

bool isPalindrome(char arr[], int count){
    for(int i = 0; i < count; i++){
        if(arr[i] != arr[count - i - 1]){
            return false;
        }
    }
    return true;
}

int main(){

    int n;
    if(!(cin >> n) || n < 0 || n > 10000000000){
        cout << "Помилка!" << endl;
        return 1;
    }

    int base;
    if(!(cin >> base) || base < 2 || base > 16){
        cout << "Помилка" << endl;
        return 1;
    }

    char baseResult[10];

    int count = convertToBase(baseResult, n, base);
    if(count == 1){
        cout << baseResult[0] << endl;
    }
    else{
        for(int i = count - 1; i >= 0; i--){
            cout << baseResult[i]; 
        }   
        cout << endl;
    }
    cout << count << endl;
    if(isPalindrome(baseResult, count)){
        cout << "YES" << endl;
    }
    else{
        cout << "NO" << endl;
    }

    return 0;
}