#include "element.h"
#include "repertoire.h"
#include <stdio.h>
#include <stdlib.h>

int main(void) {
  const char *chemin = "workspace";
  int status;
  Cellule *liste = chargerRepertoire(chemin, &status);
  if (status != 1)
    return 1;

  long long total = tailleTotale(liste);
  if (total < 0) {
    fprintf(stderr, "Taille totale hors limites.\n");
    libererListe(liste);
    return 1;
  }

  printf("MiniFS - %s\n\n", chemin);
  afficherListe(liste);
  printf("\nFichiers : %d\n", compterElements(liste, 'F'));
  printf("Dossiers : %d\n", compterElements(liste, 'D'));
  printf("Total    : %lld octets\n", total);

  liste = libererListe(liste);
  return 0;
}
