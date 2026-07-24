/****************************************************
* VR472400,     VR458243,       VR482054
* Gabriel Adami, Melchiori Gianmarco, Bianconi Matteo
* 4/06/2024
*****************************************************/

#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <signal.h>

#include "errExit.h"
#include "playground.h"
#include "shared_memory.h"

/**
 * @brief Algoritmo di scelta della cella migliore
 *
 * @return cella pesata
 */
int minimax(int *board, int player);

/**
 * @brief prende la miglior mossa
 *
 * @return scelta della miglior cella
 */
int computerMove(int *board);

/**
 * @brief funzione di supporto per il controllo della vittoria lato client(bot)
 *
 * @return stato vittoria/sconfitta
 */
int win(int *board);


void exitHandler();

void sigSegHandler();

int main(int argc, char *argv[]) {
    // Controllo sugli argomenti
    if(argc != 1) {
        printf("Usage: <exe>\n");
        fflush(stdout);
        exit(EXIT_FAILURE);
    }

    if(signal(SIGSEGV, sigSegHandler) == SIG_ERR) errExit("Changing SIGSEGV handler failed");

    // Mi salvo le zone di memoria
    char buf[256];
    if(getcwd(buf, 255) == NULL)    errExit("Getcwd failed");
    int key = ftok(buf, '#');

    int shmId = alloc_shared_memory(key, sizeof(Data));
    ptr = (Data *) get_shared_memory(shmId, 0);

    int shmPlaygroundId = alloc_shared_memory(ptr->playgroundKey, sizeof(char));
    char *bot_ptr_pg = (char *) get_shared_memory(shmPlaygroundId, 0);

    // Cambio l'exit handler
    if(atexit(exitHandler) == -1)   errExit("AtExit failed");

    //creazione del campo da gioco a interi
    int playBot[PL_SIZE*PL_SIZE];
    //ricopio il vettore del playground
    char botSymbol = ptr->playersSymbol[ptr->turn];
    char otherSymbol = ptr->playersSymbol[!ptr->turn];

    //conversione da char a intero Player a 1 ; -1 l'altro; 0 se vuoto
    for(int i = 0; i < PL_SIZE*PL_SIZE; i++) {
        if (bot_ptr_pg[i] == botSymbol)
            playBot[i] = 1;
        else if (bot_ptr_pg[i] == otherSymbol)
            playBot[i] = -1;
        else
            playBot[i] = 0;
    }
    
    ptr->mossa = computerMove(playBot);

    exit(EXIT_SUCCESS);
}

void sigSegHandler(){
    exit(EXIT_SUCCESS);
}

void exitHandler() {
    // Attendo un certo tempo per renderlo più realistico
    sleep(2);
}


int win(int *board) {
    //determines if a player has won, returns 0 otherwise.
    unsigned wins[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
    int i;
    for(i = 0; i < PL_SIZE*PL_SIZE - 1; ++i) {
        if(board[wins[i][0]] != 0 &&
           board[wins[i][0]] == board[wins[i][1]] &&
           board[wins[i][0]] == board[wins[i][2]])
            return board[wins[i][2]];
    }
    return 0;
}

int minimax(int *board, int player) {
    //How is the position like for player (their turn) on board?
    int winner = win(board);
    if(winner != 0) return winner*player;

    int move = -1;
    int score = -2;//Losing moves are preferred to no move
    int i;
    for(i = 0; i < 9; ++i) {//For all moves,
        if(board[i] == 0) {//If legal,
            board[i] = player;//Try the move
            int thisScore = -minimax(board, player*-1);
            if(thisScore > score) {
                score = thisScore;
                move = i;
            }//Pick the one that's worst for the opponent
            board[i] = 0;//Reset board after try
        }
    }
    if(move == -1) return 0;
    return score;
}

int computerMove(int *board) {
    int move = -1;
    int score = -2;
    int i;
    for(i = 0; i < PL_SIZE*PL_SIZE; ++i) {
        if(board[i] == 0) {
            board[i] = 1;
            int tempScore = -minimax(board, -1);
            board[i] = 0;
            if(tempScore > score) {
                score = tempScore;
                move = i;
            }
        }
    }
    //returns a score based on minimax tree at a given node.
    return move;
}
