#include <iostream>
#include <string>
using namespace std;

enum status{WAIT, ROAD, DONE};

struct Time{
    int mins = 0;
    int hours = 0;
};

struct Order{
    Time time;
    status Status;
    int id;
    int d = 0;
};

struct Depot{
    Order orders[1001];
};

int main(){
    int n = 0;
    cin >> n;
    Depot depot;
    for(int i = 0; i < n; i++){
        string query;
        cin >> query;
        if(query == "NEW"){
            char tmp;
            Order NEW;
            cin >> NEW.id >> NEW.time.hours >> tmp >> NEW.time.mins >> NEW.d;
            NEW.Status = status::WAIT;
            depot.orders[NEW.id] = NEW;
        }
        else if(query == "NEXT"){
            int id = 0;
            cin >> id;
            if(depot.orders[id].Status != status::DONE){
                if(depot.orders[id].Status == status::WAIT) depot.orders[id].Status= status::ROAD;
                else depot.orders[id].Status = status::DONE;
            }
            else cout << "ERROR\n";
        }
        else if(query == "INFO"){
            int id = 0;
            cin >> id;

        }
        else if(query == "LATE"){
            int hours = 0;
            int mins = 0;
            char tmp;
            cin >> hours >> tmp >> mins;
        }
    }
    return 0;
}