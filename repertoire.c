#include "repertoire.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

void afficherErreur(DWORD erreur) {
  switch (erreur) {
  case ERROR_PATH_NOT_FOUND:
    fprintf(stderr, "Chemin introuvable.\n");
    break;
  case ERROR_ACCESS_DENIED:
    fprintf(stderr, "Acces refuse.\n");
    break;
  default:
    fprintf(stderr, "Erreur Windows %lu.\n", erreur);
  }
}

int texteValide(int longueur, size_t capacite) {
  if (longueur < 0 || (size_t)longueur >= capacite) {
    fprintf(stderr, "Texte trop long ou erreur de formatage.\n");
    return 0;
  }
  return 1;
}

int creerElement(const char *chemin, const WIN32_FIND_DATAA *f, Element *elem) {
  if (strcmp(f->cFileName, ".") == 0 || strcmp(f->cFileName, "..") == 0)
    return 0;
  if (f->dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)
    return 0;

  int n = snprintf(elem->nom, sizeof elem->nom, "%s", f->cFileName);
  if (!texteValide(n, sizeof elem->nom))
    return -1;

  n = snprintf(elem->chemin, sizeof elem->chemin, "%s\\%s", chemin, elem->nom);
  if (!texteValide(n, sizeof elem->chemin))
    return -1;

  if (f->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
    elem->type = 'D';
    elem->taille = 0;
  } else {
    unsigned long long taille = ((unsigned long long)f->nFileSizeHigh << 32)
                                | f->nFileSizeLow;
    if (taille > LLONG_MAX) {
      fprintf(stderr, "Taille hors limites : %s\n", elem->nom);
      return -1;
    }
    elem->type = 'F';
    elem->taille = (long long)taille;
  }
  return 1;
}

Cellule *chargerRepertoire(const char *chemin, int *status) {
  *status = -1;
  char motif[MAX_PATH_LENGTH + 2];
  int n = snprintf(motif, sizeof motif, "%s\\*", chemin);
  if (!texteValide(n, sizeof motif))
    return NULL;

  WIN32_FIND_DATAA f;
  HANDLE recherche = FindFirstFileA(motif, &f);
  if (recherche == INVALID_HANDLE_VALUE) {
    DWORD erreur = GetLastError();
    if (erreur == ERROR_FILE_NOT_FOUND)
      *status = 1;
    else
      afficherErreur(erreur);
    return NULL;
  }

  Cellule *liste = NULL;
  while (1) {
    Element elem;
    int resultat = creerElement(chemin, &f, &elem);
    if (resultat < 0)
      break;
    if (resultat == 1) {
      Cellule *nouvelleTete = insererDebut(liste, elem);
      if (nouvelleTete == liste) {
        fprintf(stderr, "Allocation impossible.\n");
        break;
      }
      liste = nouvelleTete;
    }

    if (!FindNextFileA(recherche, &f)) {
      DWORD erreur = GetLastError();
      if (erreur == ERROR_NO_MORE_FILES)
        *status = 1;
      else
        afficherErreur(erreur);
      break;
    }
  }

  if (!FindClose(recherche)) {
    afficherErreur(GetLastError());
    *status = -1;
  }
  if (*status == -1)
    return libererListe(liste);
  return liste;
}
