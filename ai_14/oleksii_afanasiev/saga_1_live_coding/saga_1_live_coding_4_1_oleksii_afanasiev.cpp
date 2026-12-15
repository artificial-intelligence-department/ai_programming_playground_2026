#include <iostream>
#include <cstring>
using namespace std;

bool inputInt(int &value, int min, int max){
    if(cin >> value)
    {
        char c;
        bool valid = true;

        //Тут через цикл очищуємо буфер
        //Якщо в процесі зустріли символ інакший від пробілу, то valid = false
        //Якщо зустрічали лише пробіли і значення зчитане в межах min max, то return true
    }
    else
    {
        cin.clear();
        cin.ignore(10000, '\n');    
    }

    return false;
}

bool isPalindrome(char* a)
{
    int len = strlen(a);

    if(len == 1) return true;

    for(int i = 0; i < len/2; i++)
    {
        if(a[i] != a[len - 1 -i]) return false;

        return true;
    }
}

void reverse(char *a)
{
    int len = strlen(a);

    if(len == 1) return;

    for(int i = 0; i < len/2; i++)
    {
        char t = a[i];
        a[i] = a[len - i - 1];
        a[len - i - 1] = t;
    }
}


int main()
{
    int n, b;
    cin >> n >> b; //Тут треба використати функцію inputInt для валідації введення

    char digits[] = "0123456789ABCDEF";
    char n_b[1000] = "";

    if(n == 0)
    {
        n_b[0] = '0';
        n_b[1] = '\0';
    }
    else
    {
        while(n > 0)
        {
            int digit = n % b;
            char c_arr[2];
            c_arr[0] = digits[digit];

            strcpy(n_b, strcat(n_b, c_arr));

            n = n / b;
        }
    }

    reverse(n_b);

    printf("%s\n", n_b);
    printf("%d\n", strlen(n_b));
    printf("%s\n", isPalindrome(n_b) ? "YES" : "NO");
}