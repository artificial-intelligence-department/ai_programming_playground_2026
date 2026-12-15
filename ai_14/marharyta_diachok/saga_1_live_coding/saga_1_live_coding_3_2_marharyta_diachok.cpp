#include <iostream>
using namespace std;



void NCD(int a, int b, int ncd) {
    int k = 1;
   if (a % k != 0 && b % k != 0) ncd = k;
   else {
   k++; NCD;
ncd = k;} /*При нормальній реалізації рекурсії далі треба було б поділити суму sum на знайдене НСД - це кількість наборів*/

}

int main() {
int ncd = 0;
int n = 0;
cin >> n;
int *a = new int[n];

int sum = 0;
for(int i = 0; i < n; i++) {
    sum += a[i];
}

int packs = 0;
packs = sum / n;


delete[] a;
    return 0;
}