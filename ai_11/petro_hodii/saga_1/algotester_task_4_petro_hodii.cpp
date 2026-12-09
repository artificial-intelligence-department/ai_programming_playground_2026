#include <iostream>

using namespace std;

int main(){
    int n,m;
    cin >> n >> m;

    int *mas = new int[m]{0};

    int i = 0;
    do{
        for(int j = 0; j < m; j++){
            int tmp;
            cin >> tmp;
            if(mas[j] < tmp){
                mas[j] = tmp;
            }
        }
        i++;
    }
    while(i < n);

    int sum = 0;
    i = 0;
    do{//Використовую цикл do while для підрахунку префіксної суми
        sum += mas[i];
        i++;
    }
    while(i < m);

    cout << sum << endl;

    delete[] mas;
    return 0;
}