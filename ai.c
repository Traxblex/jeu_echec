#include <stdlib.h>
#include <time.h>
#include "game.h"

void ai_move_random(Piece board[BOARD_SIZE][BOARD_SIZE], Color ai_color){
    Move moves[1024];
    int n = generate_moves(board, ai_color, moves, 1024);
    if(n<=0) return;
    srand((unsigned)time(NULL));
    int idx = rand() % n;
    apply_move(board, moves[idx]);
}

// expose prototype

