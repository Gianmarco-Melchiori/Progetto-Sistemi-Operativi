/****************************************************
* VR472400,     VR458243,       VR482054
* Gabriel Adami, Melchiori Gianmarco, Bianconi Matteo
* 4/06/2024
*****************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <sys/shm.h>
#include <sys/stat.h>
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>
#include <fcntl.h>
#include <stdbool.h>

#include "errExit.h"
#include "shared_memory.h"
#include "semaphore.h"
#include "playground.h"
#include "graphic.h"
#include "terminal.h"
   
/**
 * GLOBAL VARS
 */
int semWaitController; 
int semWaitMove;   
pid_t IdPlayer;
int thisPlayerNum;


/**
 * @brief Handler che viene eseguito quanto il processo chiama exit().
 *        Invia un segnale al processo Server e termina
 */
void exitHandler();

/**
 * @brief Handler del segnale SIGUSR1 (arriva dal Server).
 *        Stampa il messaggio di Vittoria / Sconfitta / Pareggio e termina il gioco.
 */
void SIGUSR1_handler();

/**
 * @brief Handler dei segnali (non quelli definiti dall'utente).
 *        Notifica il Server e termina il processo
 */
void sigQuitHandler();

/**
 * @brief Handler del segnale SIGUSR2 (arriva dal Server).
 *        Termina il processo
 */
void SIGUSR2_handler();

/**
 * @brief Handler dei segnali per il processo figlio.
 *        Termina il processo
 */
void sigHandlerChild();

/**
 * @brief Funzione di supporto per bloccare il segnale SIGUSR2.
 *        Serve per non generare errori nella terminazione del Client
 *        (invia un segnale al Server ed il Server gliene manda un altro)
 */
void blockSIGUSR2();

/**
 * @brief Imposta un file descriptor in modo che la richiesta di input non sia bloccante
 * 
 * @param fd File descriptor
 */
void setupNonBlockRead(int fd);


