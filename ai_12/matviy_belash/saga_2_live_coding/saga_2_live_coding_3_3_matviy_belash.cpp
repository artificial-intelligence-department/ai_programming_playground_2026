#include <iostream>

using namespace std;

int* mi(int* c, int n, int &id_min){

    int min = 1001;
    for(int i = 0; i < n; i ++){
        if(*(c+i) < min) {
            min = *(c+i);
            id_min = i + 1;
        }
    }
    return c+id_min-1;
}

int* mx(int* c, int n, int &id_min){

    int max = 0;
    for(int i = 0; i < n; i ++){
        if(*(c+i) >= max) {
            max = *(c+i);
            id_min = i + 1;
        }
    }
    return c+id_min-1;
}

int lc(int* c, int n, const int min){

    int count = 0;
    for(int i = 0; i < n; i ++){
        if(*(c+i) == min) count ++;
    }
    return count;

}

void translate(int* &c, int mid_id, int msx_id){

    if(mid_id < msx_id){
        for(int i = mid_id-1; i <= ((mid_id-1)+(msx_id-1))/2; i ++){
            int t = *(c+i);
            *(c+i) = *(c+msx_id-1-i + mid_id-1);
            *(c+msx_id-1-i + mid_id-1) = t;
        }
    }else{
        for(int i = msx_id-1; i <= ((mid_id-1)+(msx_id-1))/2; i ++){
            int t = *(c+i);
            *(c+i) = *(c+mid_id-1-i + msx_id-1);
            *(c+mid_id-1-i + msx_id-1) = t;
        }
    }

}

int main(){

    int n = 0;
    scanf("%d", &n);
    if(n < 1 || n > 1000) return 0;
    
    int* c = new int[n];
    for(int i = 0; i < n; i ++){
        scanf("%d", &*(c + i));
    }

    int id_min = 0;
    int* min = mi(c, n, id_min);
    int id_max = 0;
    int* max = mx(c, n, id_max);

    printf("%d %d\n", *min, id_min);
    printf("%d %d\n", *max, id_max);
    int count = lc(c, n, *min);
    printf("%d\n", count);

    translate(c, id_min, id_max);
    for(int i = 0; i < n; i ++){
        printf("%d ", *(c+i));
    }
    printf("\n");





    delete[] c;
    c = nullptr;
    return 0;
}