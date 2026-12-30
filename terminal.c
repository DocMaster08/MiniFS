#include "terminal.h"
#include <stdio.h>
#include <string.h>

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

void afficherAide() {
  printf("\nCommandes disponibles :\n\n");
  printf("  %-12s %s\n", "help", "Afficher l'aide");
  printf("  %-12s %s\n", "quit", "Quitter MiniFS");
  printf("\n");
}

int executerCommande(Commande *cmd) {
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

  else {
    fprintf(stderr, "Commande inconnue : %s\n", nom);
  }

  return 1;
}

void lancerTerminal() {
  char buffer[MAX_COMMAND_LENGTH];
  Commande cmd;

  printf("MiniFS v0.2\n");
  printf("Tapez 'help' pour afficher les commandes.\n\n");

  while (1) {
    printf("MiniFS:/> ");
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

    if (!executerCommande(&cmd))
      break;
  }

  printf("Au revoir !\n");
}