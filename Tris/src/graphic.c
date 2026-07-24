/****************************************************
* VR472400,     VR458243,       VR482054
* Gabriel Adami, Melchiori Gianmarco, Bianconi Matteo
* 4/06/2024
*****************************************************/

#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <signal.h>
#include <errno.h>
#include <stdlib.h>
#include <termios.h>
#include <time.h>
#include <math.h>

#include "playground.h"
#include "graphic.h"
#include "shared_memory.h"

//variabili globali
int el_time;
char buf[255];
int count_inputs;
int input_length;

int drawFinal(Data *ptr, int playerNum){
    count_inputs = 0;   // Per gotoxy
    input_length = 0;

    setup_non_block_read();
    
    int mossa = -1; // mossa del giocatore

    draw(ptr, playerNum);

    printf("\nIl tuo simbolo e' %c\n", ptr->playersSymbol[playerNum]);
    
    if(ptr->timeMove == 0)
        printf("\n\n");
    else
        printf("\nTempo rimasto: %d\n", (int) ceil(ptr->timer));
    printf("Inserisci mossa: ");

    fflush(stdout);

    // Se non c'è timeout
    if(ptr->timeMove == 0) {
        do {
            read_char_by_char(&mossa);
        } while(mossa < 0);

        return mossa;
    }

    // Se c'è timeout
    el_time = ptr->timeMove;
    do {

        // Timer per mossa e ciclo
        if(el_time - (int) ceil(ptr->timer) >= 1) {
            el_time--;
            drawTime();
        }
        
        read_char_by_char(&mossa);

        if(mossa >= 0)  // se c'è un input termina
            break;

    } while(el_time > 0);

    return mossa;
}

void drawTime() {
    gotoxy(16, PL_SIZE * 2 - 1 + 2 + 2);
    printf("%d ", el_time);
    gotoxy(18 + count_inputs, PL_SIZE * 2 - 1 + 2 + 3);
    fflush(stdout);
}

void draw(Data *ptr, int playerNum) {
    fflush(stdout);
    clear();
    for(int i = 0; i < PL_SIZE; i++){
        for (int j = 0; j < PL_SIZE; j++){
            printf(" %c ", ptr_pg[PL_SIZE*i + j]);
            if(j < PL_SIZE - 1)
                printf("|");
        }
        printf("\n");
        if(i < PL_SIZE - 1){
            for(int j = 0; j < PL_SIZE; j++) {
                for(int k = 0; k < 3; k++)
                    printf("-");
                if(j < PL_SIZE - 1)
                    printf("+");
            }
            printf("\n");
        }
    }
    
    switch (ptr->status[playerNum])
    {
    case PlayingActive:
        break;
    case PlayingWaiting:
        printf("\nIn attesa della mossa dell'avversario\n");
        break;
    case Waiting:
        printf("\nIn attesa di un altro giocatore...\n");
        break;
    case Win:
        printf("\nHai vinto!\n");
        break;
    case Lose:
        printf("\nHai perso!\n");
        break;
    case Draw:
        printf("\nHai pareggiato\n");
        break;
    case TimeoutWin:
        printf("\nHai vinto per tempo!\n");
        break;
    case TimeoutLose:
        printf("\nHai perso per tempo!\n");
        break;
    case ForfeitWin:
        printf("\nHai vinto per forfeit!\n"); // non stampa mai perché il giocatore quitta
        break;
    case ServerDisconnected:
        printf("\nSei stato disconnesso dalla partita\n");
        break;
    default:
        break;
    }

    fflush(stdout);
}

void read_char_by_char(int *mossa) {
    while (kbhit()) {
        char ch = getchar();

        if (ch >= '0' && ch <= '9') {
            buf[input_length++] = ch;
            buf[input_length] = '\0'; // Termina stringa con \0
            printf("%c", ch);
            fflush(stdout);
            count_inputs++; // aumenta per gotoxy
        }
        else if (ch == '\n' || ch == '\r') {
            *mossa = atoi(buf); // Converti a intero
            break;
        }
        else if (ch == 127 || ch == '\b' || ch == '\x7f') { // Per eliminare un carattere
            if (input_length > 0) {
                input_length--;
                buf[input_length] = '\0'; // Termina stringa con \0

                // Porta cursore indietro, scrivi spazio e riporta indietro cursore
                printf("\b \b");
                fflush(stdout);
                count_inputs--; // decrementa per gotoxy
            }
        }
    }
}

void setup_non_block_read() {
    
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
}

int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

