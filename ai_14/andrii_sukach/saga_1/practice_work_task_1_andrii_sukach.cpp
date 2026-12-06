/* Завдання 1 (Practice Work)
Виконав: Андрій Сукач  Група: СШІ-14
Варіант: 20*/
#include <iostream>
#include <cmath>

using namespace std;

int main(){
     //2. в коді використана як мінімум одна дійсна змінна (для менш точних змінних)
    float a = 0.5;
    float b = 2.9;
    float x = 0.3;

    //3. в коді використана як мінімум одна дійсна з подвійною точністю змінна (для більш точних обрахунків sin,e і тд)
    double alpha;

    //14. в коді використано математичні операції та математичні функції (для рахування sin, модулів, кореня)
    double op1 = pow(a,x);
    double op2 = pow(b,-x);
    double op3 = (a-b);
    double op4 = sin(op3);
    double op5 = fabs(op3);
    double op6 = sqrt(op5);
    double op7 = op2*op4;
    double op8 = op1+ op7;
    
    alpha = op8/op6;

    double beta;
    op1 = sqrt(a);
    op2 = exp(-op1);
    op3 = b*x;
    op4 = op3/a;
    op5 = cos(op4);
    op6 = a*op2;
    beta = op6*op5;

    cout << alpha << endl;
    cout << beta << endl;

    return 0;
}