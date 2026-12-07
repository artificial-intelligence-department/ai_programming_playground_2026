#include <iostream>
using namespace std;

int main(){
    //[Критерій 7] в коді використаний двовимірний масив для зберігання таблиці
    int matrix[2][10];
    for (int i = 1; i < 11; i++)
    {
        matrix[0][i-1]=i;
    }
    for (int i = 1; i < 11; i++)
    {
        matrix[1][i-1]=i*i;
    }
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            cout<<matrix[j][i]<<" ";
        }
        cout<<endl;
    }
    
}
