// Задача "Цікава гра"

#include<iostream>

// Критерій 16: використано свою структуру даних
struct Board
{
    int w, h;
};

int main()
{
    Board board;
    std::cin >> board.w >> board.h;
    
    // Критерій 5: використані умовні оператори та розгалуження
    if(board.w % 2 == 0 || board.h % 2 == 0) std::cout << "Dragon";
    else std::cout << "Imp";

    return 0;
}