int main(int argc, char **argv) {
    // Controllo gli argomenti
    if(argc < 2 || argc > 3) {
        printf("Usage: <exe> <Nome utente> <Bot option (\\*)>\n");
        exit(EXIT_FAILURE);
    }

    // Mi salvo il nome dell'utente
    char *name = argv[1];

    // Controllo che il nome non sia troppo lungo per la zona di memoria condivisa
    if(strlen(name) > 15) {
        printf("Name too long (max %d characters)\n", MAX_NAME);
        exit(EXIT_FAILURE);
    }


    bool isBot = false;     // Indica se il giocatore è un bot

    // Controllo sull'opzione Bot
    if(argc == 3) {
        if(strcmp(argv[2], "*") != 0) {
            printf("Invalid Bot option\tCorrect usage: \\*\n");
            exit(EXIT_FAILURE);
        }
        else
            isBot = true;
    }

    // Implemento signal handlers per entrambi i processi (padre e figlio)
    if(signal(SIGINT, sigQuitHandler) == SIG_ERR)   errExit("Changing SIGINT handler failed");  // Ctrl + C
    if(signal(SIGHUP, sigQuitHandler) == SIG_ERR)   errExit("Changing SIGHUP handler failed");  // Quando chiude il terminale
    if(signal(SIGUSR1, SIGUSR1_handler) == SIG_ERR)   errExit("Changing SIGUSR1 handler failed");  // Quando riceve il segnale dal Server
    if(signal(SIGUSR2, SIGUSR2_handler) == SIG_ERR)   errExit("Changing SIGUSR2 handler failed");  // Quando riceve il segnale dal Server
    if(atexit(exitHandler) != 0) errExit("AtExit failed");

    char buf[256];
    if(getcwd(buf, 255) == NULL)    errExit("Getcwd failed");
    int key = ftok(buf, '#');

    // Ottengo il puntatore alla zona di memoria
    int gameId = alloc_shared_memory(key, sizeof(Data)); 
    ptr = (Data *) get_shared_memory(gameId, 0);

    // Controllo se la partita è già iniziata
    if(ptr->playerCount == 2) {
        printf("È in corso un'altra partita - Riprovare più tardi\n");
        exit(EXIT_FAILURE);
    }

    // Inizializzo l'area di memoria del campo da gioco
    getPlayground(ptr->playgroundKey);

    // Inizializzo il semaforo che permette al padre di aspettare che il controller effettui la connessione
    semWaitController = get_semaphore(IPC_PRIVATE, 1);  // Wc
    initialize_semaphore(semWaitController, 0, 0);

    // Inizializzo il semaforo che permette al controller di aspettare che venga effettuata la mossa dall'utente
    semWaitMove = get_semaphore(IPC_PRIVATE, 1);    // Wm
    initialize_semaphore(semWaitMove, 0, 0);


    // Mi salvo i set di semafori (per semplicità di scrittura)
    int semConnId = get_semaphore(ptr->semConnKey, ptr->semConnSize);
    int semPlayId = get_semaphore(ptr->semPlayKey, ptr->semPlaySize);

    // -- Connessione al Server --
    semOp(semConnId, 0, 1);     // V(Sc)
    semOp(semConnId, 1, -1);    // P(Cc)
    //salvo in memoria il nome del giocatore
    thisPlayerNum = ptr->playerNum;
    strcpy(ptr->playersName[thisPlayerNum], name);
    IdPlayer = getpid();
    ptr->playersPid[thisPlayerNum] = IdPlayer;     // Carico il PID

    ptr->isBot[thisPlayerNum] = isBot;
    
    semOp(semConnId, 2, 1);     // V(Fc)
    // -- Fine inizializzazione della connessione --


    setupTerminal();    // Salva le impostazioni per ripristinarle dopo

    // -- Inizio del gioco --
    int tempMove = -1;

    draw(ptr, thisPlayerNum); // Stampa il primo campo da gioco
    do {
        while(ptr->turn != ptr->playerNum);  // aspetta il proprio turno

        if(!isBot) {
            semOp(semPlayId, 0, -1);    // P(Sg)

            // Imposta la mossa effettuata
            do {
                tempMove = drawFinal(ptr, thisPlayerNum) - 1;
            } while(!isCellFree(tempMove));

            ptr->mossa = tempMove;

            semOp(semPlayId, 1, -1);    // P(Fg)
        }
        else {
            semOp(semPlayId, 2, -1);    // P(Bot Draw)
        }
        

        draw(ptr, thisPlayerNum);

        tempMove =-1;
    } while(1);


} 

void exitHandler() {
    unsetTerminal();

    // Draw finale per far vedere la situazione
    draw(ptr, thisPlayerNum);

    // Elimino gli IPC usati
    remove_semaphore(semWaitController);
    remove_semaphore(semWaitMove);

    // Ottengo il semaforo e sveglio il server
    int semCloseId = get_semaphore(ptr->semCloseKey, ptr->semCloseSize);
    semOp(semCloseId, 0, 1);
}

void SIGUSR1_handler() {
    // Blocco il segnale SIGUSR2 e invio un messaggio al Server
    blockSIGUSR2();

    exit(EXIT_SUCCESS);
}

void sigQuitHandler() {
    // Invio un segnale al Server dire che un Client si è disconnesso
    blockSIGUSR2();

    
    ptr->playerQuitNum = thisPlayerNum;


    kill(ptr->serverPid, SIGUSR2);

    exit(EXIT_FAILURE);
}

void SIGUSR2_handler() {
    exit(EXIT_FAILURE);
}

void sigHandlerChild() {
    exit(EXIT_FAILURE);
}

void blockSIGUSR2() {
    sigset_t blockedS2Set;
    if(sigaddset(&blockedS2Set, SIGUSR2) == -1) errExit("SigAddSet failed");
    if(sigprocmask(SIG_SETMASK, &blockedS2Set, NULL) == -1) errExit("SigProcMask failed");
}


