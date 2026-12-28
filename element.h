#ifndef ELEMENT_H
#define ELEMENT_H

#define MAX_FILENAME_LENGTH 254
#define MAX_PATH_LENGTH 1022

typedef struct {
  char nom[MAX_FILENAME_LENGTH + 1];
  char chemin[MAX_PATH_LENGTH + 1];
  char type;
  long long taille;
} Element;

typedef struct Cel {
  Element element;
  struct Cel *suiv;
} Cellule;

#endif