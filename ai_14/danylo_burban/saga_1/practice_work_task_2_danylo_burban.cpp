#include <iostream>
#include <cmath>
using namespace std;

int main()
{
    double z;

    int x = 1;
    int y = -4;

    // [Критерій 4] Цілочисельні константи: кроки зміни x та y (h_x = 2, h_y = 1), const, бо за умовою задачі вони не змінюються
    const int x_step = 2;
    const int y_step = 1;

    // [Критерій 6] Одновимірні масиви: зберігають усі значення x (1,3,5,7,9) та y (-4...3), для яких треба обчислити z
    int x_arr[5];
    int y_arr[8];

    // [Критерій 10] Цикл for: заповнює масив x значеннями з кроком x_step
    for (int i = 0; i < sizeof(x_arr)/sizeof(0); i ++)
    {
        x_arr[i] = x + i*x_step;
    }
    
    for (int i = 0; i < sizeof(y_arr)/sizeof(0); i ++ )
    {
        y_arr[i] = y + i*y_step;
    }

    
    for (int i = 0; i < sizeof(x_arr)/sizeof(0); i++)
    {
        for (int j = 0; j < sizeof(y_arr)/sizeof(0); j ++)
        {
            // [Критерій 5] Умовний оператор if-else: вибір гілки функції залежно від співвідношення x і y
            if(x_arr[i]>y_arr[j]){
                z=(x_arr[i]*x_arr[i])/(pow((x_arr[i]-5),3));                
            }else{
                z=pow((x_arr[i]-2),3)/(y_arr[j]*pow((x_arr[i]-5),4));
            }
            cout<<z<<endl;
        }
    }
}