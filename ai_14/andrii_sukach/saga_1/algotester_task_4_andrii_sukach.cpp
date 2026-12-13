/*Задача Числа для малят (Algotester)(Контест)
Виконав: Сукач Андрій
Група: СШІ-14*/
#include <iostream>

using namespace std;

// 17. в коді використано вказівники (*) для обміну значень двох елементів 
void swapChars(char* a, char* b);

int main(){
    char n[15];
   
    int s = 0;
    cin >> n;
        while(n[s] != 0){
        s++;
        }

         for (int i = 0; i < s-1; i++){
            for(int j = 0; j < s - i - 1; j++){
            if (n[j] > n[j+1]){
            swapChars(&n[j], &n[j+1]);// 17. в коді використано & для обміну значень двох елементів
               }
            }
        }

           if (n[0] == '0'){
             for (int i = 0; i < s; i++){
                if (n[i] != '0'){
            swapChars(&n[0], &n[i]);
            break;
                }
        }
        }

        for (int i = 0; i < s; i++){
            cout << n[i];
        }

        cout << " ";



        for (int i = 0; i < s - 1; i++){
            for(int j = 0; j < s - i - 1; j++){
            if (n[j] < n[j+1]){
            swapChars(&n[j], &n[j+1]);
            }
            }
        }

     

    for (int i = 0; i < s; i++){
            cout << n[i];
        }


    
}


void swapChars(char* a, char* b) {
    char temp = *a;
    *a = *b;
    *b = temp;
}