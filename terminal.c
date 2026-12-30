#include "terminal.h"
#include "repertoire.h"
#include <stdio.h>
#include <string.h>

#define RACINE "workspace"

int lireCommande(char *buffer, int capacite) {
  if (fgets(buffer, capacite, stdin) == NULL) {
    if (feof(stdin))
      return 0;

    perror("Erreur de lecture");
    return -1;
  }

  size_t position = strcspn(buffer, "\r\n");

  if (buffer[position] == '\0' && !feof(stdin)) {
    int c = getchar();

    if (c != '\n' && c != EOF) {
      while (c != '\n' && c != EOF)
        c = getchar();

      fprintf(stderr, "Commande trop longue.\n");
      return -1;
    }
  }

  buffer[position] = '\0';
  return 1;
}

int parserCommande(char *buffer, Commande *cmd) {
  cmd->argc = 0;

  char *token = strtok(buffer, " \t");

  while (token != NULL) {
    if (cmd->argc >= MAX_ARGS) {
      fprintf(stderr, "Trop d'arguments.\n");
      return -1;
    }

    cmd->argv[cmd->argc] = token;
    cmd->argc++;

    token = strtok(NULL, " \t");
  }

  return cmd->argc > 0;
}

int changerRepertoire(Contexte *ctx, char *chemin) {
  if (strlen(chemin) >= sizeof ctx->chemin) {
    fprintf(stderr, "Chemin trop long.\n");
    return 0;
  }

  int status;
  Cellule *nouvelleListe = chargerRepertoire(chemin, &status);

  if (status != 1)
    return 0;

  ctx->liste = libererListe(ctx->liste);
  ctx->liste = nouvelleListe;

  if (chemin != ctx->chemin)
    strcpy(ctx->chemin, chemin);

  return 1;
}

void afficherChemin(Contexte *ctx) {
  char *p = ctx->chemin + strlen(RACINE);

  if (*p == '\0') {
    printf("/");
    return;
  }

  while (*p != '\0') {
    putchar(*p == '\\' ? '/' : *p);
    p++;
  }
}

void remonterRepertoire(Contexte *ctx) {
  char parent[MAX_PATH_LENGTH];

  strcpy(parent, ctx->chemin);

  char *position = strrchr(parent, '\\');

  if (position == NULL) {
    fprintf(stderr, "Vous etes deja a la racine.\n");
    return;
  }

  *position = '\0';

  changerRepertoire(ctx, parent);
}

void entrerRepertoire(Contexte *ctx, char *nom) {
  Element *elem = chercherElement(ctx->liste, nom);

  if (elem == NULL) {
    fprintf(stderr, "Dossier introuvable : %s\n", nom);
    return;
  }

  if (elem->type != 'D') {
    fprintf(stderr, "Cet element n'est pas un dossier.\n");
    return;
  }

  char chemin[MAX_PATH_LENGTH];
  strcpy(chemin, elem->chemin);

  changerRepertoire(ctx, chemin);
}

void commandeCd(Contexte *ctx, Commande *cmd) {
  if (cmd->argc != 2) {
    fprintf(stderr, "Usage: cd <dossier>\n");
    return;
  }

  char *destination = cmd->argv[1];

  if (strcmp(destination, "..") == 0) {
    remonterRepertoire(ctx);
  } else if (strcmp(destination, "/") == 0) {
    changerRepertoire(ctx, RACINE);
  } else if (strcmp(destination, ".") == 0) {
    return;
  } else {
    entrerRepertoire(ctx, destination);
  }
}

void commandeFind(Contexte *ctx, Commande *cmd) {
  if (cmd->argc != 2) {
    fprintf(stderr, "Usage: find <motif>\n");
    return;
  }

  int nb = 0;

  for (Cellule *p = ctx->liste; p != NULL; p = p->suiv) {
    if (strstr(p->element.nom, cmd->argv[1]) != NULL) {
      printf("%s\n", p->element.nom);
      nb++;
    }
  }

  printf("Resultats : %d\n", nb);
}

void commandeInfo(Contexte *ctx, Commande *cmd) {
  if (cmd->argc != 2) {
    fprintf(stderr, "Usage: info <nom>\n");
    return;
  }

  Element *e = chercherElement(ctx->liste, cmd->argv[1]);

  if (e == NULL) {
    fprintf(stderr, "Element introuvable.\n");
    return;
  }

  printf("Nom    : %s\n", e->nom);
  printf("Chemin : %s\n", e->chemin);

  if (e->type == 'F') {
    printf("Type   : Fichier\n");
    printf("Taille : %lld octets\n", e->taille);
  } else {
    printf("Type   : Dossier\n");
    printf("Taille : -\n");
  }
}

void commandeStats(Contexte *ctx, Commande *cmd) {
  if (cmd->argc != 1) {
    fprintf(stderr, "Usage: stats\n");
    return;
  }

  Cellule *L = ctx->liste;

  long long total = tailleTotale(L);

  if (total < 0) {
    fprintf(stderr, "Taille totale hors limites.\n");
    return;
  }

  Element *max = NULL;

  for (Cellule *p = L; p != NULL; p = p->suiv) {
    Element *e = &p->element;

    if (e->type == 'F' && (max == NULL || e->taille > max->taille)) {
      max = e;
    }
  }

  printf("Fichiers : %d\n", compterElements(L, 'F'));
  printf("Dossiers : %d\n", compterElements(L, 'D'));
  printf("Total    : %lld octets\n", total);

  if (max != NULL) {
    printf("Plus grand fichier : %s (%lld octets)\n", max->nom, max->taille);
  } else {
    printf("Aucun fichier.\n");
  }
}

