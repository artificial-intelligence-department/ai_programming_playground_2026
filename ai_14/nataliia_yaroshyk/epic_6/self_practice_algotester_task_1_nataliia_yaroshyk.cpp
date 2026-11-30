// Дороги та міста
#include <iostream>

using namespace std;

struct Town{
    int leader;
};

Town towns[100005];

// Пошук центрального міста для заданого міста v зі стисненням шляху
int getLeader(int v){
    while(towns[v].leader != v){
        towns[v].leader = towns[towns[v].leader].leader;
        v = towns[v].leader;
    }
    return v;
}

int main(){
    int n, m;
    cin >> n >> m;

    // До будівництва доріг кожне місто утворює власну окрему групу
    for(int i = 1; i <= n; i++){
        towns[i].leader = i;
    }

    int groups = n; // Поточна кількість компонент зв'язності

    // Опрацьовуємо кожну нову дорогу між містами a та b
    for(int j = 0; j < m; j++){
        int a, b;
        cin >> a >> b;

        int rootA = getLeader(a);
        int rootB = getLeader(b);

        // Якщо міста належать до різних областей — об'єднуємо їх
        if(rootA != rootB){
            towns[rootA].leader = rootB;
            groups--;
        }
        cout << groups << '\n';
    }

    return 0;
}