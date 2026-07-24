/****************************************************
* VR472400,     VR458243,       VR482054
* Gabriel Adami, Melchiori Gianmarco, Bianconi Matteo
* 4/06/2024
*****************************************************/

#include <stdbool.h>

#ifndef _PLAYGROUND_H
#define _PLAYGROUND_H

/**
 * DEFINE grandezza campo di gioco
 */

#define PL_SIZE 3

/**
 * GLOBAL VARS
*/
extern char *ptr_pg;

/**
 * @brief Crea un campo da gioco e lo inizializza
 * 
 * @param shmKey Puntatore alla Key di partenza 
 * @return Id della zona di memoria condivisa
 */
int buildPlayground(key_t *shmKey);

/**
 * @brief Dato in input un ID di una zona di memoria condivisa, imposta il puntatore del Playground su di essa
 * 
 * @param shmKey Zona di memoria condivisa
 */
void getPlayground(key_t shmKey);

/**
 * @brief Free sul puntatore del Playground
 */
void freePlayground();

/**
 * @brief Rimuove la zona di memoria condivisa del Playground
 * 
 * @param shmId Id della zona di memoria del Playground
 */
void deletePlayground(int shmId);

/**
 * @brief Inizializza array Playground 
 */
void initPlayground();

/**
 * @brief Indica se il campo da gioco è pieno di simboli
 * 
 * @return true se il campo da gioco è pieno, false altrimenti
 */
bool playgroundIsFull();

/**
 * @brief Effettua la mossa di un giocatore in una determinata cella, se libera 
 * 
 * @param x posizione scelta dal giocatore
 * @param player Giocatore
 * @return cella dove è stato messo il gettone, oppure -1 in caso di errore
 */
int makeMove(int x, char player_symbol);


/**
 * @brief Controlla se un giocatore ha vinto o pareggiato (se il campo è pieno)
 * 
 * @param x cella del gettone
 * @return 1 se il giocatore ha vinto, -1 se ha pareggiato, 0 se non succede niente
 */
int checkVictory(int x);

/**
 * @brief Ritorna il valore del simbolo presente in una cella del campo da gioco
 * 
 * @param x cella selezionata
 * @return \0 se la cella non è all'interno del campo da gioco, se nella cella è inserito il simbolo di un giocatore ritorna il valore della cella
 */
char getPlaygroundCell(int x);

/**
 * @brief Funzione di controllo per vedere se la cella selezionata è libera
 * 
 * @param x cella selezionata
 * @return True se è libera false altrimenti
 */
bool isCellFree(int x);

#endif