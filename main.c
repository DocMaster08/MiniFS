#include "element.h"
#include "repertoire.h"
#include <stdio.h>
#include <string.h>

int main() {
  char path[MAX_PATH_LENGTH] = "workspace\\cours.txt";
  int n = afficherRepertoire(path);
  if (n != -1)printf("nombre de fichers: %d\n",n);
  return 0;
}