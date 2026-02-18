#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "game.h"

extern void ai_move_random(Piece board[BOARD_SIZE][BOARD_SIZE], Color ai_color);
void save_game(Piece board[BOARD_SIZE][BOARD_SIZE], Color to_move, const char *filename);
int load_game(Piece board[BOARD_SIZE][BOARD_SIZE], Color *to_move, const char *filename);

int main(){
    Piece board[BOARD_SIZE][BOARD_SIZE];
    init_board(board);
    Color to_move = WHITE;
    char line[128];

    printf("Jeu d'echecs minimal (Tour, Reine, Fou, Cheval)\n");
    printf("Options:\n1 - Deux joueurs\n2 - Joueur vs Ordi\n3 - Charger une partie\nChoix: ");
    int choice = 1; if(!fgets(line,sizeof(line),stdin)) return 0; choice = atoi(line);
    int vs_ai = 0;
    if(choice==2) vs_ai = 1;
    if(choice==3){
        printf("Fichier a charger: ");
        if(fgets(line,sizeof(line),stdin)){
            line[strcspn(line,"\r\n")] = 0;
            if(load_game(board, &to_move, line)) printf("Partie chargee.\n"); else printf("Echec chargement.\n");
        }
    }

    while(1){
        print_board(board);
        if(count_pieces(board, WHITE)==0){ printf("Noir gagne\n"); break; }
        if(count_pieces(board, BLACK)==0){ printf("Blanc gagne\n"); break; }
        if(vs_ai && to_move==BLACK){
            printf("Ordi joue...\n");
            ai_move_random(board, BLACK);
            to_move = WHITE; continue;
        }
        printf("Joueur %s, entrez un coup (ex: a1b3) ou 'save nomfichier' ou 'quit': ", to_move==WHITE?"Blanc":"Noir");
        if(!fgets(line,sizeof(line),stdin)) break;
        line[strcspn(line,"\r\n")] = 0;
        if(strncmp(line,"quit",4)==0) break;
        if(strncmp(line,"save ",5)==0){
            char *fname = line+5; save_game(board, to_move, fname); printf("Sauvegarde ecrite.\n"); continue;
        }
        if(strlen(line)>=4){
            int sx,sy,dx,dy;
            char ssrc[3]={line[0],line[1],0}; char sdst[3]={line[2],line[3],0};
            if(!parse_coord(ssrc,&sx,&sy) || !parse_coord(sdst,&dx,&dy)){ printf("Coordonnees invalides.\n"); continue; }
            // coordinates parsed a1 -> x=0,y=0 ; board uses [y][x]
            Move m = { sx, sy, dx, dy };
            Piece p = board[sy][sx];
            if(p.type==EMPTY || p.color!=to_move){ printf("Piece invalide selectionnee.\n"); continue; }
            // check legality by generating moves and searching
            Move moves[1024]; int n = generate_moves(board, to_move, moves, 1024);
            int ok = 0;
            for(int i=0;i<n;i++) if(moves[i].sx==m.sx && moves[i].sy==m.sy && moves[i].dx==m.dx && moves[i].dy==m.dy) { ok=1; break; }
            if(!ok){ printf("Coup illegal.\n"); continue; }
            apply_move(board, m);
            to_move = (to_move==WHITE?BLACK:WHITE);
        }
    }
    return 0;
}
