//Числа для малят

#include <iostream>
#include <string>

using namespace std;

void quickSort(int a[], int begin, int end, bool ascending = true) {
    if (begin >= end) return;

    int i = begin;
    int j = end;
    int pivot = a[begin + (end - begin) / 2];

    while (i <= j) {
        if (ascending) {
            while (a[i] < pivot) i++;
            while (a[j] > pivot) j--;
        } else {
            while (a[i] > pivot) i++;
            while (a[j] < pivot) j--;
        }

        if (i <= j) {
            int temp = a[i]; 
            a[i] = a[j]; 
            a[j] = temp;
            i++;
            j--;
        }
    }

    if (begin < j) quickSort(a, begin, j, ascending);
    if (i < end) quickSort(a, i, end, ascending);
}


int main (){

    string input;
    cin >> input;

    size_t len = input.length();

    int *nums = new int[len];
    for(long long i = 0; i < len; i++){
        nums[i] = input[i] - '0';
    }

    quickSort(nums, 0, len - 1);
    int firstNotNull = 0;
    for(long long i = 0; i < len; i++){
        if(nums[i] != 0){
            firstNotNull = i;
            break;
        }
    }
    swap(nums[0], nums[firstNotNull]);

    for(long long i = 0; i < len; i++) cout << nums[i];
    cout << " ";

    quickSort(nums, 0, len - 1, false);

    for(long long i = 0; i < len; i++) cout << nums[i];
    cout << endl;

    delete [] nums;
    return 0;
}