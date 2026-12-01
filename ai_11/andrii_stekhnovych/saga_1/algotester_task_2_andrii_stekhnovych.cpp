//  Andrii Stekhnovych AI-11 Task 2 Algotester
// Симетрична різниця
#include <iostream>
using namespace std;

// Створення функції для очищення матриці
void deleteMatrix(int** matrix, int n) {
    for (int i =0; i<n; i++) {
        delete[] matrix[i];
    }
    delete[] matrix; 
    matrix=nullptr;
}

int main() {
    int n;
    cin >> n;
    // Використання двовимірного динамічного масиву
    int** matrix = new int*[n];
    // Використання циклу for для заповнення матриці та обходу
    for (int i =0; i<n; i++) {
        matrix[i]=new int[n];
    }
    for(int i=0; i<n; i++) {
        string row;
        cin >> row;
        for (int k =0; k<n; k++) {
            matrix[i][k]=int(row[k]);
        }
    }
    bool symm=true;
    for (int i=0; i<n; i++) {
        for (int j=0; j<i; j++) {
            if(matrix[i][j]!=matrix[j][i]) {
                deleteMatrix(matrix, n);
                cout << "No"<< endl;
                return 0;
            }
        }
    }
    deleteMatrix(matrix, n);
    cout << "Yes" << endl;
    return 0;
}
