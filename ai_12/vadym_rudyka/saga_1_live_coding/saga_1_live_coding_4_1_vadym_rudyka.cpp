#include <cstdio>

using namespace std;

int main(){
    int n, b;
    int arr[32];

    scanf("%d %d", &n, &b);

    int count = 0;

    if (n == 0){
        printf("0\n1");
        return 0;
    }

    for (int i = 31; i>=0; i--){
        if (n==0) break;
        if (n%b == 15){
            arr[i] == 'F';
        }
        if (n%b == 14){
            arr[i] == 'E';
        }
        if (n%b == 13){
            arr[i] == 'D';
        }
        if (n%b == 12){
            arr[i] == 'C';
        }
        if (n%b == 11){
            arr[i] == 'B';
        }
        if (n%b == 10){
            arr[i] == 'A';
        }
        else {
            arr[i] = n%b;}
        n=n/b;
        count++;
    }

    for (int i = 32-count; i<32; i++){
        if (arr[i] == 15){
            printf("F");
        }
        if (arr[i] == 14){
            printf("E");
        }
        if (arr[i] == 13){
            printf("D");
        }
        if (arr[i] == 12){
            printf("B");
        }
        if (arr[i] == 11){
            printf("C");
        }
        if (arr[i] == 10){
            printf("A");
        }
        else {
        printf("%d", arr[i]);}
    }
    printf("\n%d", count);
    // далі для перевірки У третьому рядку виведіть YES, якщо код читається однаково в обидва боки, і NO в іншому випадку.
    // тут просто перевірка паліндромів у мене як раз масив то чередую елементи 32-count+i і 31-i просто перевіряю ну спочатку 
    // ще також парність щоб центральний елемент перевірить чи треба його враховувати в відповідно цього виводжу YES/NO

    return 0;
}