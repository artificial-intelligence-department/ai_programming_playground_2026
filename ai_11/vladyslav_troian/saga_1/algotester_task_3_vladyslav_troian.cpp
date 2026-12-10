// Числа для малят
#include <iostream>
#include <cstring>
using namespace std;

void sort(char *number, int len)
{
    for (int i = len-1; i >= 0; i--){
        cout << number[i];
    }
    cout << endl;
}

void rev(char *number, int len)
{
    for (int i = 0; number[i] != '\0'; i++){
        for (int j = 0; number[j] != '\0'; j++){
            if (number[i] < number[j]){
                swap(number[i], number[j]);
            }
        }
    }
    char sorted[11] = {0};
    for (int i = 0; number[i] != '\0'; i++){
        sorted[i] = number[i];
    }
    if (number[0] == '0'){
        for (int i = 0; i < len; i++){
            if (number[i] != '0'){
                swap(number[0], number[i]);
                break;
            }
        }
    }
    for (int i = 0; number[i] != '\0'; i++){
        cout << number[i];
    }
    cout << " ";
    sort(sorted, len);
}

int main()
{
    // використав одновимірний масив для роботи з даними
    char number[11] = {'\0'};
    cin >> number;
    int len = strlen(number);
    rev(number, len);
}