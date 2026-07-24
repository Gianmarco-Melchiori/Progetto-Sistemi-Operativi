/****************************************************
* VR472400,     VR458243,       VR482054
* Gabriel Adami, Melchiori Gianmarco, Bianconi Matteo
* 4/06/2024
*****************************************************/

#include <unistd.h>

#include "terminal.h"

/**
 * GLOBAL VARS
 */
termios oldSetting;

void setupTerminal() {
    termios setting;

    // Save the current setting of the terminal
    tcgetattr(STDIN_FILENO, &setting);

    // Save old setting
    oldSetting = setting;
}

void unsetTerminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &oldSetting);
}