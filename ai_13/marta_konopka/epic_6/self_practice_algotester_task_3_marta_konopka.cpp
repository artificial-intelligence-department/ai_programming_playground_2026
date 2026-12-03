#include <iostream>

using namespace std;
struct Voter{
    int start;
    int end;
};

int toSeconds(int h, int m, int s){
    return(h - 8) * 3600 + m * 60 + s;
}

int main(){
    int n;
    cin >> n;

    const int MAX_TIME = 12 * 3600;
    int changes[MAX_TIME + 1] = {0};

    Voter v;
    for(int i = 0; i < n; i++){
        int h1, m1, s1, h2, m2, s2;
        cin >> h1 >> m1 >> s1 >> h2 >> m2 >> s2;

        v.start = toSeconds(h1, m1, s1);
        v.end = toSeconds(h2, m2, s2);

        changes[v.start] += 1;
        changes[v.end] -= 1;
    }

        int people_inside = 0;
        int empty_seconds = 0;

        for(int t = 0; t < MAX_TIME; t++){
            people_inside += changes[t];
            if(people_inside == 0){
                empty_seconds++;
            }
        }
        cout << empty_seconds << endl;

        return 0;
}