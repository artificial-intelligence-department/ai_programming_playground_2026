// Завдання 4, варіант 18
#include <iostream>
#include <iomanip>
using namespace std;


const int ROWS = 10;
const int COLS = 2;


int main()
{
    cout << fixed << setprecision(2);


    double table[ROWS][COLS]; 


    while (true)
    {
        float price; // [2] float - ціна за 1 кг
        cout << endl << "Ціна 1 кг яблук (0 - вихід) > ";
        cin >> price;


        if (price == 0)
            break; 


        if (price < 0)
        {
            cout << "Ціна не може бути від'ємною!" << endl;
            continue;
        }


        int i = 0;        
        int weight = 100; // вага в грамах
        while (i < ROWS)
        {
            table[i][0] = weight;
            table[i][1] = price * weight / 1000; 
            i++;
            weight = weight + 100;
        }


        cout << "Вага (г)\tВартість (грн)" << endl;
        for (int j = 0; j < ROWS; j++)
        {
            cout << (int)table[j][0] << "\t\t" << table[j][1] << endl;
        }
    }


    cout << "Кінець програми." << endl;
    return 0;
}
