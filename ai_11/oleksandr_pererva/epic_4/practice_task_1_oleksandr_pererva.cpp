/*
Редактор монохромного зображення
Перерва Олександр
ШІ-11
*/
#include <iostream>
#include <iomanip>

using namespace std;

void swapPixels(int *a, int *b){
    int c=*a;
    *a=*b;
    *b=c;
}

void findExtremes (int** image, int rows, int cols, int &minRow, int &minCol, int &maxRow, int &maxCol){
    int minPix = image[0][0], maxPix = image[0][0];
    for(int i = 0; i < rows; i++){
        int *row = image[i];
        for(int j = 0; j < cols; j++){
            if(*(row + j)<minPix){
                minRow=i+1;
                minCol=j+1;
                minPix=*(row + j);
            }
            if(*(row + j)>maxPix){
                maxPix=*(row + j);
                maxRow=i+1;
                maxCol=j+1;
            }
        }
    }
}

void showImage(int** image,int rows,int cols){
    cout<<"Зображення "<<rows<<" x "<<cols<<":"<<endl;
    for(int i =0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            cout<<image[i][j]<<" ";
        }
        cout<<endl;
    }
    cout<<"\nМалюнок:"<<endl;
    for(int i =0;i < rows; i++){
        for(int j = 0;j < cols; j++){
            switch(image[i][j]){
                case 0:
                    cout<<" ";
                    break;
                case 1:
                    cout<<".";
                    break;
                case 2:
                    cout<<":";
                    break;
                case 3:
                    cout<<"-";
                    break;
                case 4:
                    cout<<"=";
                    break;
                case 5:
                    cout<<"+";
                    break;
                case 6:
                    cout<<"*";
                    break;
                case 7:
                    cout<<"#";
                    break;
                case 8:
                    cout<<"%";
                    break;
                 case 9:
                    cout<<"@";
                    break;
                default:
                    cout<<"Помилка"<<endl;
                    return;
            }
        }
        cout<<endl;
    }
}
void brightnessStats(int** image,int rows,int cols){
    int minRow = 1 , minCol = 1, maxRow = 1, maxCol = 1;
    int sum=0;
    int* sumRows = new int[rows]();
    findExtremes(image, rows, cols, minRow, minCol, maxRow, maxCol);
    for(int i =0; i < rows; i++){
        int *row = image[i];
        for(int j = 0;j < cols; j++){
            sumRows[i]+=*(row + j);
            sum+=*(row + j);
        }
    }
    

    cout<<"Найтемніший піксель: "<<image[minRow-1][minCol-1]<<" (рядок "<<minRow<<", стовпець "<<minCol<<")"<<endl;
    cout<<"Найсвітліший піксель: "<<image[maxRow-1][maxCol-1]<<" (рядок "<<maxRow<<", стовпець "<<maxCol<<")"<<endl;
    cout<<"Середня яскравість: "<<(double)sum/rows/cols<<endl;
    cout<<"Середня по рядках: ";
    for(int i = 0; i < rows; i++){
        cout<<(double)sumRows[i]/cols<<" ";
    }
    cout<<endl;
    delete[] sumRows;
}
    
void invertImage(int** image, int rows, int cols){
    for(int i=0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            image[i][j]=9-image[i][j];
        }
    }
    cout<<"Яскравість інвертовано."<<endl;
    for(int i =0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            cout<<image[i][j]<<" ";
        }
        cout<<endl;
    }
}


void mirrorHorizontally(int** image, int rows,int cols){
    cout<<"Початкове:"<<endl;
    for(int i =0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            cout<<image[i][j]<<" ";
        }
    cout<<endl;
    }
    for(int i=0; i < cols/2; i++){
        for(int j = 0; j < rows; j++){
            swapPixels(&image[j][i], &image[j][cols-i-1]);
        }
    }               
    cout<<"Результат:"<<endl;
    for(int i =0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            cout<<image[i][j]<<" ";
        }
    cout<<endl;
    }
}

int** rotateRight(int** image, int rows, int cols){
    int **rotated=new int*[cols];
    for(int i = 0; i < cols; i++){
        rotated[i] = new int[rows];
    }
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            rotated[j][rows-i-1]=image[i][j];
        }
    }
    for(int i = 0; i < rows; i++){
        delete[] image[i];
    }
    delete[] image;
    image = rotated;
    return image;
}


void programExit(int** &image, int rows, int cols){
    for(int i = 0; i < rows; i++){
        delete[] image[i];
    }
    delete[] image;
    image = nullptr;
    cout<<"Вихід з програми успішний"<<endl;
}
int main(){
    int rows,cols;
    cout<<"Висота зображеня: ";
    if(!(cin>>rows) || rows<1 || rows>20){
        cout<<"Висота зображення має бути цілим числом від 1 до 20"<<endl;
        return 1;
    }
    cout<<"Ширина зображеня: ";
    if(!(cin>>cols) || cols<1 || cols>20){
        cout<<"Ширина зображення має бути цілим числом від 1 до 20"<<endl;
        return 1;
    }
    // створення динамічного двовимірного масиву
    int **image=new int*[rows];
    for(int i = 0; i < rows; i++){
        image[i] = new int[cols];
    }
    cout<<"Яскравість пікселів (0...9):"<<endl;
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            if(!(cin>>image[i][j]) || image[i][j]<0 || image[i][j]>9){
                cout<<"\nЯскравість зображення має бути цілим числом від 0 до 9"<<endl;
                for(int k = 0; k < rows; k++){
                    delete[] image[k];
                }
                delete[] image;
                image = nullptr;
                return 1;
            }
        }
    }
    bool exit=false; // змінна виходу з програми
    int menuInput;
    int copy; // змінна для обміну rows і cols
    do{
        menu:
            cout<<"==================================================="<<endl;
            cout<<"Введіть число: \n1 - Показати зображення\n2 - Статистика яскравості\n3 - Інвертувати яскравість"
            <<"\n4 - Віддзеркалити по горизонталі\n5 - Повернути на 90 градусів праворуч\n0 - Вихід з програми\nВаш вибір: "; 
            // валідація вводу
            if(!(cin>>menuInput) || menuInput<0 || menuInput>5){
                cin.clear();
                cin.ignore(10000, '\n');
                cout<<"Помилка: введіть ціле число від 0 до 5"<<endl;
                goto menu; 
            }
            cout<<endl;
            switch(menuInput){
                case 1:
                    showImage(image, rows, cols);
                    break;
                case 2:
                    brightnessStats(image, rows, cols);
                    break;
                case 3:
                    invertImage(image, rows, cols);
                    break;
                case 4:
                    mirrorHorizontally(image, rows, cols);
                    break;
                case 5:
                    image = rotateRight(image, rows, cols);
                    copy=rows;
                    rows=cols;
                    cols=copy;
                    cout<<"Зображення повернуто. Нові розміри: "<<rows<<" x "<<cols<<endl;
                    for(int i =0; i < rows; i++){
                        for(int j = 0; j < cols; j++){
                            cout<<image[i][j]<<" ";
                        }
                        cout<<endl;
                    }
                    break;
                case 0:
                    programExit(image, rows, cols);
                    exit=true;
                    break;
                default:
                    cout<<"Помилка вводу";
                    return 1;
                    break;
            }
    } while(!exit); 
}