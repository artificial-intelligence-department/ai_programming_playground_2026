#include <iostream>

using namespace std;

//Пункт №7 - використано двовимірний масив для зберігання початкової матриці чисел
int a[1000][1000];
void swapelements(int &x, int &y){
    int tmp = x;
    x = y;
    y = tmp;
}
//Пункт №12 - використано рекурсивну функцію для сортування елементів матриці методом heap sort
void heapify(int size, int root, int m){
    int largest = root;
    int left = 2 * root + 1;
    int right = 2 * root + 2;
    if(left < size && a[left / m][left % m] > a[largest / m][largest % m]){
        largest = left;
    }
    if(right < size && a[right / m][right % m] > a[largest / m][largest % m]){
        largest = right;
    }
    if(largest != root){
        swapelements(a[root / m][root % m], a[largest / m][largest % m]);
        heapify(size, largest, m);

    }
}

void heapsort(int n, int m){
    int size = n * m;
    for(int i = size / 2 - 1; i >= 0; i-- ){
        heapify(size, i, m);
    }
    for(int i = size - 1; i > 0; i--){
    swapelements(a[0][0], a[i / m][i % m]);
    heapify(i, 0, m);
    }
}

int main(){
   int n, m;
   cin >> n >> m;

   for(int i = 0; i < n; i++){
    for(int j = 0; j < m; j++){
        cin >> a[i][j];
    }
   }
   heapsort(n, m);
   int count = 0;
   for(int i = 0; i < n * m -1; i++){
    int curr = a[i / m][i % m];
    int next = a[(i + 1) / m][(i + 1) % m];
    if(curr == next){
        count++;
        i++;
    }
   }
   cout << count << '\n';
   for(int i = 0; i < n * m - 1; i++){
    int curr = a[i / m][i % m];
    int next = a[(i + 1) / m][(i + 1) % m];
    if(curr == next){
        cout << curr << " ";
        i++;
    }
   }
return 0;

}