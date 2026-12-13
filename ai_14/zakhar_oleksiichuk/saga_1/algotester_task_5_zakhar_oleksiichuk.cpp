#include <iostream>

using namespace std;

// Критейрій 16: в коді використано свою структуру даних 
struct Office {
    int id;
    int length;
};

void sortOffices(Office* ofc, int start, int end) {
    int i = start;
    int j = end;
    int pivotNum = ofc[(start+end)/2].length;
    // Критерій 9: в коді використаний while цикл 
    while(i <= j) {
        while(ofc[i].length < pivotNum) {
            i++;
        }
        while (ofc[j].length > pivotNum) {
            j--;
        }
        if  (i <= j) {
            Office temp = ofc[i];
            ofc[i] = ofc[j];
            ofc[j] = temp;
            i++;
            j--;
        }
    }
    
    if (start < j) {
        // Критерій 12: в коді використано рекурсивну функцію 
        sortOffices(ofc, start, j);
    }
    if (i < end) {
        sortOffices(ofc, i, end);
    }
}

int main() {
    int n;
    cin >> n;
    // Критерій 17:  в коді використано вказівники 
    // Критерій 6: в коді використаний одновимірний масив 
    Office* offices = new Office[n];
    
    for (int i = 0; i < n ; i++){
        offices[i].id = i+1;
        int len;
        cin >> len;
        offices[i].length = len;
    }
    
    sortOffices(offices, 0, n-1);
    
    for (int i = 0; i < n; ++i) {
        cout << offices[i].id << " ";
    }
    
    delete[] offices;
    return 0;
}