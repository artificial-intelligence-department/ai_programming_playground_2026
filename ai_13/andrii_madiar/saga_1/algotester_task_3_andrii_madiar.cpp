#include <iostream>
#include <cmath>
using namespace std;
struct Decartes{
    int x, y;
};
double range(Decartes a, Decartes b){
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}
int main(){
    Decartes home;
    cin >> home.x >> home.y;
    int n, k;
    cin >> n >> k;
    Decartes *point = new Decartes [n];
    double *dist = new double [n];
    for(int i = 0; i<n; i++){
        cin >> point[i].x >> point[i].y;
        dist[i] = range(home, point[i]);
    }
    for(int i = 0; i<n-1; i++){
        bool action = false;
        for(int j = 0; j<n-i-1; j++){
            if(dist[j] > dist[j+1]){
                action = true;
                double temp = dist[j];
                dist[j] = dist[j+1];
                dist[j+1] = temp;
            }
        }
        if(!action)break;
    }
    cout << dist[k-1];
    delete[] point;
    delete[] dist;
}