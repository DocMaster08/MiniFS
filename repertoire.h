#ifndef REPERTOIRE_H
#define REPERTOIRE_H

#include "element.h"

// status vaut 1 en cas de succès (même si la liste est vide), -1 en cas d'erreur.
Cellule *chargerRepertoire(const char *chemin, int *status);

#endif
