/*
Алготестер 4_2, Варіант 3
Нечай Артем
ШІ-12
*/
#include <iostream>

using namespace std;

int fix_similar(int* arr, int& n) {
    int real_size = n;
    int offset = 0;
    int last_number = arr[0];

    for (int i = 1; i < n; ++i) {
        if (last_number == arr[i]) {
            ++offset;
            --real_size;
        } else {
            last_number = arr[i];
            arr[i-offset] = arr[i];
        }
    }

    return real_size;
}

int sort_up(int* arr, int& n, int* arr_out) {
    int step = 2;
    int step_half = 1;
    int i, j1, j2, j1_end, j2_end, arr_out_i;
    int* arr_read_from = arr;
    int* arr_write_to = arr_out;
    int* arr_t;

    while (step_half < n) {
        arr_out_i = 0;
        for (i = 0; i + step_half < n; i+=step) {
            j1 = i;
            j1_end = i + step_half;
            j2 = j1_end;
            j2_end = i + step;
            
            if (j2_end > n) j2_end = n;

            while (j1 < j1_end && j2 < j2_end) {
                if (arr_read_from[j1] < arr_read_from[j2]) {
                    arr_write_to[arr_out_i++] = arr_read_from[j1++];
                } else {
                    arr_write_to[arr_out_i++] = arr_read_from[j2++];
                }
            }

            if (j1 == j1_end) { j1 = j2; j1_end = j2_end; }
            for (j1; j1 < j1_end; ++j1) {
                arr_write_to[arr_out_i++] = arr_read_from[j1];
            }
        }
        // Write data which skipped sorting on last iteration because it's already sorted
        // From one array to another not to lose it
        for (i; i < n; ++i) {
            arr_write_to[i] = arr_read_from[i];
        }
        
        step_half = step;
        step <<= 1;
        
        // Swap positions
        arr_t = arr_read_from;
        arr_read_from = arr_write_to;
        arr_write_to = arr_t;
    }

    if (arr_write_to == arr_out) {
        for (int i = 0; i < n; ++i) {
            arr_out[i] = arr_read_from[i];
        }
    }

    return fix_similar(arr_out, n);
}

int sort_down(int* arr, int& n, int* arr_out) {
    int step = 2;
    int step_half = 1;
    int i, j1, j2, j1_end, j2_end, arr_out_i;
    int* arr_read_from = arr;
    int* arr_write_to = arr_out;
    int* arr_t;

    while (step_half < n) {
        arr_out_i = 0;
        for (i = 0; i + step_half < n; i+=step) {
            j1 = i;
            j1_end = i + step_half;
            j2 = j1_end;
            j2_end = i + step;
            
            if (j2_end > n) j2_end = n;

            while (j1 < j1_end && j2 < j2_end) {
                if (arr_read_from[j1] > arr_read_from[j2]) {
                    arr_write_to[arr_out_i++] = arr_read_from[j1++];
                } else {
                    arr_write_to[arr_out_i++] = arr_read_from[j2++];
                }
            }

            if (j1 == j1_end) { j1 = j2; j1_end = j2_end; }
            for (j1; j1 < j1_end; ++j1) {
                arr_write_to[arr_out_i++] = arr_read_from[j1];
            }
        }
        // Write data which skipped sorting on last iteration because it's already sorted
        // From one array to another not to lose it
        for (i; i < n; ++i) {
            arr_write_to[i] = arr_read_from[i];
        }
    
        step_half = step;
        step <<= 1;
        
        // Swap positions
        arr_t = arr_read_from;
        arr_read_from = arr_write_to;
        arr_write_to = arr_t;
    }

    if (arr_write_to == arr_out) {
        for (int i = 0; i < n; ++i) {
            arr_out[i] = arr_read_from[i];
        }
    }

    return fix_similar(arr_out, n);
}

int main() {
    int n;
    scanf("%d", &n);
    
    int arrs_size[3] = {};
    int arrs[3][1000];
    int value, k;

    for (int i = 0; i < n; ++i) {
        scanf("%d", &value);
        k = value % 3;
        arrs[k][arrs_size[k]++] = value;
    }

    int arr_output[1000];
    int arr_output_offset = 0;
    for (int i = 0; i < 3; ++i) {
        if (arrs_size[i] != 0) {
            if (i == 1) { // Остача від ділення непарна
                arr_output_offset += sort_down(arrs[i], arrs_size[i], arr_output + arr_output_offset);
            } else {
                arr_output_offset += sort_up(arrs[i], arrs_size[i], arr_output + arr_output_offset);
            }
        }
    }

    printf("%d\n", arr_output_offset);
    for (int i = 0; i < arr_output_offset; ++i) {
        printf("%d ", arr_output[i]);
    }

    return 0;
}