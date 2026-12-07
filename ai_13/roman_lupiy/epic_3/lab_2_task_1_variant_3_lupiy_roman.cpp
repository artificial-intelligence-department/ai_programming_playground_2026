#include <iostream>
using namespace std;

int main()
{
    int s = 0;
    for (int i = 1; i < 200; i += 2)
        s += i;
    cout << "Сума цілих додатніх непарних чисел, менших 200: " << s << endl;
    return 0;
}