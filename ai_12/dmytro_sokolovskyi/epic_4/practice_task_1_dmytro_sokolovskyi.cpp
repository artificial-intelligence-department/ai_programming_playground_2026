/*
    Редактор монохромного зображення
    Соколовський Дмитро
    ШІ-12
*/
#include <iostream>
#include <iomanip>
using namespace std;
              
const char ARR[] = " .:-=+*#%@";   

void printTable(int **img, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (j > 0)
            {
                cout << " ";
            }
            cout << img[i][j];
        }
        cout << endl;
    }
}

// виводить малюнок
void printPicture(int **img, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cout << ARR[img[i][j]];
        }
        cout << endl;
    }
}

//найтемніший і найсвітліший піксель
void findExtremes(int **img, int rows, int cols, int &minRow, int &minCol, int &maxRow, int &maxCol)
{
    int *first = img[0];
    int minValue = *first;
    int maxValue = *first;
    minRow = 0;
    minCol = 0;
    maxRow = 0;
    maxCol = 0;

    for (int i = 0; i < rows; i++)
    {
        int *row = img[i];
        for (int j = 0; j < cols; j++)
        {
            int value = *(row + j);
            if (value < minValue)    
            {
                minValue = value;
                minRow = i;
                minCol = j;
            }
            if (value > maxValue)     
            {
                maxValue = value;
                maxRow = i;
                maxCol = j;
            }
        }
    }
}

void swapPixels(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// виділяє пам'ять під зображення rows x cols
int **createImage(int rows, int cols)
{
    int **img = new int*[rows];
    for (int i = 0; i < rows; i++)
    {
        img[i] = new int[cols];
    }
    return img;
}

// звільняє пам'ять
void deleteImage(int **&img, int rows)
{
    if (img == nullptr)
    {
        return;
    }
    for (int i = 0; i < rows; i++)
    {
        delete[] img[i];
        img[i] = nullptr;
    }
    delete[] img;
    img = nullptr;
}

int **rotateRight(int **img, int rows, int cols)
{
    int **result = createImage(cols, rows);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            result[j][rows - 1 - i] = img[i][j];
        }
    }
    deleteImage(img, rows);
    return result;
}

// 1. показати зображення
void showImage(int **img, int rows, int cols)
{
    cout << "Зображення " << rows << " x " << cols << ":" << endl;
    printTable(img, rows, cols);
    cout << endl << "Малюнок:" << endl;
    printPicture(img, rows, cols);
}

// 2. статистика яскравості
void showStatistics(int **img, int rows, int cols)
{
    int minRow, minCol, maxRow, maxCol;
    findExtremes(img, rows, cols, minRow, minCol, maxRow, maxCol);

    int *minRowPtr = img[minRow];
    int *maxRowPtr = img[maxRow];
    cout << "Найтемніший піксель: " << *(minRowPtr + minCol) << " (рядок " << minRow + 1 << ", стовпець " << minCol + 1 << ")" << endl;
    cout << "Найсвітліший піксель: " << *(maxRowPtr + maxCol) << " (рядок " << maxRow + 1 << ", стовпець " << maxCol + 1 << ")" << endl;
    int rowSum[20];
    int total = 0;
    for (int i = 0; i < rows; i++)
    {
        int *row = img[i];
        rowSum[i] = 0;
        for (int j = 0; j < cols; j++)
        {
            rowSum[i] += *(row + j);
        }
        total += rowSum[i];
    }
    cout << "Середня яскравість: " << (double)total / (rows * cols) << endl;
    cout << setprecision(1);
    cout << "Середня по рядках:";
    for (int i = 0; i < rows; i++)
    {
        cout << " " << (double)rowSum[i] / cols;
    }
    cout << endl;
}

// 3. інвертувати яскравість
void invertImage(int **img, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            img[i][j] = 9 - img[i][j];
        }
            
    }
    cout << "Яскравість інвертовано. " << endl;
    printTable(img, rows, cols);
}

// 4. віддзеркалити по горизонталі
void mirrorImage(int **img, int rows, int cols)
{
    cout << "Зображення віддзеркалено." << endl;
    cout << "Початкове: " << endl;
    printTable(img, rows, cols);

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols / 2; j++)
        {
            swapPixels(&img[i][j], &img[i][cols - 1 - j]);
        }
            
    }
    cout << endl << "Результат: " << endl;
    printTable(img, rows, cols);
}

// 5. повернути на 90 градусів
void rotateImage(int **&img, int &rows, int &cols)
{
    img = rotateRight(img, rows, cols);
    int temp = rows;              
    rows = cols;
    cols = temp;
    cout << "Зображення повернуто. Нові розміри: " << rows << " x " << cols << endl;
    printTable(img, rows, cols);
}

int main()
{
    cout << fixed << setprecision(2);
    int rows , cols;

    cout << "Висота зображення: ";
    if (!(cin >> rows) || rows < 1 || rows > 20)
    {
        cout << "Помилка: висота має бути цілим числом від 1 до 20" << endl;
        return 0;
    }
    cout << "Ширина зображення: ";
    if (!(cin >> cols) || cols < 1 || cols > 20)
    {
        cout << "Помилка: ширина має бути цілим числом від 1 до 20" << endl;
        return 0;
    }
    int **img = createImage(rows, cols);

cout << "Яскравість пікселів (0..9):" << endl;
for (int i = 0; i < rows; i++)
{
    for (int j = 0; j < cols; j++)
    {
        if (!(cin >> img[i][j]) || img[i][j] < 0 || img[i][j] > 9)
        {
            cout << "Помилка: яскравість має бути цілим числом від 0 до 9" << endl;
            deleteImage(img, rows);
            return 0;
        }
    }
}

    int choice;
    
    do
    {
        cout << left << setw(10) << "\nПункт     " << "Операція" << endl;
        cout << left << setw(10) << "1" << "Показати зображення" << endl;
        cout << left << setw(10) << "2" << "Статистика яскравості" << endl;
        cout << left << setw(10) << "3" << "Інвертувати яскравість" << endl;
        cout << left << setw(10) << "4" << "Віддзеркалити по горизонталі" << endl;
        cout << left << setw(10) << "5" << "Повернути на 90 градусів праворуч" << endl;
        cout << left << setw(10) << "0" << "Вийти" << endl;
        cout << "Ваш вибір: ";
        cin >> choice;
        cout << endl;
        if (cin.fail() || cin.peek() != '\n')
        {
            cin.clear();
            cin.ignore(12345, '\n');
            choice = -1;
        }
        switch (choice)
        {
            case 1: 
                showImage(img, rows, cols);
                break;
            case 2: 
                showStatistics(img, rows, cols); 
                break;
            case 3: 
                invertImage(img, rows, cols); 
                break;
            case 4:
                mirrorImage(img, rows, cols); 
                break;
            case 5: 
                rotateImage(img, rows, cols); 
                break;
            case 0: 
                cout << "Завершення роботи." << endl; 
                break;
            default: 
                cout << "Помилка: оберіть пункт меню від 0 до 5" << endl;
        }
    } while (choice != 0);

    deleteImage(img, rows);

    return 0;
}