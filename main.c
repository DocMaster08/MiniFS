#include "element.c"
#include "element.h"
#include <stdio.h>
#include <string.h>

int main() {
  Cellule *L = NULL;
  Element e1, e2, e3;
  strncpy(e1.nom, "cours.txt", MAX_FILENAME_LENGTH);
  e1.type = 'F';
  e1.taille = 5;
  strncpy(e2.nom, "vide.txt", MAX_FILENAME_LENGTH);
  e2.type = 'F';
  e2.taille = 0;
  strncpy(e3.nom, "doc", MAX_FILENAME_LENGTH);
  e3.type = 'D';
  e3.taille = 0;

  printf("count files:%d count dir:%d total taille:%llu B\n", compterElements(L, 'F'), compterElements(L, 'D'), tailleTotale(L));
  afficherListe(L);
  L = libererListe(L);

  L = insererDebut(L, e1);
  L = insererFin(L, e2);
  L = insererDebut(L, e3);

  printf("count files:%d count dir:%d total taille:%llu B\n", compterElements(L, 'F'), compterElements(L, 'D'), tailleTotale(L));
  afficherListe(L);
  L = libererListe(L);
  
  return 0;
}