#include <iostream>
#include <algorithm>
#include <cmath>

int main(){
    int N, M;
    std::cin >> N >> M;

    int x, y;
    std::cin >> x >> y;

    int distances[4];
    distances[0] = std::abs(1 - x) + std::abs(1 - y);
    distances[1] = std::abs(1 - x) + std::abs(M - y);
    distances[2] = std::abs(N - x) + std::abs(1 - y);
    distances[3] = std::abs(N - x) + std::abs(M - y);

    std::sort(distances, distances + 4);
    int max = distances[3];

    for(int i = 0; i < N; i++){
        for(int j = 0; j < M; j++){
            int peak = std::abs(i + 1 - x) + std::abs(j + 1 - y);
            std::cout << (max - peak);
            if(j == M - 1){
                std::cout << "";
            } else {
                std::cout << " ";
            }
        }
        std::cout << '\n';
    }
    return 0;
} 