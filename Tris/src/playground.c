/****************************************************
* VR472400,     VR458243,       VR482054
* Gabriel Adami, Melchiori Gianmarco, Bianconi Matteo
* 4/06/2024
*****************************************************/

#include <sys/shm.h>
#include <stdbool.h>

#include "shared_memory.h"
#include "playground.h"

char *ptr_pg;

//crea la zona di memoria
int buildPlayground(key_t *shmKey) {
    int shmId = alloc_new_shared_memory_findKey(shmKey, sizeof(char) * PL_SIZE * PL_SIZE);
    ptr->playgroundKey = *shmKey;
    ptr_pg = (char *) get_shared_memory(shmId, 0);
    initPlayground();
    return shmId;
}
//per il client per predere id 
void getPlayground(key_t shmKey) {
    int shmId = alloc_shared_memory(shmKey, sizeof(char) * PL_SIZE* PL_SIZE);
    ptr_pg = (char *) get_shared_memory(shmId, 0);
}

void freePlayground() {

    free_shared_memory(ptr_pg);
}

void deletePlayground(int shmId) {

    remove_shared_memory(shmId);
}

void initPlayground() {
    // Init ptr_pg
    for (int i = 0; i < PL_SIZE * PL_SIZE; i++) {
        ptr_pg[i] = ' ';
    }
}


bool playgroundIsFull() {
    for (int i = 0; i < PL_SIZE * PL_SIZE; i++) {
        // Se c'è un spazio libero ritorna 0
        if (ptr_pg[i] == ' ') return false;
    }
    return true;
}

int makeMove(int x, char player_symbol) {
    if (ptr_pg[x] == ' ') {
        ptr_pg[x] = player_symbol;
        return 1;
    }

    return -1;
}

int checkVictory(int x) {
    int player = getPlaygroundCell(x);
    if(player == ' ')  return 0;

    // Controllo della riga
    for(int i = 0; i < PL_SIZE; i++) {
        for(int j = 0; j < PL_SIZE; j++) {
            if(getPlaygroundCell(PL_SIZE*i+j) != player)
                break;
            if(j == PL_SIZE - 1)
                return 1;
        }
    }

    // Controllo della colonna
    for(int j = 0; j < PL_SIZE; j++) {
        for(int i = 0; i < PL_SIZE; i++) {
            if(getPlaygroundCell(PL_SIZE*i+j) != player)
                break;
            if(i == PL_SIZE - 1)
                return 1;
        }
    }

    // Controllo della diagonale principale
    for(int i = 0, j = 0; i < PL_SIZE; i++ ,j++) {
        if(getPlaygroundCell(PL_SIZE*i+j) != player)
            break;
        if(i == PL_SIZE - 1)
            return 1;
        
    }

    // Controllo della diagonale secondaria
    for(int i = 0, j = PL_SIZE - 1; i < PL_SIZE; i++ ,j--) {
        if(getPlaygroundCell(PL_SIZE*i+j) != player)
            break;
        if(i == PL_SIZE - 1)
            return 1;
    }

    // Se non ha vinto, controlla se è pieno il campo
    if(playgroundIsFull()) 
        return -1;


    // Altrimenti non cè nessun evento e si continua
    return 0;
}

char getPlaygroundCell(int x) {
    // Controllo se siamo all'interno del campo
    if(x < 0 || x >= PL_SIZE*PL_SIZE)
        return '\0';
    // Ritorna il valore nella cella
    return ptr_pg[x];
}

bool isCellFree(int x) {
    return getPlaygroundCell(x) == ' ';
}
