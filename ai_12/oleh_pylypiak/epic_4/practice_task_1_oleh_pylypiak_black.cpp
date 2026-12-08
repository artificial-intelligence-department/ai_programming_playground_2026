/*  Practise task 
    Автор:Пилип'як Олег Васильович
    Група: ШІ-12, 3-тя група*/
#include <iostream>
#include <iomanip>
using namespace std;
const char yaskravist[]= " .:-=+*#%@";

void showImg(int **img, int rows, int cols){
    cout << "Зображення " << rows << " x " << cols << ": " << endl;
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
                cout << img[i][j] << " ";
        } 
        cout << endl; 
    }
    cout << endl << "Малюнок: " << endl;
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
                cout << yaskravist[img [i][j]] << " ";
        } 
        cout << endl; 
    }
}

void findExtremes(int **img, int rows, int cols, int &minRow, int &minCol, int &maxRow, int &maxCol){
    int MAX=*(*img);
    int MIN=*(*img);
    minRow=0;
    minCol=0;
    maxRow=0;
    maxCol=0;
    for(int i=0; i<rows; i++){
        int *row = img[i];
        for(int j=0; j<cols; j++){
            if(MAX<*(row + j)){ 
                MAX=*(row + j);
                maxRow=i;
                maxCol=j;
            }
            if(MIN>*(row + j)){ 
                MIN=*(row + j);
                minRow=i;
                minCol=j;
            }
        }
    }
}

void statYaskr(int **img, int rows, int cols){
    int minRow=0;
    int minCol=0;
    int maxRow=0;
    int maxCol=0;
    findExtremes(img, rows, cols, minRow, minCol, maxRow, maxCol);
    cout << "Найтемніший піксель: " << *(img[minRow] + minCol) << " (рядок " << minRow+1 << ", стовпець " << minCol+1 << " )" << endl;
    cout << "Найсвітліший піксель: " << *(img[maxRow] + maxCol) << " (рядок " << maxRow+1 << ", стовпець " << maxCol+1 << " )" << endl;
    double sum=0.0;
    double *avgRyadka=new double[rows];
    for(int i=0; i<rows; i++){
        int *row = img[i];
        double total=0.0;
        for(int j=0; j<cols; j++){
            sum+= *(row + j);
            total+= *(row + j);
        }
        avgRyadka[i]=total/cols;
    }
    cout << "Середня яскравість: " << fixed << setprecision(2) << sum/(rows*cols) << defaultfloat << setprecision(6) << endl;
    cout << "Середня по рядках: ";
    int j=0;
    while(j<rows){
    cout << avgRyadka[j] << " ";
    j++;
    }
    cout << endl;
    delete[] avgRyadka;
    avgRyadka = nullptr;
}

void invertYaskr(int **img, int rows, int cols){
    cout << "Яскравість інвертовано. "<< endl;
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            img[i][j]=9-img[i][j];
            cout << img[i][j] << " ";
        } 
        cout << endl;
    }
}
void swapPixels(int *a, int *b){
    int temp=*a;
    *a=*b;
    *b=temp;
    
}
void vidz(int **img, int rows, int cols){
    cout << "Зображення віддзеркалено. " <<endl;
    cout << "Початкове: " <<endl;
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            cout << img[i][j] << " ";
        } 
        cout << endl; 
    }
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols/2; j++){
                swapPixels(&img[i][j] , &img[i][cols-j-1]);                
        }
    }
    cout << "Результат: " <<endl;
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){          
                cout << img[i][j] << " ";
        }
        cout << endl;
    }
    
}
int** rotateRight(int** img, int &rows, int &cols){
 cout << "Зображення повернуто. Нові розміри: " << cols << " x " << rows <<endl;
    int **newImg=new int *[cols];
    for(int i=0; i<cols; i++){
        newImg[i]=new int [rows];
    }
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            newImg[j][rows-i-1]=img[i][j];          
        }
    }
    for (int i = 0; i < rows; i++) {
        delete[] img[i];
        img[i] = nullptr;
    }
    delete[] img;
    img = nullptr;
    for(int i=0; i<cols; i++){
        for(int j=0; j<rows; j++){          
                cout << newImg[i][j] << " ";
        }
        cout << endl;
    }
    int temp=rows;
    rows=cols;
    cols=temp;
    return newImg;
}
int main (){
    int rows,cols;
    cout << "Кількість рядків: "<< endl;
    if (!(cin>> rows) || rows <1 || rows >20) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Помилка! Введіть число від 1 до 20 для рядків" << endl;
        return 1;
    }
    cout << "Кількість стовпців: " << endl;
    if (!(cin>> cols) || cols <1 || cols >20) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Помилка! Введіть число від 1 до 20 для стовпців" << endl;
        return 1;
    }
    int **img=new int *[rows];
    cout << "Введіть яскравість пікселів: "<< endl;
    for(int i=0; i<rows; i++){
        img[i]=new int [cols];
    }
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            if(!(cin>> img[i][j]) || img[i][j] <0 || img[i][j] >9) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Помилка! Введіть число від 0 до 9 для яскравості" << endl;
                for (int k = 0; k < rows; k++) {
                    delete[] img[k];
                    img[k] = nullptr;
                }
                delete[] img;
                img = nullptr;
                return 1;
                }
            }
        } 

    int minRow, minCol, maxRow, maxCol;
    int punkt;

menu:
    do{
        cout << "1" << "\tПоказати зображення"<< endl;
        cout << "2" << "\tСтатистика яскравості"<< endl;
        cout << "3" << "\tІнвертувати яскравість"<< endl;
        cout << "4" << "\tВіддзеркалити по горизонталі"<< endl;
        cout << "5" << "\tПовернути на 90 градусів праворуч"<< endl;
        cout << "0" << "\tВийти"<< endl;
        if (!(cin >> punkt)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: введіть число від 0 до 5." << endl;
        goto menu;
        }
        switch(punkt){
            case 1:
                showImg(img, rows, cols);
                break;
            case 2:
                statYaskr(img, rows, cols);
                break;
            case 3:
                invertYaskr(img, rows, cols);
                break;

            case 4:
                vidz(img, rows, cols);
                break;
            case 5:
                img = rotateRight(img, rows, cols);
                break;
            case 0:
                break;
            default: 
                goto menu;
        }
    }while(punkt!=0);
    for (int i = 0; i < rows; i++) {
        delete[] img[i];
        img[i] = nullptr;
    }
    delete[] img;
    img = nullptr;

    return 0;
}