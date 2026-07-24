/****************************************************
* VR472400,     VR458243,       VR482054
* Gabriel Adami, Melchiori Gianmarco, Bianconi Matteo
* 4/06/2024
*****************************************************/

#ifndef _GRAPHIC_HH
#define _GRAPHIC_HH

#define clear() write(STDOUT_FILENO, "\033c", strlen("\033c"))
#define gotoxy(x,y) printf("\033[%d;%dH", (y), (x))

/**
 * @brief Funzione che cambia una porzione della stampa dedicato al timer
 *
*/
void drawTime();

/**
 * @brief Funzione di stampa della matrice di gioco
 *
*/
void draw();

/**
 * @brief funzione di controllo pressione tasto
 * 
 * @return ritorna 1 se viene premuto, 0 altrimenti 
*/
int kbhit();

/**
 * @brief Imposta input NON bloccante
*/
void setup_non_block_read();

/**
 * @brief legge e salva il carattere
*/
void read_char_by_char();

/**
 * @brief Funzione di stampa totale (Matrice di gioco, simbolo, tempo rimasto, inserire la mossa)
 * 
 * @return mossa inserita dal player
*/
int drawFinal();

#endif