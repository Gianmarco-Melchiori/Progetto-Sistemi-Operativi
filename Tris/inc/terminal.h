/****************************************************
* VR472400,     VR458243,       VR482054
* Gabriel Adami, Melchiori Gianmarco, Bianconi Matteo
* 4/06/2024
*****************************************************/

#ifndef _TERMINAL_HH
#define _TERMINAL_HH

#include <termios.h>    // Terminal setting

typedef struct termios termios;

extern termios oldSetting;

/**
 * @brief Salva una copia delle vecchie impostazioni
 */
void setupTerminal();

/**
 * @brief Ripristina le impostazioni del terminale
 */
void unsetTerminal();

#endif