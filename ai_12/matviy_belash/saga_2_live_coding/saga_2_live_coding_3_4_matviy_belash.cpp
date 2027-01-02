#include <iostream>
#include <cstring>

using namespace std;

struct Queue {
    char name[21];
    Queue* next;
    int id;
};

enum Comand { ARRIVE, PRINT, SERVE, STAT, SIZE };

bool enter_comand(Comand &moment){

    char buff[200];
    cin.getline(buff, 200);
    if(cin.fail()) return 0;

    int i = 0;
    char comand[10]; int id = 0;
    while(buff[i] != 0){
        while(buff[i] == ' ' || buff[i] == '\t') i ++;

        while(isalpha(buff[i])){
            comand[id++] = buff[i++];
        }
        comand[id] = '\0';

        if(strstr("SERVE", buff) == 0){
            moment = Comand::SERVE;
            return true;
        }
        if(strstr("PRINT", buff) == 0){
            moment = Comand::PRINT;
            return true;
        }
        if(strstr("STAT", buff) == 0){
            moment = Comand::STAT;
            return true;
        }
        if(strstr("SIZE", buff) == 0){
            moment = Comand::SIZE;
            return true;
        }
        if(strstr("ARRIVE", buff) == 0){
            moment = Comand::ARRIVE;
        }
    }

}

int main(){

    int size = 0;
    int n_c = 0;
    cin >> size;
    if(cin.fail() || size < 1 || size > 100) return 0;

    cin >> n_c;
    if(cin.fail() || n_c < 1 || n_c > 1000) return 0;

    for(int i = 0; i < n_c; i ++){
        Comand moment;
        switch(moment){

            case Comand::SERVE:{

                break;
            }

            case Comand::SIZE:{

                break;
            }

            case Comand::PRINT:{

                break;
            }

            case Comand::STAT:{

                break;
            }

            case Comand::ARRIVE:{

                break;
            }

        }

    }

    return 0;
}