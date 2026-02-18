#ifndef GAME_H
#define GAME_H

#include <stdbool.h>

#define BOARD_SIZE 8

typedef enum { EMPTY = 0, ROOK = 1, QUEEN = 2, BISHOP = 3, KNIGHT = 4 } PieceType;
typedef enum { NONE = 0, WHITE = 1, BLACK = 2 } Color;

typedef struct { PieceType type; Color color; } Piece;

typedef struct { int sx, sy, dx, dy; } Move;

void init_board(Piece board[BOARD_SIZE][BOARD_SIZE]);
void print_board(Piece board[BOARD_SIZE][BOARD_SIZE]);
int generate_moves(Piece board[BOARD_SIZE][BOARD_SIZE], Color color, Move moves[], int max_moves);
int apply_move(Piece board[BOARD_SIZE][BOARD_SIZE], Move m);
int count_pieces(Piece board[BOARD_SIZE][BOARD_SIZE], Color color);
int parse_coord(const char *s, int *x, int *y);

#endif // GAME_H
