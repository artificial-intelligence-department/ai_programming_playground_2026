#include <cstdio>
#include <cctype>

int main(){

    int n;

    if (scanf("%d", &n) == 0 || n < 0 || n > 100){
        printf("Недопустима кількість");
        return 0;
    }

    char* imena = new char[20];
    char* famil = new char[20];

    for (int i = 0; i < 20; i++){
        scanf(" %c", &imena[i]);
        if (imena[i] == '\0' || imena[i] == '\n'){
            break;
        }
        if (imena[i] > 'z' || imena[i] < 'a'){
            if (imena[i] > 'Z' || imena[i] < 'a'){
                printf("Недопустимі значення");
                return 0;
            }
        }
    }

    for (int i = 0; i < 20; i++){
        scanf(" %c", &famil[i]);
        if (famil[i] == '\0' || famil[i] == '\n'){
            break;
        }
        if (famil[i] > 'z' || famil[i] < 'a'){
            if (famil[i] > 'Z' || famil[i] < 'a'){
                printf("Недопустимі значення");
                return 0;
            }
        }
    }


    delete[] imena;
    delete[] famil;
}