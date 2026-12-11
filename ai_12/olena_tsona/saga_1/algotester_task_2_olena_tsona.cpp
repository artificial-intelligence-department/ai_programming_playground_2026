#include <iostream>
using namespace std;
int digitSum(int x) //12. в коді використано рекурсивну функцію: digitSum викликає сама себе, щоб порахувати суму цифр числа 
{
    if (x == 0) return 0;

    return x % 10 + digitSum(x / 10);
}
int main() {
    int n;
    cin >> n;
    int count = 0;
    
    for (int i = 1; i <= n; i++) {

        int s = digitSum(i);
        bool lucky = true;

        
        while (s > 0) {
            int d = s % 10;       
            if (d != 4 && d != 7) {
                lucky = false;
                break;
            }
            s = s / 10;          
        }

        if (lucky) {
            count++;
        }
    }
    cout << count << endl;
    return 0;
}