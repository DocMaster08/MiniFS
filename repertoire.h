#ifndef REPERTOIRE_H
#define REPERTOIRE_H
#include "element.h"
#include <windows.h>

int afficherRepertoire(char path[MAX_PATH_LENGTH]);
int creerElement(char path[MAX_PATH_LENGTH], WIN32_FIND_DATAA *f, Element *elem);

#endif