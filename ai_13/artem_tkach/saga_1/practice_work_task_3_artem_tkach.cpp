#include <iostream>
#include <iomanip>
using namespace std;

double cubeVolume(double edge) {
    double volume = edge * edge * edge;
    return volume;
}

// float: опори - дробові значення
float parallelResistance(float r1, float r2) {
    if (r1 == 0 || r2 == 0) {
        return 0;
    }
    float result = r1 * r2 / (r1 + r2);
    return result;
}

double readEdge() {
    double edge = 0;
    do {
        cout << "Введіть довжину ребра (см) і натисніть клавішу <Enter> > ";
        cin >> edge;
        if (edge <= 0) {
            cout << "Ребро має бути додатним числом!" << endl;
        }
    } while (edge <= 0);
    return edge;
}

int main() {
    cout << "Обчислення об'єму куба." << endl;
    double edge = readEdge();
    double volume = cubeVolume(edge);
    cout << fixed << setprecision(2);
    cout << "Об'єм куба: " << volume << " куб.см." << endl;
    cout << endl;
    cout << "Обчислення опору двох паралельно з'єднаних резисторів." << endl;
    float r1 = 0;
    float r2 = 0;
    cout << "Величина першого опору (Ом) > ";
    // введення-виведення: опори вводить користувач
    cin >> r1;
    cout << "Величина другого опору (Ом) > ";
    cin >> r2;
    float resistance = parallelResistance(r1, r2);
    cout << "Опір ланцюга: " << resistance << " Ом" << endl;
    return 0;
}