void commandeLs(Contexte *ctx, Commande *cmd) {
  if (cmd->argc == 2 && strcmp(cmd->argv[1], "nom") == 0) {

    ctx->liste = trierListe(ctx->liste, 'N');

  } else if (cmd->argc == 2 && strcmp(cmd->argv[1], "taille") == 0) {

    ctx->liste = trierListe(ctx->liste, 'T');

  } else if (cmd->argc != 1) {
    fprintf(stderr, "Usage: ls [nom|taille]\n");
    return;
  }

  afficherListe(ctx->liste);
}

void commandeModification(Contexte *ctx, Commande *cmd) {
  char *action = cmd->argv[0];

  if (cmd->argc != 2) {
    fprintf(stderr, "Usage: %s <nom>\n", action);
    return;
  }

  char *nom = cmd->argv[1];

  if (!nomValide(nom)) {
    fprintf(stderr, "Nom invalide ou reserve.\n");
    return;
  }

  char chemin[MAX_PATH_LENGTH];

  int n = snprintf(chemin, sizeof chemin, "%s\\%s", ctx->chemin, nom);

  if (n < 0 || (size_t)n >= sizeof chemin) {
    fprintf(stderr, "Chemin trop long.\n");
    return;
  }

  int succes;

  if (strcmp(action, "touch") == 0)
    succes = creerFichier(chemin);

  else if (strcmp(action, "mkdir") == 0)
    succes = creerDossier(chemin);

  else if (strcmp(action, "rmdir") == 0)
    succes = supprimerDossier(chemin);

  else
    return;

  if (succes && !changerRepertoire(ctx, ctx->chemin))
    fprintf(stderr, "Modification effectuee. Relancez refresh.\n");
}

void afficherAide() {
  printf("\nCommandes disponibles :\n\n");
  printf("  %-12s %s\n", "help", "Afficher l'aide");
  printf("  %-12s %s\n", "quit", "Quitter MiniFS");
  printf("  %-12s %s\n", "ls [nom|taille]", "Afficher ou trier les elements.");
  printf("  %-12s %s\n", "pwd", "Afficher le chemin courant.");
  printf("  %-12s %s\n", "cd", "Changer de repertoire.");
  printf("  %-12s %s\n", "refresh", "Recharger le repertoire courant.");
  printf("  %-12s %s\n", "find", "Rechercher un element.");
  printf("  %-12s %s\n", "info", "Afficher les informations d'un element.");
  printf("  %-12s %s\n", "stats", "Afficher les statistiques du repertoire.");
  printf("  %-12s %s\n", "touch", "Creer un fichier vide.");
  printf("  %-12s %s\n", "mkdir", "Creer un dossier.");
  printf("  %-12s %s\n", "rmdir", "Supprimer un dossier vide.");
  printf("\n");
}

int executerCommande(Contexte *ctx, Commande *cmd) {
  char *nom = cmd->argv[0];

  if (strcmp(nom, "help") == 0) {
    if (cmd->argc != 1) {
      fprintf(stderr, "Usage: help\n");
      return 1;
    }

    afficherAide();
  }

  else if (strcmp(nom, "quit") == 0) {
    if (cmd->argc != 1) {
      fprintf(stderr, "Usage: quit\n");
      return 1;
    }

    return 0;
  }

  else if (strcmp(nom, "ls") == 0) {
    commandeLs(ctx, cmd);
  }

  else if (strcmp(nom, "pwd") == 0) {
    if (cmd->argc != 1) {
      fprintf(stderr, "Usage: pwd\n");
      return 1;
    }

    afficherChemin(ctx);
    printf("\n");
  }

  else if (strcmp(nom, "cd") == 0) {
    commandeCd(ctx, cmd);
  }

  else if (strcmp(nom, "refresh") == 0) {
    if (cmd->argc != 1) {
      fprintf(stderr, "Usage: refresh\n");
      return 1;
    }

    changerRepertoire(ctx, ctx->chemin);
  }

  else if (strcmp(nom, "find") == 0) {
    commandeFind(ctx, cmd);
  }

  else if (strcmp(nom, "info") == 0) {
    commandeInfo(ctx, cmd);
  }

  else if (strcmp(nom, "stats") == 0) {
    commandeStats(ctx, cmd);
  }

  else if (strcmp(nom, "touch") == 0 || strcmp(nom, "mkdir") == 0 ||
           strcmp(nom, "rmdir") == 0) {
    commandeModification(ctx, cmd);
  }

  else {
    fprintf(stderr, "Commande inconnue : %s\n", nom);
  }

  return 1;
}

int lancerTerminal() {
  char buffer[MAX_COMMAND_LENGTH];
  Commande cmd;
  Contexte ctx = {0};

  if (!changerRepertoire(&ctx, RACINE))
    return 1;

  printf("MiniFS\n");
  printf("Tapez 'help' pour afficher les commandes.\n\n");

  while (1) {
    printf("MiniFS:");
    afficherChemin(&ctx);
    printf("> ");
    fflush(stdout);

    int resultat = lireCommande(buffer, sizeof buffer);

    if (resultat == 0)
      break;

    if (resultat == -1) {
      if (ferror(stdin))
        break;

      continue;
    }

    if (parserCommande(buffer, &cmd) != 1)
      continue;

    if (!executerCommande(&ctx, &cmd))
      break;
  }
  ctx.liste = libererListe(ctx.liste);
  printf("Au revoir !\n");
  return ferror(stdin) ? 1 : 0;
}