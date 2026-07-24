/****************************************************
* VR472400,     VR458243,       VR482054
* Gabriel Adami, Melchiori Gianmarco, Bianconi Matteo
* 4/06/2024
*****************************************************/

#include <stdio.h>
#include <errno.h>
#include <stdlib.h>

#include "errExit.h"

void errExit(const char *msg) {
    perror(msg);
    exit(1);
}