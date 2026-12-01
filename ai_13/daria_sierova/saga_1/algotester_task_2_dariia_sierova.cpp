#include <iostream>
using namespace std;
//Вимога 13: використано параметри та аргументи функції
void countnums(int a[], int n, int& count){
    //Вимога 17: використано вказівники
    bool* used = new bool[1000001]();

    for(int i = 0; i < n; i++){
        if(a[i] > 0 && used[a[i]] == false){
            used[a[i]] = true;
            count++;
        }
    }
    delete[] used;
}

int main(){
    int n;
    cin >> n;

    //Вимога 6: використаний одновимірний масив
    int* a = new int[n];

    for(int i = 0; i < n; i++){
        cin >> a[i];
    }

    int count = 0;
    countnums(a, n, count);
    cout << count << endl;

    delete[] a;
    return 0;
}