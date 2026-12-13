#include <iostream>
using namespace std;
int main() {
    int n;
    if (!(cin >> n)) 
    {
        return 0;
    }
    int inside = 0;    
    bool error = false; 
    for (int i = 0; i < n; i++) {
        char event[10];
        cin >> event;
        if (event[0] == 'I') {
            inside++;
        } else {
            if (inside == 0)
            {
                error = true; 
            } 
            else 
            {

                inside--;
            }
        }
    }

    if (error) {
        cout << "Error\n";
    } else if (inside > 0) {
        cout << "Cunning elector\n";
    } else {
        cout << "Just a fantasy\n";
    }
    return 0;
}