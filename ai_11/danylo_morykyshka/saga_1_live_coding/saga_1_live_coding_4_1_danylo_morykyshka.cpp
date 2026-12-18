#include <iostream>
#include <cstring>
#include <cstdio>
using namespace std;
int main()
{
    int n, b;
    cin >> n >> b;
    char tobit[32];
    int countOfBits = 0;
    while(n > 0){
        if(n % 2 == 0){
            n/= 2;
            tobit[countOfBits] = '0';
            countOfBits++;
        }
        else if(n % 2 == 1){
            n/= 2;
            tobit[countOfBits] = '1';
            countOfBits++;
        }
    }
    int i = 0;
    int j = strlen(tobit);
    bool isPalindrome = true;
    while (i < j)
    {
        if(tobit[i] != tobit[j]){
            isPalindrome = false;
        }
        char tmp = tobit[i];
        tobit[i] = tobit[j];
        tobit[j] = tmp;
        i++;
        j--;
    }
    for (int i = 0; i < strlen(tobit); i++)
    {
        cout << tobit[i];
    }
    if(isPalindrome){
        cout << "YES" << endl;
    }
    else{
        cout << "NO" << endl;
    }
}