#include "element.h"
#include <stdio.h>
#include <stdlib.h>

Cellule *creerCellule(Element elem) {
  Cellule *L = malloc(sizeof(Cellule));
  if (!L)
    return NULL;
  L->element = elem;
  L->suiv = NULL;
  return L;
}

Cellule *insererDebut(Cellule *L, Element elem) {
  Cellule *p = creerCellule(elem);
  if (p == NULL)
    return L;
  p->suiv = L;
  L = p;
  return L;
}

Cellule *insererFin(Cellule *L, Element elem) {
  Cellule *c = L, *p = creerCellule(elem);
  if (p == NULL)
    return L;
  if (L == NULL)
    return p;
  while (c->suiv != NULL) {
    c = c->suiv;
  }

  c->suiv = p;
  return L;
}

void afficherListe(Cellule *L) {
  while (L != NULL) {
    printf("nom:%s chemin:%s type:%c ", L->element.nom, L->element.chemin,
           L->element.type);
    if (L->element.type == 'F') {
      printf("size:%lld B\n", L->element.taille);
    } else {
      printf("size: --\n");
    }
    L = L->suiv;
  }
}

int compterElements(Cellule *L, char type) {
  int ce = 0;
  while (L != NULL) {
    if (L->element.type == type)
      ce++;
    L = L->suiv;
  }
  return ce;
}

long long tailleTotale(Cellule *L) {
  long long tt = 0;
  while (L != NULL) {
    if (L->element.type == 'F') tt += L->element.taille;
    L = L->suiv;
  }
  return tt;
}

Cellule* libererListe(Cellule *L){
  Cellule *p=L;
  if (L == NULL) return NULL;
  while (p->suiv != NULL){
    p=p->suiv;
    free(L);
    L=p;
  }
  free(p);
  return NULL;
}