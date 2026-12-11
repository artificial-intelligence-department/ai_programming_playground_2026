#include <iostream>
using namespace std;

int main(){
    //Критерій 4: використана дві цілочисельні константи для зручного задавання розміру масива
    const int Rows = 10;
    const int Cols = 2;
    //Критерій 7: використаний двовимірний масив для побудови таблиці
    int table[Rows][Cols];
    cout<<"| Число\t| Квадрат числа\t|"<<endl;
    cout<<"|-------|---------------|"<<endl;
    for(int i=0; i<Rows; i++){
        table[i][0]=i+1;
        table[i][1]=(i+1)*(i+1);
        cout<<"|"<<table[i][0]<<"\t|"<<table[i][1]<<"\t\t|"<<endl;
    }   
    cout<<"|-------|---------------|"<<endl;
    return 0;
}