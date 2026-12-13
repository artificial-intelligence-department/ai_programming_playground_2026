#include <cstdlib>
#include <iostream>
#include<iomanip>
#include<ctime>

using namespace std;

int main() {
    // Критерій 4: в коді використана як мінімум одна цілочисельна константа
    const int rows = 3;
    const int cols = 10;

    // Критерій 7: в коді використаний двовимірний масив 
    int matrix[rows][cols];

    srand(time(0));

    cout << fixed << setprecision(2);

    for (int i = 0; i < rows; i++) {
        int sum = 0;
        cout << i+1 << ": ";
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = rand() %10 + 1;
            sum += matrix[i][j];
            cout << matrix[i][j] << " ";
        }

        double avg = (double)sum / cols;
        cout << "; Середнє: " << avg << endl;
    }
    return 0;
}