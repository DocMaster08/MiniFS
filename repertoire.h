#ifndef REPERTOIRE_H
#define REPERTOIRE_H
#include "element.h"
#include <windows.h>

Cellule* chargerRepertoire(char path[MAX_PATH_LENGTH], int *status);
int creerElement(char path[MAX_PATH_LENGTH], WIN32_FIND_DATAA *f, Element *elem);

#endif