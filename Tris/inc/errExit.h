/****************************************************
* VR472400,     VR458243,       VR482054
* Gabriel Adami, Melchiori Gianmarco, Bianconi Matteo
* 4/06/2024
*****************************************************/

#ifndef _ERREXIT_HH
#define _ERREXIT_HH

/**
 * @brief Funzione di supporto per stampare il messaggio d'errore dell'ultima system call che ha fallito
 * 
 * @param msg Messaggio da scrivere prima del messaggio di errore
 * 
 * Termina il processo chiamante
 */
void errExit(const char *msg);

#endif