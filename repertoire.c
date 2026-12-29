#include "repertoire.h"
#include <string.h>
#include <stdio.h>

int afficherErreur(DWORD err) {
  fprintf(stderr, "Error: ");
  switch (err) {
  case ERROR_FILE_NOT_FOUND:
    fprintf(stderr,"No matching file found\n");
    return -1;
  case ERROR_PATH_NOT_FOUND:
    fprintf(stderr,"Specified path does not exist\n");
    return -1;
  case ERROR_ACCESS_DENIED:
    fprintf(stderr,"Insufficient permissions\n");
    return -1;
  default:
    fprintf(stderr,"%lu", err);
    return -1;
  }
}

int afficherRepertoire(char path[MAX_PATH_LENGTH]) {
  char pattern[MAX_PATH_LENGTH + 2];
  WIN32_FIND_DATAA f;
  DWORD err;
  Element elem;
  int res,nb = 0;

  int n = snprintf(pattern, sizeof(pattern), "%s\\*", path);
  if (n < 0) {
    fprintf(stderr, "Formatting error\n");
    return -1;
  }
  if ((size_t)n >= sizeof pattern){
    fprintf(stderr, "Output truncated\n");
    return -1;
  }
  HANDLE h = FindFirstFileA(pattern, &f);
  if (h == INVALID_HANDLE_VALUE) {
    err = GetLastError();
    if (err == ERROR_FILE_NOT_FOUND)
      return 0;
    return afficherErreur(err);
  }
  do {
    if (strcmp(f.cFileName, ".") == 0 || strcmp(f.cFileName, "..") == 0) continue;
    res = creerElement(path, &f, &elem);
    if (res == -1) return -1;
    if (res == 1){
      printf("nom: %s  chemin: %s  type: %c  taille: %lld\n", elem.nom, elem.chemin, elem.type, elem.taille);
    }
    nb++;
  } while (FindNextFileA(h, &f));

  err = GetLastError();
  FindClose(h);

  if (err != ERROR_NO_MORE_FILES) {
    return afficherErreur(err);
  }

  return nb;
}

int creerElement(char path[MAX_PATH_LENGTH], WIN32_FIND_DATAA *f, Element *elem){
  if (f->dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) return 0;
  
  strcpy(elem->nom, f->cFileName);

  int n = snprintf(elem->chemin, sizeof(elem->chemin), "%s\\%s", path, f->cFileName);
  if (n < 0) {
    fprintf(stderr, "Formatting error\n");
    return -1;
  }
  if ((size_t)n >= sizeof elem->chemin){
    fprintf(stderr, "Output truncated\n");
    return -1;
  }

  if (f->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY){
    elem->type = 'D';
    elem->taille = 0;
  }else{
    elem->type = 'F';
    long long high = (long long)f->nFileSizeHigh << 32;
    elem->taille = high + f->nFileSizeLow;
  }

  return 1;

}