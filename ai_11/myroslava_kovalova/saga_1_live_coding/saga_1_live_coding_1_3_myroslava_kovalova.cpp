#include <iostream>

using namespace std;


void countDots(char *arr, int m, int &longest, int &free){
    free = 0;
    for(int i = 0; i<m; i++){
        if(arr[i]=='.') free++;
    }
    longest = 0;
    int len =0;
    for (int i = 0; i<m-1; i++){
        if((arr[i]=='.') && (arr[i+1]=='.')){
            len++;
        }
        else if((arr[i]=='.') && (arr[i+1]!='.') && (len>0)){
            if(len>longest) longest = len;
            len = 0;
        }else if((arr[i]=='.') && (arr[i+1]!='.') && (len==0)){
            len = 1;
            if(len>longest) longest = len;
        }
    }
}

int main(){
    int n, m;

    scanf("%d %d", &n, &m);

    char **arr = new char*[n];
    for (int i = 0; i<n; i++){
        arr[n]=new char[m];
    }
    for (int i = 0; i<n; i++){
       scanf("%s", arr[n]); 
    }
    int **answer_arr = new int*[n];
    for (int i = 0; i<2; i++){
        answer_arr[n]=new int[2];
    }
    for (int i = 0; i<n; i++){
        int free, longest;
        countDots(arr[n], m, longest, free);
        answer_arr[i][0] = free;
        answer_arr[i][1] = longest;
    }
    int sum = 0;
    for (int i = 0; i<n; i++){
        sum+=answer_arr[i][0];
    }
    float precent = float(sum)/(n*m);
    int max_len = answer_arr[0][1];
    for (int i = 0; i<n; i++){
        if (answer_arr[i][1]>max_len) max_len = answer_arr[i][1];
    }
    for (int i = 0; i<n; i++){
        printf("%d %d\n", answer_arr[i][0], answer_arr[i][1]);
    }
    printf("%f\n%d", precent, max_len);

    for(int i = 0; i< n; i++){
        delete [] arr[n];
    }
    delete [] arr;
    arr == nullptr;
    for(int i = 0; i< n; i++){
        delete [] answer_arr[n];
    }
    delete [] answer_arr;
    answer_arr == nullptr;
}