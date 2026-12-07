#include <iostream>
#include <string>
using namespace std;
// своя структура даних — точка з координатами x і y
    struct Point {
    int x;
        int y;
};
// вказівники — функція через вказівник p змінює координати точки з main
void go(string s, Point *p) {
      for(int i = 0; i < s.size(); i ++) {
        if(s[i] == 'R') p->x++;
          else p->y++;
    }
}
int main() {
    string s;
    Point target;
   
    cin >> s;
    cin >> target.x >> target.y;
    Point robot = {0, 0};
    go(s, &robot);
    
    if(robot.x >= target.x && robot.y >= target.y)
          cout << "YES";
    else cout << "NO";
}