
#include "element.h"
#include "repertoire.h"
#include <stdio.h>

int main() {
  char path[MAX_PATH_LENGTH] = "workspace";
  int status;
  Cellule* L = chargerRepertoire(path, &status);
  afficherListe(L);
  libererListe(L);
}