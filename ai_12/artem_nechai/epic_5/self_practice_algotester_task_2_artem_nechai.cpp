#include <iostream>

using namespace std;

void mergeSort(int* arr, int n) {
    int* arr_read = arr;
    int* arr_write = new int[100000];

    int size = 2;
    int size_half = 1;
    while (size_half < n) {
        int idx = 0;
        int i = 0;
        for (i; i + size_half < n; i+=size) {
            int i1 = i;
            int i1_end = i + size_half;
            int i2 = i1_end;
            int i2_end = i + size;
            if (i2_end > n) i2_end = n;

            while (i1 < i1_end && i2 < i2_end) {
                if (arr_read[i1] < arr_read[i2])
                    arr_write[idx++] = arr_read[i1++];
                else
                    arr_write[idx++] = arr_read[i2++];
            }

            if (i2 < i2_end) { i1 = i2; i1_end = i2_end; }
            for (i1; i1 < i1_end; ++i1)
                arr_write[idx++] = arr_read[i1];
        }
        for (i; i < n; ++i)
            arr_write[idx++] = arr_read[i];

        int* t = arr_read;
        arr_read = arr_write;
        arr_write = t;

        size_half = size;
        size <<= 1;
    }

    if (arr_write == arr) {
        for (int i = 0; i < n; ++i)
            arr[i] = arr_read[i];
        arr_write = arr_read;
    }

    delete[] arr_write;
}


int main() {
    int n;
    scanf("%d", &n);

    int arr_min[100000];
    int arr_max[100000];

    for (int i = 0; i < n; ++i)
        scanf(" %d", arr_min+i);

    for (int i = 0; i < n; ++i) {
        scanf(" %d", arr_max+i);
        arr_max[i] += arr_min[i];
    }

    mergeSort(arr_min, n);
    mergeSort(arr_max, n);

    int min = arr_min[0];
    int max = arr_max[n-1];

    long long arr_max_value_power_1[100000];
    long long arr_max_value_power_2[100000];
    long long arr_min_value_power_1[100000];
    long long arr_min_value_power_2[100000];
    long long v = arr_max[0];
    arr_max_value_power_1[0] = v;
    arr_max_value_power_2[0] = v * v;
    for (int i = 1; i < n; ++i) {
        v = arr_max[i];
        arr_max_value_power_1[i] = arr_max_value_power_1[i-1] + v;
        arr_max_value_power_2[i] = arr_max_value_power_2[i-1] + v * v;
    }
    v = arr_min[n-1];
    arr_min_value_power_1[n-1] = v;
    arr_min_value_power_2[n-1] = v * v;
    for (int i = n-2; i >= 0; --i) {
        v = arr_min[i];
        arr_min_value_power_1[i] = arr_min_value_power_1[i+1] + v;
        arr_min_value_power_2[i] = arr_min_value_power_2[i+1] + v * v;
    }

    long long best_sum;
    
    for (int a = min; a <= max; ++a) {        
        // Getting id for all that lower
        int v;
        int d1 = 0;
        int d2 = n-1;
        while (d1 >= 0 && d2 < n) {
            int d_mid = d1 + ((d2 - d1) >> 1);
            v = arr_max[d_mid];
            
            if (d1 == d2) {
                if (v > a) --d1;
                break;
            }
            if (a > v) {
                d1 = d_mid+1;
            } else {
                d2 = d_mid;
            }
        }
        int id_lower = d1;

        // Getting id for all that higher
        v;
        d1 = 0;
        d2 = n-1;
        while (d1 >= 0 && d2 < n) {
            int d_mid = d1 + ((d2 - d1) >> 1);
            v = arr_min[d_mid];
            
            if (d1 == d2) {
                if (a > v) ++d1;
                break;
            }
            if (a > v) {
                d1 = d_mid+1;
            } else {
                d2 = d_mid;
            }
        }
        int id_higher = d1;

        long long max_value_1 = (id_lower >= 0) ? arr_max_value_power_1[id_lower] : 0;
        long long max_value_2 = (id_lower >= 0) ? arr_max_value_power_2[id_lower] : 0;
        long long min_value_1 = (id_higher < n) ? arr_min_value_power_1[id_higher] : 0;
        long long min_value_2 = (id_higher < n) ? arr_min_value_power_2[id_higher] : 0; 

        long long s1 = max_value_1 - (id_lower + 1) * a
                     + min_value_1 - (n - id_higher) * a;

        long long s2 = max_value_2 - 2LL * a * max_value_1 + 1LL * (id_lower + 1) * a * a
                     + min_value_2 - 2LL * a * min_value_1 + 1LL * (n - id_higher) * a * a;

        long long s = 2LL * (s2 * n - s1 * s1);
        if (a == min || s < best_sum) best_sum = s;
    }

    printf("%lld", best_sum);

    return 0;
}