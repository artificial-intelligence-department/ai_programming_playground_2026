#include <iostream>
#include <iomanip>

using namespace std;

// 16. В коді використано свою структуру даних — для групування вхідних опорів r1, r2 та загального опору ланцюга в один об'єкт
struct Circuit {
    double r1;
    double r2;
    double totalR;
};

struct DictionaryStats {
    int pages;
    int wordsPerPage;
    int lettersPerWord;
    float letterWidthMm;
};

// 17. В коді використано вказівники — вказівник Circuit* c дозволяє змінити поле totalR безпосередньо в оригінальній структурі
void calculateSeriesResistance(Circuit* c) {
    c->totalR = c->r1 + c->r2;
}

int main() {
    const int MM_IN_METER = 1000;
    const int METERS_IN_KM = 1000;

    // ЧАСТИНА 1. Обчислення опору електричного ланцюга (Варіант 9)
    cout << "== ЧАСТИНА 1: Обчислення опору електричного ланцюга ==" << endl;

    Circuit myCircuit;

    cout << "Обчислення опору електричного ланцюга" << endl;
    cout << "при послiдовному з'єднаннi елементiв." << endl;
    cout << "Введiть початковi данi:" << endl;

    // 15 (доповнення). В коді використано оператор введення даних (cin) — для зчитування значень опорів з клавіатури
    cout << "Величина першого опору (Ом) > ";
    if(!(cin >> myCircuit.r1)){
        cout << "Помилка вводу!" << endl;
        return 0;
    };

    cout << "Величина другого опору (Ом) > ";
     if(!(cin >> myCircuit.r2)){
        cout << "Помилка вводу!" << endl;
        return 0;
    };

    if (myCircuit.r1 < 0 || myCircuit.r2 < 0) {
        cout << "Помилка: опiр не може бути вiд'ємним!" << endl;
    } else {
        calculateSeriesResistance(&myCircuit);
        cout << fixed << setprecision(2);
        cout << "Опiр ланцюга: " << myCircuit.totalR << " Ом" << endl;
    }

    // ЧАСТИНА 2. Задача про дарнасько-англійський словник
    cout << "\n===== ЧАСТИНА 2: Розрахунок параметрiв словника =====" << endl;

    DictionaryStats dict = {948, 30, 5, 2.0f};

    int totalWords = dict.pages * dict.wordsPerPage;
    double totalLengthMm = (double)totalWords * dict.lettersPerWord * dict.letterWidthMm;
    double totalLengthMeters = totalLengthMm / MM_IN_METER;
    double totalLengthKm = totalLengthMeters / METERS_IN_KM;

    cout << "Кiлькiсть дарнаських слiв у словнику: " << totalWords << " слiв" << endl;
    cout << fixed << setprecision(2);
    cout << "Довжина вiдрiзка: " << totalLengthMm << " мм ("
         << totalLengthMeters << " м або "
         << totalLengthKm << " км)" << endl;

    return 0;
}