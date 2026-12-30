#ifndef REPERTOIRE_H
#define REPERTOIRE_H

#include "element.h"

Cellule *chargerRepertoire(char *chemin, int *status);
int nomValide(char *nom);
int creerFichier(char *chemin);
int creerDossier(char *chemin);
int supprimerDossier(char *chemin);
int fichierOrdinaire(char *chemin);

#endif
