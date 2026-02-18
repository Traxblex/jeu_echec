#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"

static inline bool in_bounds(int x, int y) { return x>=0 && x<BOARD_SIZE && y>=0 && y<BOARD_SIZE; }

void init_board(Piece board[BOARD_SIZE][BOARD_SIZE]){
    // empty
    for(int y=0;y<BOARD_SIZE;y++) for(int x=0;x<BOARD_SIZE;x++) board[y][x].type = EMPTY, board[y][x].color = NONE;
    // Setup: first rank white, last rank black
    PieceType order[8] = { ROOK, KNIGHT, BISHOP, QUEEN, ROOK, KNIGHT, BISHOP, QUEEN };
    for(int x=0;x<8;x++){
        board[0][x].type = order[x]; board[0][x].color = WHITE;
        board[7][x].type = order[x]; board[7][x].color = BLACK;
    }
}

void print_board(Piece board[BOARD_SIZE][BOARD_SIZE]){
    printf("  a b c d e f g h\n");
    for(int y=BOARD_SIZE-1;y>=0;y--){
        printf("%d ", y+1);
        for(int x=0;x<BOARD_SIZE;x++){
            Piece p = board[y][x];
            char ch = '.';
            if(p.type!=EMPTY){
                switch(p.type){
                    case ROOK: ch='r'; break;
                    case QUEEN: ch='q'; break;
                    case BISHOP: ch='b'; break;
                    case KNIGHT: ch='n'; break;
                    default: ch='?';
                }
                if(p.color==WHITE) ch = (char)toupper(ch);
            }
            printf("%c ", ch);
        }
        printf("%d\n", y+1);
    }
    printf("  a b c d e f g h\n");
}

int parse_coord(const char *s, int *x, int *y){
    if(!s || strlen(s) < 2) return 0;
    char file = s[0]; char rank = s[1];
    if(file<'a' || file>'h') return 0;
    if(rank<'1' || rank>'8') return 0;
    *x = file - 'a'; *y = rank - '1';
    return 1;
}

static void add_move_if_valid(Piece board[BOARD_SIZE][BOARD_SIZE], int sx,int sy,int dx,int dy, Color color, Move moves[], int *count, int max_moves){
    if(!in_bounds(dx,dy)) return;
    Piece dst = board[dy][dx];
    if(dst.color == color) return;
    if(*count < max_moves){ moves[*count].sx=sx; moves[*count].sy=sy; moves[*count].dx=dx; moves[*count].dy=dy; }
    (*count)++;
}

int generate_moves(Piece board[BOARD_SIZE][BOARD_SIZE], Color color, Move moves[], int max_moves){
    int count = 0;
    for(int y=0;y<BOARD_SIZE;y++) for(int x=0;x<BOARD_SIZE;x++){
        Piece p = board[y][x];
        if(p.type==EMPTY || p.color!=color) continue;
        if(p.type==KNIGHT){
            int d[8][2] = {{1,2},{2,1},{-1,2},{-2,1},{1,-2},{2,-1},{-1,-2},{-2,-1}};
            for(int i=0;i<8;i++) add_move_if_valid(board,x,y,x+d[i][0],y+d[i][1],color,moves,&count,max_moves);
        } else {
            int dirs[8][2]; int nd=0;
            if(p.type==ROOK || p.type==QUEEN){ dirs[nd][0]=1; dirs[nd][1]=0; nd++; dirs[nd][0]=-1; dirs[nd][1]=0; nd++; dirs[nd][0]=0; dirs[nd][1]=1; nd++; dirs[nd][0]=0; dirs[nd][1]=-1; nd++; }
            if(p.type==BISHOP || p.type==QUEEN){ dirs[nd][0]=1; dirs[nd][1]=1; nd++; dirs[nd][0]=-1; dirs[nd][1]=1; nd++; dirs[nd][0]=1; dirs[nd][1]=-1; nd++; dirs[nd][0]=-1; dirs[nd][1]=-1; nd++; }
            for(int i=0;i<nd;i++){
                int dx = dirs[i][0], dy = dirs[i][1];
                int tx = x+dx, ty = y+dy;
                while(in_bounds(tx,ty)){
                    add_move_if_valid(board,x,y,tx,ty,color,moves,&count,max_moves);
                    if(board[ty][tx].type != EMPTY) break; // blocked
                    tx += dx; ty += dy;
                }
            }
        }
    }
    return count;
}

int apply_move(Piece board[BOARD_SIZE][BOARD_SIZE], Move m){
    if(!in_bounds(m.sx,m.sy) || !in_bounds(m.dx,m.dy)) return 0;
    Piece p = board[m.sy][m.sx];
    board[m.dy][m.dx] = p;
    board[m.sy][m.sx].type = EMPTY; board[m.sy][m.sx].color = NONE;
    return 1;
}

int count_pieces(Piece board[BOARD_SIZE][BOARD_SIZE], Color color){
    int c=0; for(int y=0;y<BOARD_SIZE;y++) for(int x=0;x<BOARD_SIZE;x++) if(board[y][x].type!=EMPTY && board[y][x].color==color) c++; return c;
}
