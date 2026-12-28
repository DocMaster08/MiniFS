#include "repertoire.h"
#include <string.h>
#include <stdio.h>
#include <windows.h>

int afficherErreur(DWORD err) {
  printf("Error: ");
  switch (err) {
  case ERROR_FILE_NOT_FOUND:
    printf("No matching file found\n");
    return -1;
  case ERROR_PATH_NOT_FOUND:
    printf("Specified path does not exist\n");
    return -1;
  case ERROR_ACCESS_DENIED:
    printf("Insufficient permissions\n");
    return -1;
  default:
    printf("%lu", err);
    return -1;
  }
}

int afficherRepertoire(char path[MAX_PATH_LENGTH]) {
  char pattern[MAX_PATH_LENGTH + 2];
  WIN32_FIND_DATAA f;
  DWORD err;
  int nb = 0;

  snprintf(pattern, sizeof(pattern), "%s\\*", path);
  HANDLE h = FindFirstFileA(pattern, &f);
  if (h == INVALID_HANDLE_VALUE) {
    err = GetLastError();
    if (err == ERROR_FILE_NOT_FOUND)
      return 0;
    return afficherErreur(err);
  }
  do {
    if (strcmp(f.cFileName, ".") == 0 || strcmp(f.cFileName, "..") == 0) continue;
    printf("nom: %s\n", f.cFileName);
    nb++;
  } while (FindNextFileA(h, &f));

  err = GetLastError();
  FindClose(h);

  if (err != ERROR_NO_MORE_FILES) {
    return afficherErreur(err);
  }

  return nb;
}