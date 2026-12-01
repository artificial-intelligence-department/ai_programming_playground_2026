// Andrii Stekhnovych AI-11 Task 2 variant 3
#include <iostream>
#include <cmath>
using namespace std;
int main() {
    // Ініціалізація цілочисельної константи 
    const int LEFT = 1;
    const int RIGHT = 2;
    const float STEP = 0.1;
    const float a = 5;
    const float b = 3;
    // Ініціалізація дійсної змінної
    float x = LEFT;
    // Використання циклу do-while для виведення ряду значення аргументу - значення функції
    do {
        printf("x = %2.1f    ", x);
        // Використання умовних операторів та розгалуження для двох гілок функції
        if(abs(x)<a/b) {
            double y = sin(fabs(a*x+b));
            printf("y = %.6f\n", y);

        } else {
            double y = cos(fabs(a*x-b));
            printf("y = %.6f\n", y);

        }
        x+=STEP;
    } while (x<RIGHT+0.1);
   
}