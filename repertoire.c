#include "repertoire.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <ctype.h>

void afficherErreur(DWORD erreur) {
  switch (erreur) {
  case ERROR_PATH_NOT_FOUND:
    fprintf(stderr, "Chemin introuvable.\n");
    break;
  case ERROR_ACCESS_DENIED:
    fprintf(stderr, "Acces refuse.\n");
    break;
  case ERROR_FILE_EXISTS:
  case ERROR_ALREADY_EXISTS:
    fprintf(stderr, "Ce nom existe deja.\n");
    break;

  case ERROR_DIR_NOT_EMPTY:
    fprintf(stderr, "Dossier non vide.\n");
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

int creerElement(char *chemin, WIN32_FIND_DATAA *f, Element *elem) {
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
    unsigned long long taille =
        ((unsigned long long)f->nFileSizeHigh << 32) | f->nFileSizeLow;
    if (taille > LLONG_MAX) {
      fprintf(stderr, "Taille hors limites : %s\n", elem->nom);
      return -1;
    }
    elem->type = 'F';
    elem->taille = (long long)taille;
  }
  return 1;
}

Cellule *chargerRepertoire(char *chemin, int *status) {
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

int nomValide(char *nom) {
  size_t n = strlen(nom);

  if (n == 0 || n >= MAX_FILENAME_LENGTH || nom[n - 1] == '.')
    return 0;

  char autorises[] = "abcdefghijklmnopqrstuvwxyz"
                     "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                     "0123456789._-";

  if (strspn(nom, autorises) != n)
    return 0;

  char base[5] = {0};
  size_t longueur = strcspn(nom, ".");

  if (longueur > 4)
    return 1;

  for (size_t i = 0; i < longueur; i++)
    base[i] = (char)toupper((unsigned char)nom[i]);

  if (!strcmp(base, "CON") || !strcmp(base, "PRN") || !strcmp(base, "AUX") ||
      !strcmp(base, "NUL"))
    return 0;

  if ((!strncmp(base, "COM", 3) || !strncmp(base, "LPT", 3)) &&
      base[3] >= '1' && base[3] <= '9')
    return 0;

  return 1;
}

int creerFichier(char *chemin) {
  FILE *f = fopen(chemin, "wx");

  if (f == NULL) {
    perror("Creation impossible");
    return 0;
  }

  if (fclose(f) == EOF) {
    perror("Erreur de fermeture");
    return 0;
  }

  return 1;
}

int creerDossier(char *chemin) {
  if (!CreateDirectoryA(chemin, NULL)) {
    afficherErreur(GetLastError());
    return 0;
  }

  return 1;
}

int supprimerDossier(char *chemin) {
  DWORD attributs = GetFileAttributesA(chemin);

  if (attributs == INVALID_FILE_ATTRIBUTES) {
    afficherErreur(GetLastError());
    return 0;
  }

  if (!(attributs & FILE_ATTRIBUTE_DIRECTORY) ||
      (attributs & FILE_ATTRIBUTE_REPARSE_POINT)) {
    fprintf(stderr, "Dossier ordinaire requis.\n");
    return 0;
  }

  if (!RemoveDirectoryA(chemin)) {
    afficherErreur(GetLastError());
    return 0;
  }

  return 1;
}

int fichierOrdinaire(char *chemin) {
  DWORD attributs = GetFileAttributesA(chemin);

  if (attributs == INVALID_FILE_ATTRIBUTES) {
    afficherErreur(GetLastError());
    return 0;
  }

  if (attributs & (FILE_ATTRIBUTE_DIRECTORY |
                   FILE_ATTRIBUTE_REPARSE_POINT)) {
    fprintf(stderr, "Fichier ordinaire requis.\n");
    return 0;
  }

  return 1;
}