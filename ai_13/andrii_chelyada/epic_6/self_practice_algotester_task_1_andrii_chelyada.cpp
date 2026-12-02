#include <iostream>

using namespace std;

// відрізок на прямій: де починається і де закінчується
struct Segment{
    int left;
    int right;
};

// скільки акумуляторів підніметься, якщо платформа стоїть у точці platform
int countBatteries(const int *positions, int n, int platform){
    Segment lifted = {platform, platform};      // спершу піднята лише сама точка платформи
    int counter = 0;

    for(int i = 0; i < n; i++){
        Segment battery = {positions[i], positions[i] + 1};    // акумулятор займає [x, x + 1]

        // торкається піднятої ділянки: його лівий край не правіше за її правий,
        // а його правий край не лівіше за її лівий
        if(battery.left <= lifted.right && battery.right >= lifted.left){
            counter++;
            // піднята ділянка розширюється на цей акумулятор
            if(battery.left < lifted.left){
                lifted.left = battery.left;
            }
            if(battery.right > lifted.right){
                lifted.right = battery.right;
            }
        }
    }
    return counter;
}

int main(){
    int n;
    cin >> n;

    int *positions = new int[n];        // позиції акумуляторів
    for(int i = 0; i < n; i++){
        cin >> positions[i];
    }

    int platform;
    cin >> platform;

    cout << countBatteries(positions, n, platform) << endl;

    delete[] positions;
    return 0;
}
