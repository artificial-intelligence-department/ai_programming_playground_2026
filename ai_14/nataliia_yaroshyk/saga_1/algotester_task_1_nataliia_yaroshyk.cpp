#include <iostream>
using namespace std;

// 12. В коді використано рекурсивну функцію - послідовно обходить елементи масиву та підраховує пари однакових сусідів
int count(int* a, int n, int sameCount){
    if(n == 1){
        return sameCount / 2;
    }

    if(*a == *(a + 1)){
        return count(a + 1, n - 1, sameCount + 1);
    }else{
        return (sameCount / 2) + count(a + 1, n - 1, 1);
    }
}

int main(){
    int n;
    cin >> n;
    
    // 6. В коді використаний одновимірний масив - зберігає послідовність з n введених елементів
    // 17. В коді використано вказівники - для динамічного виділення пам'яті та передачі адреси елементів у функцію
    int* a = new int[n];

    for(int i = 0; i < n; i++){
        cin >> a[i];
    }

    cout << count(a, n, 1) << "\n";

    delete[] a;
    return 0;
}