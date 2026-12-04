/* 
Задача: Редактор монохромного зображення 
Дохнюк Богдан 
Ші-14 
 */

#include<iostream>
#include<iomanip>
using namespace std;

const char palit[] = " .:-=+*#%@";
void showimage( int cols, int rows, int ** image){
    cout<<"Зображення : "<<rows<<" X "<<cols;
    for (int i =0 ; i<rows; i++){
        cout<<endl;
        for(int j=0 ; j<cols ; j++){
            cout<<image[i][j]<<" ";
            
        }
    }
    cout<<endl;
    cout<<"Малюнок: ";
    for (int i =0 ; i<rows; i++){
            cout<<endl;
            for(int j=0 ; j<cols ; j++){
                cout<<palit[image[i][j]]<<" ";
                
            }
        }
    cout<<endl;
}

void findExtremes(int **image, int rows, int cols, int &minRow, int &minCol, int &maxRow, int &maxCol){ 
    int min = **image;
    int max = **image;
    minRow = 0;
    minCol = 0;
    maxRow = 0;
    maxCol = 0;

    for (int i = 0; i < rows; i++) {
        int *row = *(image + i);
        for (int j = 0; j < cols; j++) {
            if (*(row + j) < min) {
                min = *(row + j);
                minRow = i;
                minCol = j;
            }
            if (*(row + j) > max) {
                max = *(row + j);
                maxRow = i;
                maxCol = j;
            }
        }
    }
    cout << "Найтемніший піксель: " << min << " (рядок " << minRow + 1 << ", стовпець " << minCol + 1 << ")" << endl;
    cout << "Найсвітліший піксель: " << max << " (рядок " << maxRow + 1 << ", стовпець " << maxCol + 1 << ")" << endl;

    double total = 0;
    for (int i = 0; i < rows; i++) {
        int *row = *(image + i);
        for (int j = 0; j < cols; j++) {
            total += *(row + j);
        }
    }
    cout << fixed << setprecision(2);
    cout << "Середня яскравість: " << total / (rows * cols) << endl;

    cout << fixed << setprecision(1);
    cout << "Середня по рядках: ";
    for (int i = 0; i < rows; i++) {
        int *row = *(image + i);
        double rowSum = 0;
        for (int j = 0; j < cols; j++) {
            rowSum += *(row + j);
        }
        cout << rowSum / cols << " ";
    }
    cout << endl;
}

void inversion(int**image , int rows , int cols){
    cout<<"Яскравість інвертовано.";
    for(int i=0; i<rows; i++){
        cout<<endl;
        for(int j =0 ; j<cols; j++){
            image [i][j]=9-image[i][j];  
                cout<<image[i][j]<<" ";
                }
    }
    cout<<endl;
}

void swapPixels(int *a, int *b){
    int type = *a;
    *a=*b;
    *b=type;
}
void vidzerkalenia(int** image , int rows , int cols){
    cout<<"Зображення віддзеркалено."<<endl;
    cout<<"Початкове:";
    for (int i =0 ; i<rows; i++){
        cout<<endl;
        for(int j=0 ; j<cols ; j++){
            cout<<image[i][j]<<" ";
        }
    }

    for(int i =0 ; i <rows  ; i++){
        int *row = image[i];
        for(int j =0 ; j<cols/2 ; j++){
            swapPixels(row+j,row+cols-1-j);
        }
    }
    cout<<endl;
    cout<<"Результат: ";
    for (int i =0 ; i<rows; i++){
        cout<<endl;
        for(int j=0 ; j<cols ; j++){
            cout<<image[i][j]<<" ";
            
        }
    }
    cout<<endl;
}

int ** RotateRight (int** image , int rows , int cols){
    cout<<"Зображення повернуто. Нові розміри:"<<cols<<" x "<<rows;
    int ** newimage = new int *[cols];
    for(int i =0 ; i<cols ; i++){
        newimage[i]= new int [rows];
    }

    for(int i=0 ; i<cols; i++){
        for(int j =0 ; j<rows; j++){
            newimage[i][j]=image[rows-1-j][i];
        }
    }
    for(int i=0 ; i<cols; i++){
        cout<<endl;
        for(int j =0 ; j<rows ; j++){
            cout<<newimage[i][j]<<" ";
        }
    }
    cout<<endl;
    for(int i=0 ; i<rows; i++){
    delete[] image[i];
    }
    delete[] image ;
    image=nullptr;
    return newimage;
}

int main () {

int rows, cols;
cout<<"Висота зображення: (від 1 до 20) : ";
if(!(cin>>rows)){cout<<"Некоректний ввід введіть число ";
return 1;
}
if(rows<1 || rows>20){
cout<<"Некоректний ввід , введіть коректне значення ";
return 1;
} 
cout<<"Ширина зображення: (від 1 до 20) : ";
if(!(cin>>cols)){cout<<"Некоректний ввід введіть число ";
return 1;
}
if(cols<1 || cols>20) {
cout<<"Некоректний ввід , введіть коректне значення ";
return 1;
}
cout<<"Яскравість пікселів (0..9): "; 

int ** image = new int *[rows];
for(int i =0 ; i<rows ; i++){
image[i]= new int [cols];
}



for (int i =0 ; i<rows; i++){
    for(int j=0 ; j<cols ; j++){
        if(!(cin>>image[i][j])){cout<<"Некоректний ввід введіть число ";
        return 1;
        }
        if(image[i][j]<0 || image [i][j]>9){
        cout<<"Некоректний ввід , введіть коректне значення (від 0 до 9)";
        return 1;
        }
        
    }
}



int minRow =0, minCol=0 , maxRow =0 , maxCol =0;

int choise = -1;
cout<<"\n";

do{
cout<<"   =======Mеню======="<<endl;
cout<<"1. Показати зображення  "<<endl ;
cout<<"2. Статистика яскравості"<<endl;
cout<<"3. Інвертувати яскравість "<<endl;
cout<<"4. Віддзеркалити по горизонталі"<<endl;
cout<<"5. Повернути на 90 градусів праворуч"<<endl;
cout<<"0. Вийти "<<endl;

if(!(cin>>choise)){cout<<"Некоректний ввід введіть число ";
    return 1;
}


switch(choise){
    case 1 : {
        showimage(cols, rows, image);
    break;}

    case 2 :{
        findExtremes(image , rows, cols, minRow, minCol, maxRow, maxCol);
        break;}

    case 3 :{
        inversion(image, rows, cols);
        break;}

    case 4 : {
        vidzerkalenia(image, rows, cols);
        break;}

    case 5 :
    {image=RotateRight(image, rows, cols);
    int p = rows;
    rows=cols;
    cols=p;
    break;}

    case 0 :
    break;

    default: 
    cout<<"Невідомі значення вводу ";

}
}

while(choise !=0);

  for(int i=0 ; i<rows; i++){
    delete[] image[i];
    }
    delete[] image ;
    image=nullptr;

return 0;

}
