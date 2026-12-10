// N3v20
#include <iostream>
#include <iomanip>
#include <cctype>
#include <cmath>

using namespace std;

const double PI = 3.14159265358979323846;

// 16 - використано свою структуту даних - для збереження параметрів фізичної моделі
struct ModelState{
private:
    double speed = 0;
public:
    double dist;
    int sec;

    void speedCalculate(){
        speed = 3.6*dist/sec;
    }

    double speedGet(){
        return speed;
    }
};

struct Time{
    int min = 0;
    int sec = 0;
};

int TimeToSec(Time T){
    return 60*T.min+T.sec;
}

void parseData(double &d, Time &T){
    // 15 - оператори вводу та виводу - для зчитування даних та виведення інформації про помилку
    cout << "Введіть довжину дистанції (метрів) > ";
    double input1;
    cin >> input1;
    if (cin.fail()){
        cout << "Помилка вводу\n";
        return;
    }
    if (input1<=0){
        cout << "Відстань повинна бути додатньою\n";
        return;
    }

    cout << "Введіть час (хвилин.секунд) > ";
    string input2;
    cin >> input2;
    if (cin.fail()){
        cout << "Помилка вводу\n";
        return;
    }

    int min = 0;
    int sec = 0;

    int len = input2.length();
    int cur = 0;
    // 9 - цикли while - для посимвольного обходу рядка
    while (cur < len){
        // 10 - break - для виходу з циклу після знаходження роздільника
        if (input2[cur]=='.') break;
        cur++;
    }
    if (input2[cur]!='.' || cur==len-1){
        cout << "Помилка вводу\n";
        return;
    }

    int point = cur;
    cur = point-1;
    while (cur >= 0){
        if (!isdigit(input2[cur])){
            cout << "Помилка вводу\n";
            return;
        }
        min+=pow(10, point-cur-1)*int(input2[cur]-'0');
        cur--;
    }

    cur = len-1;
    while (cur > point){
        if (!isdigit(input2[cur])){
            cout << "Помилка вводу\n";
            return;
        }
        sec+=pow(10, len-cur-1)*int(input2[cur]-'0');
        cur--;
    }

    d = input1;
    T.min = min;
    T.sec = sec;
}

int main(){
    cout << fixed << setprecision(2);

    // 3 - змінні з 
    double dist = -1;
    int sec = 0;
    Time T = {0, 0};

    cout << "Обчислення швидкості бігу.\n";
    parseData(dist, T);
    sec = TimeToSec(T);
    if (cin.fail() || sec<=0 || dist <=0){
        return 0;
    }
    ModelState *M = new ModelState; 
    M->dist = dist;
    M->sec = sec;

    M->speedCalculate();
    cout << "Дистанція: " << dist << "\n";
    cout << "Час: " << T.min << " хв " << T.sec << " сек = " << sec << " сек\n";
    cout << "Швидкість бігу = " << M->speedGet() << " км/год\n\n\n";

    delete M;

    cout << "Обчислення об'єму:\n";

    double R = -1;
    cout << "Введіть радіус: ";
    cin >> R;
    if (cin.fail() || R<=0){
        cout << "Помилка вводу\n";
        return 0;
    }

    cout << "Об'єм: " << (3.0/4*PI*pow(R, 3)) << "\n";
    cout << "Площа поверхні: " << (4*PI*pow(R, 2)) << "\n";

    return 0;
}