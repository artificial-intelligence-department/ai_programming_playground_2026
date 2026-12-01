//  Andrii Stekhnovych AI-11 Task 4 Algotester
// Дракон і кросворд
#include <iostream>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    // Викоритстання одновимірних маисвів string замість двовимірних char
    string* matrix = new string[n];
    string* newmatrix = new string[n];
    for (int i =0; i<n; i++) {
        cin >> matrix[i];
        newmatrix[i]=matrix[i];
    }
    // Використання циклу for для відсіювання повторів по рядках
    for (int i=0; i<n; i++) {
        int alphabet[27] = {0};
        for (int j=0; j<m; j++) {
            alphabet[int(matrix[i][j])-(int)'a']++;

        }
        for (int j=0; j<m; j++) {
            if(alphabet[int(matrix[i][j])-(int)'a']>1) {
                newmatrix[i][j]='.';
            }
        }

    }
    // Використання циклу for для відсіювання повторів по стовпцях
    for (int i=0; i<m; i++) {
        int alphabet[27] = {0};
        for (int j=0; j<n; j++) {
            alphabet[int(matrix[j][i])-(int)'a']++;

        }
        for (int j=0; j<n; j++) {
            if(alphabet[int(matrix[j][i])-(int)'a']>1) {
                newmatrix[j][i]='.';
            }
        }

    }
    
    
    // Вивід матриці завдяки вкладеним циклам
    for (int i=0; i<n; i++) {
        for (int j =0; j<m; j++) {
            if(newmatrix[i][j]!='.')
            cout << newmatrix[i][j];
        }
    }
    delete[] newmatrix;
    delete[] matrix;
    return 0;

}