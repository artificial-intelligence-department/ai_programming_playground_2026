/*
Алготестер 6, Варіант 2
Нечай Артем
ШІ-12
*/
#include <iostream>

int bishop_moveset[][2] = {{1,1}, {1,-1}, {-1,1}, {-1,-1}};
int rook_moveset[][2] = {{0,1}, {0,-1}, {1,0}, {-1,0}};
int knight_moveset[][2] = {{2,1}, {2,-1}, {-2,1}, {-2,-1}, {1,2}, {1,-2}, {-1,2}, {-1,-2}};
int pawn_moveset[][2] = {{1,-1}, {-1,-1}};
int king_moveset[][2] = {{1,1}, {1,-1}, {-1,1}, {-1,-1}, {0,1}, {0,-1}, {1,0}, {-1,0}};

bool is_possible(int x, int y) {
    return x >= 0 && x < 8 && y >= 0 && y < 8;
}

void bubble_sort(char* arr, int &arr_size) {
    for (int i = 0; i < arr_size-1; ++i) {
        for (int j = 0; j < arr_size - 1 - i; ++j) {
            if (arr[j] > arr[j+1]) {
                char t = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = t;
            }
        }
    }

    int offset = 0;
    char last_char = arr[0];
    for (int i = 1; i < arr_size; ++i) {
        if (last_char == arr[i]) {
            ++offset;
        } else {
            arr[i-offset] = arr[i];
            last_char = arr[i];
        }
    }
    arr_size -= offset;
}

void print_is_attacked(char board[][8], int y0, int x0) {

    if (board[y0][x0] != 'O') {
        printf("X\n");
        return;
    }

    int x, y;
    char piece;

    char piece_attacked_by[64];
    int piece_attacked_by_count = 0;

    for (int i = 0; i < 4; ++i) {
        x = x0;
        y = y0;
        while (true)
        {
            x += bishop_moveset[i][0];
            y += bishop_moveset[i][1];

            if (is_possible(x, y)) {
                piece = board[y][x];

                if (piece == 'B' || piece == 'Q') {
                    piece_attacked_by[piece_attacked_by_count++] = piece;
                } 
            } else {
                break;
            }
        }
    }

    
    for (int i = 0; i < 4; ++i) {
        x = x0;
        y = y0;
        while (true)
        {
            x += rook_moveset[i][0];
            y += rook_moveset[i][1];

            if (is_possible(x, y)) {
                piece = board[y][x];

                if (piece == 'R' || piece == 'Q') {
                    piece_attacked_by[piece_attacked_by_count++] = piece;
                }
            } else {
                break;
            }
        }
    }

    
    for (int i = 0; i < 8; ++i) {
        x = x0;
        y = y0;
        
        x += knight_moveset[i][0];
        y += knight_moveset[i][1];

        if (is_possible(x, y)) {
            piece = board[y][x];

            if (piece == 'N') {
                piece_attacked_by[piece_attacked_by_count++] = piece;
            }
        }
    }

    
    for (int i = 0; i < 2; ++i) {
        x = x0;
        y = y0;
        
        x += pawn_moveset[i][0];
        y += pawn_moveset[i][1];

        if (is_possible(x, y)) {
            piece = board[y][x];

            if (piece == 'P') {
                piece_attacked_by[piece_attacked_by_count++] = piece;
            }
        }
    }

    
    for (int i = 0; i < 8; ++i) {
        x = x0;
        y = y0;
        
        x += king_moveset[i][0];
        y += king_moveset[i][1];

        if (is_possible(x, y)) {
            piece = board[y][x];

            if (piece == 'K') {
                piece_attacked_by[piece_attacked_by_count++] = piece;
            }
        }
    }

    if (piece_attacked_by_count == 0) {
        printf("O\n");
        return;
    }

    bubble_sort(piece_attacked_by, piece_attacked_by_count);

    for (int i = 0; i < piece_attacked_by_count; ++i)
        printf("%c", piece_attacked_by[i]);

    printf("\n");
}

int main() {
    char board[8][8];

    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            scanf(" %c", &board[y][x]);
        }
    }

    int n;
    scanf(" %d", &n);

    int* arr_values = new int[n * 2];

    for (int i = 0; i < n; ++i)
        scanf(" %d %d", &arr_values[i * 2], &arr_values[i * 2 + 1]);

    for (int i = 0; i < n; ++i) {
        print_is_attacked(board, arr_values[i * 2] - 1, arr_values[i * 2 + 1] - 1);
    }

    delete[] arr_values;

    return 0;
}