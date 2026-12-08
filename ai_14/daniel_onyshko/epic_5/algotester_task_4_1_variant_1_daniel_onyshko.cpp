#include <iostream>
#include <algorithm>
 
void printArr(int *s, int *e){
    std::cout << e - s << '\n';
    for(int *p = s; p != e; p++){
        std::cout << *p << " ";
    }
    std::cout << '\n';
}
 
int main(){
    int N, M;
    std::cin >> N;
    int *a = new int[N];
    for(int i = 0; i < N; i++){
        std::cin >> a[i];
    }
    std::cin >> M;
    int *b = new int[M];
    for(int i = 0; i < M; i++){
        std::cin >> b[i];
    }
    std::sort(a, a + N);
    std::sort(b, b + M);
    int *r1 = new int[N];
    int *e1 = std::set_difference(a, a + N, b, b + M, r1);
    int *r2 = new int[M];
    int *e2 = std::set_difference(b, b + M, a, a + N, r2);
    int *r3 = new int[N + M];
    int *e3 = std::set_intersection(a, a + N, b, b + M, r3);
    int *r4 = new int[N + M];
    int *e4 = std::set_union(a, a + N, b, b + M, r4);
    int *r5 = new int[N + M];
    int *e5 = std::set_symmetric_difference(a, a + N, b, b + M, r5);
    printArr(r1, e1);
    printArr(r2, e2);
    printArr(r3, e3);
    printArr(r4, e4);
    printArr(r5, e5);
    delete[] a;
    delete[] b;
    delete[] r1;
    delete[] r2;
    delete[] r3;
    delete[] r4;
    delete[] r5;
    return 0;
}

