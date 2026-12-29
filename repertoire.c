#include "repertoire.h"
#include "element.h"
#include <fileapi.h>
#include <stdio.h>
#include <string.h>


void afficherErreur(DWORD err) {
  fprintf(stderr, "Error: ");
  switch (err) {
  case ERROR_FILE_NOT_FOUND:
    fprintf(stderr, "No matching file found\n");
    break;
  case ERROR_PATH_NOT_FOUND:
    fprintf(stderr, "Specified path does not exist\n");
    break;
  case ERROR_ACCESS_DENIED:
    fprintf(stderr, "Insufficient permissions\n");
    break;
  default:
    fprintf(stderr, "%lu", err);
    break;
  }
}

Cellule* chargerRepertoire(char path[MAX_PATH_LENGTH], int *status) {
  char pattern[MAX_PATH_LENGTH + 2];
  WIN32_FIND_DATAA f;
  DWORD err;
  Element elem;
  int res;
  Cellule *L=NULL,*p;

  int n = snprintf(pattern, sizeof(pattern), "%s\\*", path);
  if (n < 0) {
    fprintf(stderr, "Formatting error\n");
    *status = -1;
    return NULL;
  }
  if ((size_t)n >= sizeof pattern) {
    fprintf(stderr, "Output truncated\n");
    *status = -1;
    return NULL;
  }
  HANDLE h = FindFirstFileA(pattern, &f);
  if (h == INVALID_HANDLE_VALUE) {
    err = GetLastError();
    if (err == ERROR_FILE_NOT_FOUND) {
      *status = 1;
      return NULL;
    }
    afficherErreur(err);
    *status = -1;
    return NULL;
  }
  do {
    if (strcmp(f.cFileName, ".") == 0 || strcmp(f.cFileName, "..") == 0)
      continue;
    res = creerElement(path, &f, &elem);
    if (res == 1) {
      p = L;
      L = insererDebut(L, elem);
      if (p == L){
        fprintf(stderr, "Allocation failed\n");
        *status = -1;
        FindClose(h);
        libererListe(L);
        return NULL;
      }
    }

  } while (FindNextFileA(h, &f));

  err = GetLastError();
  FindClose(h);

  if (err != ERROR_NO_MORE_FILES) {
    afficherErreur(err);
    *status = -1;
    return NULL;
  }

  *status = 1;
  return L;
}

int creerElement(char path[MAX_PATH_LENGTH], WIN32_FIND_DATAA *f, Element *elem) {
  if (f->dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)
    return 0;

  int n = snprintf(elem->nom, sizeof(elem->nom), "%s", f->cFileName);
  if (n < 0) {
    fprintf(stderr, "Formatting error\n");
    return -1;
  }
  if ((size_t)n >= sizeof elem->nom) {
    fprintf(stderr, "Output truncated\n");
    return -1;
  }

  n = snprintf(elem->chemin, sizeof(elem->chemin), "%s\\%s", path, f->cFileName);
  if (n < 0) {
    fprintf(stderr, "Formatting error\n");
    return -1;
  }
  if ((size_t)n >= sizeof elem->chemin) {
    fprintf(stderr, "Output truncated\n");
    return -1;
  }

  if (f->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
    elem->type = 'D';
    elem->taille = 0;
  } else {
    elem->type = 'F';
    long long high = (long long)f->nFileSizeHigh << 32;
    elem->taille = high + f->nFileSizeLow;
  }

  return 1;
}