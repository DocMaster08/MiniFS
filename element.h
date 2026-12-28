#ifndef ELEMENT_H
#define ELEMENT_H

#define MAX_FILENAME_LENGTH 255
#define MAX_PATH_LENGTH 1023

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

Cellule *creerCellule(Element elem);
Cellule *insererDebut(Cellule *L, Element elem);
Cellule *insererFin(Cellule *L, Element elem);
void afficherListe(Cellule *L);
int compterElements(Cellule *L, char type);
long long tailleTotale(Cellule *L);
Cellule* libererListe(Cellule *L);

#endif