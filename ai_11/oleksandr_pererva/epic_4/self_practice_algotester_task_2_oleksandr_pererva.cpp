/*
Дивна підматриця
Перерва Олександр
ШІ-11
*/
#include <iostream>

using namespace std;

int main(){
    int rows, cols;
    cin>>rows>>cols;
    int** a = new int*[rows];
    for(int i = 0; i < rows; i++){
        a[i] = new int[cols];
    }
    long long sum = 0;
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            int b;
            cin >> b;
            sum+=b;
            a[i][j] = b % 2;
        }
    }
    if(sum % 2 == 1){
        cout<< rows * cols <<endl;
    }
    else{
        long long res = 0;
        int* sumCols = new int[cols];
        for(int i = 0; i < 2; i++){
            if((long long)(rows - i) * cols <= res) break;
            for(int j = 0; j < cols; j++){
                sumCols[j] = 0;
            }
            for(int j = 0; j < rows; j++){
                int row;
                if(i == 0){
                    row = j;
                }
                else{
                    row = rows - 1 - j;
                }
                for(int k = 0; k < cols; k++){
                    sumCols[k] = (sumCols[k] + a[row][k]) % 2;
                    
                }
                int even = 0;
                int odd = -1;
                int c = 0;
                int max = 0;
                for(int k = 0; k < cols; k++){
                    c = (c + sumCols[k]) % 2;
                    if(c == 1){
                        int length = (k + 1) - even;
                        if(length > max) {
                            max = length;
                        }
                        if(odd == -1){
                            odd = k + 1;
                        }
                    } else{
                        if(odd != -1){
                            int length = (k + 1) - odd;
                            if(length > max) {
                                max = length;
                            }
                        }
                        if(even == -1){
                            even = k + 1;
                        }
                    }
                }
                long long S = (long long)(j + 1) * max;
                if(S > res){
                    res = S;
                }
            }
        }
        cout<<res<<endl;
        delete[] sumCols;
    }
   
    for(int i = 0; i < rows; i++){
        delete[] a[i];
    }
    delete[] a;
    a = nullptr;
}