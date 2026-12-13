//Дуже проста задача

#include <iostream>

using namespace std;

struct team{
    int count = 0;
    int suspicies = 0;
};

int main (){
    int n = 0, m = 0;
    cin >> n >> m;
    // n рядки 
    // m стовпці


    int **a = new int*[n]; 
    for(int i = 0; i < n; i++) a[i] = new int[m];

    char input;
    team countries[7];
    


    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            cin >> input;
            a[i][j] = input - '0';
            countries[a[i][j] - 1].count++;
        }
    }
    int id[8] = {-1, 0, 1, 1, -1, 0, -1, 1};
    int jd[8] = {-1, 1, 0, 1, 0, -1, 1, -1};

    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            bool isSusp = false;


            for(int d = 0; d < 8; d++){
                int ni = i + id[d];
                int nj = j + jd[d];
                if(ni >= 0 && ni < n && nj >= 0 & nj < m && a[i][j] == a[ni][nj]){
                   isSusp = true;
                   break; 
                }
            }
            if(isSusp){
                    countries[a[i][j] - 1].suspicies++;
            }

        }
    }


    for(int i = 1; i <= 7; i++){
        cout << i << " - " << countries[i-1].count << " " << countries[i-1].suspicies << endl;
    }





    for(int i = 0; i < n; i++) {
        delete [] a[i];
    }
    delete [] a;
    a = nullptr;


    return 0;
}

