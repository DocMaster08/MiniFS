#ifndef TERMINAL_H
#define TERMINAL_H

#include "element.h"
#define MAX_COMMAND_LENGTH 2048
#define MAX_ARGS 10

typedef struct {
    int argc;
    char *argv[MAX_ARGS];
} Commande;

int lancerTerminal();

typedef struct {
  char chemin[MAX_PATH_LENGTH];
  Cellule *liste;
} Contexte;

#endif