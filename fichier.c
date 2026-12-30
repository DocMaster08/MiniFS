#include "fichier.h"
#include <stdio.h>

int lireFichier(char *chemin) {
  FILE *f = fopen(chemin, "r");

  if (f == NULL) {
    perror("Ouverture impossible");
    return 0;
  }

  int c;
  int dernier = '\n';

  while ((c = fgetc(f)) != EOF) {
    putchar(c);
    dernier = c;
  }

  int succes = !ferror(f);

  if (fclose(f) == EOF)
    succes = 0;

  if (!succes)
    fprintf(stderr, "Erreur de lecture ou de fermeture.\n");

  if (dernier != '\n')
    putchar('\n');

  return succes;
}

int ecrireFichier(char *chemin, char *texte, int ajouter) {
  FILE *f = fopen(chemin, ajouter ? "a" : "w");

  if (f == NULL) {
    perror("Ouverture impossible");
    return 0;
  }

  int succes = fputs(texte, f) != EOF;

  if (fclose(f) == EOF)
    succes = 0;

  if (!succes)
    fprintf(stderr, "Ecriture incomplete ou erreur de fermeture.\n");

  return succes;
}