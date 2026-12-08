/*
Космозаправки, Момоток Артем, ШІ-13
*/
#include <iostream>

using namespace std;

const int MAX_SIZE = 2000005;  
bool isComposite[MAX_SIZE];     
int diff[MAX_SIZE + 5];       

int main() {

    int a, b, k;
    cin >> a >> b >> k;         

    int limit = b + k;

    // Решето Ератосфена для визначення простих чисел 
    for (int i = 2; i * i <= limit; i++) {
        if (!isComposite[i]) {                  
            for (int j = i * i; j <= limit; j += i)
                isComposite[j] = true;       
        }
    }

    // Зона впливу для кожного простого числа [prime - k, prime + k]
    for (int prime = 2; prime <= limit; prime++) {
        if (!isComposite[prime]) {
            int left = prime - k;            

            if (left < 0) left = 0;             

            int right = prime + k;             

            if (right > b) right = b;           

            if (left <= right) {
                diff[left]++;                   
                diff[right + 1]--;             
            }
        }
    }

    int badCount = 0, goodCount = 0;

    for (int i = 0; i <= b; i++) {
        badCount += diff[i];                    
        if (i >= a && badCount == 0) goodCount++;   
    }

    cout << goodCount << endl;
    return 0;
}