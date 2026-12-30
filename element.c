#include "element.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
  return p;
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
  printf("%-30s %-12s %19s\n", "Nom", "Type", "Octets");
  while (L != NULL) {
    Element *elem = &L->element;
    if (elem->type == 'F')
      printf("%-30s %-12s %19lld\n", elem->nom, "Fichier", elem->taille);
    else
      printf("%-30s %-12s %19s\n", elem->nom, "Dossier", "-");
    L = L->suiv;
  }
}

int compterElements(Cellule *L, char type) {
  int compteur = 0;
  while (L != NULL) {
    if (L->element.type == type)
      compteur++;
    L = L->suiv;
  }
  return compteur;
}

long long tailleTotale(Cellule *L) {
  long long total = 0;
  while (L != NULL) {
    if (L->element.type == 'F') {
      long long taille = L->element.taille;
      if (taille < 0 || taille > LLONG_MAX - total)
        return -1;
      total += taille;
    }
    L = L->suiv;
  }
  return total;
}

Cellule *libererListe(Cellule *L) {
  while (L != NULL) {
    Cellule *suivant = L->suiv;
    free(L);
    L = suivant;
  }
  return NULL;
}

Element *chercherElement(Cellule *L, char *nom) {
  while (L != NULL) {
    if (strcmp(L->element.nom, nom) == 0)
      return &L->element;

    L = L->suiv;
  }

  return NULL;
}

int avant(Element *a, Element *b, char mode) {
  if (mode == 'T') {
    if (a->type != b->type)
      return a->type == 'F';

    if (a->type == 'F' && a->taille != b->taille)
      return a->taille > b->taille;
  }

  return strcmp(a->nom, b->nom) < 0;
}

Cellule *trierListe(Cellule *L, char mode) {
  Cellule *triee = NULL;

  while (L != NULL) {
    Cellule *p = L;
    L = L->suiv;

    if (triee == NULL ||
        avant(&p->element, &triee->element, mode)) {
      p->suiv = triee;
      triee = p;
    } else {
      Cellule *q = triee;

      while (q->suiv != NULL &&
             !avant(&p->element, &q->suiv->element, mode)) {
        q = q->suiv;
      }

      p->suiv = q->suiv;
      q->suiv = p;
    }
  }

  return triee;
}