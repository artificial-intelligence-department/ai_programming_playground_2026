#include <iostream>
using namespace std;
int numsteps (int x, int y, int i, int j){
    int distrow=x-i;
    if (distrow<0) distrow=-distrow;
    int distcol=y-j;
    if (distcol<0) distcol=-distcol;
    return distrow+distcol;
    }
int main(){
    int n;
    cin>>n;
    int m;
    cin>>m;
    int x;
    cin>>x;
    int y;
    cin>>y;
        int **arr=new int*[n]; // array of pointers for rows
        for (int i=0; i<n; i++){
            arr[i]=new int[m]; //array of cols
        }
        x--;//index from 0
        y--;
        int peak=0;
        int steps;
       for (int i=0; i<n; i++){
        for (int j=0; j<m; j++){
            steps=numsteps (x, y, i, j);
            if (steps>peak){
                peak=steps;
            }
        }
       }
       for (int i=0; i<n; i++){
        for (int j=0; j<m; j++){
            steps=numsteps (x, y, i, j);
            arr[i][j]=peak-steps;
            cout<<arr[i][j]<<" ";
        }
        cout<<endl;
    }
    for (int i=0; i<n; i++){
        delete[] arr[i];
    }
    delete[] arr;
    return 0;
}
