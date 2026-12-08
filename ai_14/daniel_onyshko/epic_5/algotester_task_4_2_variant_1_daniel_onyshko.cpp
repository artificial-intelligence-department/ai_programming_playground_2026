#include <iostream>
 
void printArr(int *s, int k){
    std::cout << k << '\n';
    for(int i = 0; i < k; i++){
        std::cout << s[i] << " ";
    }
    std::cout << '\n';
}
 
void bubble(int *a, int k){
    for(int i = 0; i < k - 1; i++){
        for(int j = 0; j < k - i - 1; j++){
            if(a[j] > a[j + 1]){
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
}
 
int difference(int *a, int n, int *b, int m, int *res){
    int i = 0, j = 0, k = 0;
    while(i < n){
        if(j >= m || a[i] < b[j]){
            res[k++] = a[i++];
        } else if(a[i] > b[j]){
            j++;
        } else {
            i++;
            j++;
        }
    }
    return k;
}
 
int intersection(int *a, int n, int *b, int m, int *res){
    int i = 0, j = 0, k = 0;
    while(i < n && j < m){
        if(a[i] < b[j]){
            i++;
        } else if(a[i] > b[j]){
            j++;
        } else {
            res[k++] = a[i];
            i++;
            j++;
        }
    }
    return k;
}
 
int unite(int *a, int n, int *b, int m, int *res){
    int i = 0, j = 0, k = 0;
    while(i < n || j < m){
        if(j >= m || (i < n && a[i] < b[j])){
            res[k++] = a[i++];
        } else if(i >= n || a[i] > b[j]){
            res[k++] = b[j++];
        } else {
            res[k++] = a[i];
            i++;
            j++;
        }
    }
    return k;
}
 
int symmetric(int *a, int n, int *b, int m, int *res){
    int i = 0, j = 0, k = 0;
    while(i < n || j < m){
        if(j >= m || (i < n && a[i] < b[j])){
            res[k++] = a[i++];
        } else if(i >= n || a[i] > b[j]){
            res[k++] = b[j++];
        } else {
            i++;
            j++;
        }
    }
    return k;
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
    bubble(a, N);
    bubble(b, M);
    int *res = new int[N + M];
    int k = difference(a, N, b, M, res);
    printArr(res, k);
    k = difference(b, M, a, N, res);
    printArr(res, k);
    k = intersection(a, N, b, M, res);
    printArr(res, k);
    k = unite(a, N, b, M, res);
    printArr(res, k);
    k = symmetric(a, N, b, M, res);
    printArr(res, k);
    delete[] a;
    delete[] b;
    delete[] res;
    return 0;
}
