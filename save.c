#include <stdio.h>
#include <stdlib.h>
#include "game.h"

void save_game(Piece board[BOARD_SIZE][BOARD_SIZE], Color to_move, const char *filename){
    FILE *f = fopen(filename, "w");
    if(!f) { perror("save"); return; }
    fprintf(f, "%d\n", (int)to_move);
    for(int y=0;y<BOARD_SIZE;y++){
        for(int x=0;x<BOARD_SIZE;x++){
            Piece p = board[y][x];
            fprintf(f, "%d,%d ", (int)p.type, (int)p.color);
        }
        fprintf(f, "\n");
    }
    fclose(f);
}

int load_game(Piece board[BOARD_SIZE][BOARD_SIZE], Color *to_move, const char *filename){
    FILE *f = fopen(filename, "r");
    if(!f) return 0;
    int tm; if(fscanf(f, "%d", &tm)!=1){ fclose(f); return 0; }
    *to_move = (tm==1?WHITE:BLACK);
    for(int y=0;y<BOARD_SIZE;y++){
        for(int x=0;x<BOARD_SIZE;x++){
            int t,c; if(fscanf(f, "%d,%d", &t, &c)!=2){ fclose(f); return 0; }
            board[y][x].type = (PieceType)t; board[y][x].color = (Color)c;
        }
    }
    fclose(f); return 1;
}
