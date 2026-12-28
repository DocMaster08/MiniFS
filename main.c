#include "element.h"
#include "repertoire.h"
#include <stdio.h>

int main() {
  char path[MAX_PATH_LENGTH] = "workspace\\no";
  int n = afficherRepertoire(path);
  if (n != -1)printf("nombre d'éléments: %d\n",n);
  return 0;
}