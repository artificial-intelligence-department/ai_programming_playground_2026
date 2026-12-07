#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;
int main(){
    srand(time(nullptr));
     
    //Вимога 10: використаний цикл for для генерації 3 послідовностей по 10 випадкових чисел
    for(int i = 1; i <= 3; i++){

        //Вимога 1: використана цілочисельна змінна для накопичення суми цілих чисел послідовності
        int sum = 0;
    
        cout << "Послідовність " << i << ": ";

        for(int j = 0; j < 10; j++){
            int number = 1 + rand() % 10;
            cout << number << " ";
            sum += number;
        }
        double average = sum / 10.0;
        cout << "\nСереднє арифметичне: " << average << endl;
    }
    return 0;
}
