#ifndef ELEMENT_H
#define ELEMENT_H

#define MAX_FILENAME_LENGTH 256
#define MAX_PATH_LENGTH 1024

typedef struct {
  char nom[MAX_FILENAME_LENGTH];
  char chemin[MAX_PATH_LENGTH];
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
void afficherListe(const Cellule *L);
int compterElements(const Cellule *L, char type);
long long tailleTotale(const Cellule *L);
Cellule *libererListe(Cellule *L);

#endif
